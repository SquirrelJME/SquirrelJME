/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

#include "sjme/nvm/bytecode.h"
#include "sjme/util.h"
#include "sjme/nvm/instance.h"
#include "sjme/stdGone.h"
#include "sjme/nvm/task.h"
#include "sjme/nvm/loop.h"
#include "sjme/debug.h"
#include "sjme/nvm/nvm.h"
#include "sjme/nvm/cleanup.h"
#include "sjme/nvm/taskStore.h"

sjme_errorCode sjme_nvm_task_frameCommit(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit)
{
	sjme_errorCode error;
	sjme_nvm_frame_gcCommit* at;
	sjme_nvm_frame_gcCommit* nextAt;
	sjme_jint i;

	if (inFrame == NULL || commit == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	/* Go through the entire chain and garbage collect everything. */
	for (at = commit, nextAt = NULL; at != NULL; at = nextAt)
	{
		/* Since we are unlinking, we need to keep this. */
		nextAt = at->next;

		/* Go through and GC all commits. */
		for (i = 0; i < SJME_NVM_FRAME_NUM_GC_COMMIT; i++)
			while (at->objects[i].l != NULL && at->objects[i].count > 0)
			{
				/* Count down. */
				if (sjme_error_is(error = sjme_nvm_instance_countDown(
					at->objects[i].l)))
					return sjme_error_vmError(inFrame, error);

				/* Clear it if the count reaches zero. */
				if ((--at->objects[i].count) == 0)
					at->objects[i].l = NULL;
			}

		/* If this is dynamic, then de-allocate it. */
		if (at->isDynamic)
		{
			/* Unlink first. */
			if (at->prev != NULL)
				at->prev->next = at->next;
			if (at->next != NULL)
				at->next->prev = at->prev;

			/* Free it. */
			if (sjme_error_is(error = sjme_alloc_free(at)))
				return sjme_error_vmError(inFrame, error);
		}
	}

	/* Success! */
	return SJME_ERROR_NONE;
}

sjme_errorCode sjme_nvm_task_frameCommitPush(
	sjme_attrInNullable sjme_nvm_frame contextFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit,
	sjme_attrInNotNull sjme_jobject pushObject)
{
	sjme_errorCode error;
	sjme_nvm_frame_gcCommit* at;
	sjme_nvm_frame_gcCommit* freeCommit;
	sjme_jint i, freeIndex;

	if (commit == NULL || pushObject == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

#if defined(SJME_CONFIG_DEBUG_GC)
	/* Debug. */
	sjme_emitB("COMMIT %d:%p",
		pushObject->common.type, pushObject);
#endif

	/* For direct adding quickly. */
	freeCommit = NULL;
	freeIndex = -1;

	/* Check to see if the object is already known, to increase the */
	/* garbage collection count. */
	for (at = commit; at != NULL; at = at->next)
		for (i = 0; i < SJME_NVM_FRAME_NUM_GC_COMMIT; i++)
			if (at->objects[i].l == pushObject)
			{
				/* We can just add up here. */
				at->objects[i].count++;

				/* Success! */
				return SJME_ERROR_NONE;
			}
			else if (at->objects[i].l == NULL && freeIndex < 0)
			{
				freeCommit = at;
				freeIndex = i;
			}

	/* Can be quickly added here? */
	if (freeIndex >= 0 && freeCommit != NULL)
	{
		/* Store object with its initial GC count of one. */
		freeCommit->objects[freeIndex].l = pushObject;
		freeCommit->objects[freeIndex].count = 1;

		/* Success! */
		return SJME_ERROR_NONE;
	}

	/* Allocate a new commit. */
	freeCommit = NULL;
	if (sjme_error_is(error = sjme_alloc(SJME_F_S(contextFrame)->allocPool,
			sizeof(*freeCommit), (sjme_pointer*)&freeCommit)) ||
		freeCommit == NULL)
		return sjme_error_vmError(contextFrame, error);

	/* This is dynamically allocated! */
	freeCommit->isDynamic = SJME_JNI_TRUE;

	/* Link in, just use the start as it is simpler. */
	freeCommit->prev = commit;
	freeCommit->next = commit->next;
	if (commit->next != NULL)
		commit->next->prev = freeCommit;
	commit->next = freeCommit;

	/* Store in the first slot. */
	freeCommit->objects[0].l = pushObject;
	freeCommit->objects[0].count = 1;

	/* Success! */
	return SJME_ERROR_NONE;
}

sjme_errorCode sjme_nvm_task_frameHandler(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_jobject tossed,
	sjme_attrInOutNotNull sjme_jboolean* handled,
	sjme_attrInOutNotNull sjme_nvm_byteCode_pcNew* pcNew,
	sjme_attrInOutNullable sjme_nvm_frame_gcCommit* commit)
{
	sjme_errorCode error;
	sjme_list(sjme_nvm_class_exceptionHandler)* handlers;
	sjme_nvm_class_exceptionHandler* handler;
	sjme_nvm_class_poolEntryClass* handlerClass;
	sjme_nvm_vmClass_loader loader;
	sjme_jclass checkClass, tossedClass;
	sjme_jint i, n, pc;
	sjme_jvalueTyped push;

	if (inFrame == NULL || tossed == NULL || handled == NULL ||
		pcNew == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	/* Are there no exceptions to actually handle? */
	handlers = inFrame->inCode->exceptions;
	if (handlers == NULL || handlers->length == 0)
		goto skip_notHandled;

	/* Used to speed things up slightly. */
	pc = inFrame->pc;
	loader = SJME_F_CL(inFrame);
	tossedClass = SJME_O_C(tossed);

	/* Go through exception handlers. */
	for (i = 0, n = handlers->length; i < n; i++)
	{
		/* Get the handler here. */
		handler = &handlers->elements[i];

		/* Out of range for this handler? */
		if (pc < handler->range.start || pc >= handler->range.end)
			continue;

		/* Is there an actual target class to handle? */
		checkClass = NULL;
		handlerClass = sjme_atomic_gP(sjme_nvm_class_poolEntryClass, 1,
			&handler->handles);

		/* Load in target class, if there is one. */
		if (handlerClass != NULL)
			if (sjme_error_is(error = sjme_nvm_vmClass_loaderLoad(loader,
				&checkClass, SJME_F_T(inFrame),
				sjme_atomic_gP(sjme_nvm_class_poolEntryClass, 1,
					&handler->handles)->descriptor->seq,
				SJME_JNI_TRUE)) || checkClass == NULL)
				return sjme_error_vmError(inFrame, error);

		/* Is this the matching handler? */
		/* Or a catch-all handler? */
		if (handlerClass == NULL || tossedClass == checkClass ||
			!sjme_error_is(sjme_nvm_vmClass_isAssignableFrom(
				SJME_F_T(inFrame), tossedClass, checkClass)))
		{
			/* We are handling this. */
			*handled = SJME_JNI_TRUE;

			/* Jump to elsewhere in the frame. */
			pcNew->type = SJME_NVM_BYTECODE_PC_ABSOLUTE;
			pcNew->popFrame = SJME_JNI_FALSE;
			pcNew->adjust = handler->handlerPc;
			
			/* Clear the stack. */
			if (sjme_error_is(error = sjme_nvm_task_frameStackClear(
				inFrame, commit)))
				return sjme_error_vmError(inFrame, error);

			/* Push the exception to the stack. */
			memset(&push, 0, sizeof(push));
			push.t = SJME_JAVA_TYPE_ID_OBJECT;
			push.v.l = tossed;
			if (sjme_error_is(error = sjme_nvm_task_frameStackPush(
				inFrame, commit, &push)))
				return sjme_error_vmError(inFrame, error);
				
			/* Commit GC, if passed. */
			if (commit != NULL)
				if (sjme_error_is(error = sjme_nvm_task_frameCommit(
					inFrame, commit)))
					return sjme_error_vmError(inFrame, error);

			/* Success! */
			return SJME_ERROR_NONE;
		}
	}

skip_notHandled:
	*handled = SJME_JNI_FALSE;
	pcNew->popFrame = SJME_JNI_TRUE;
	return SJME_ERROR_NONE;
}

sjme_errorCode sjme_nvm_task_frameLocalClear(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit)
{
	sjme_errorCode error;
	sjme_nvm_store_windowJava* java;
	sjme_nvm_store_slotInfo info;
	sjme_jvalueTyped value, none;
	sjme_jint i;

	if (inFrame == NULL || commit == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	/* None type used for clearing. */
	memset(&none, 0, sizeof(none));

	/* Obtain the Java language info. */
	java = NULL;
	if (sjme_error_is(error = sjme_nvm_store_windowLangJava(
		inFrame->storeWindow, &java, inFrame)) || java == NULL)
		return sjme_error_default(error);

	/* Go through all locals. */
	for (i = 0; i < java->maxLocals; i++)
	{
		/* Read in the local. */
		memset(&value, 0, sizeof(value));
		memset(&info, 0, sizeof(info));
		if (sjme_error_is(error = sjme_nvm_task_frameLocalGet(inFrame,
			SJME_NUM_JAVA_TYPE_IDS, i, &value, &info)))
			return sjme_error_default(error);

		/* Wipe the value stored here so that it does not stick around. */
		if (info.rawP != NULL && info.rawLen > 0)
			memset(info.rawP, 0, info.rawLen);

		/* Clear type. */
		info.chain.at->type = SJME_NUM_JAVA_TYPE_IDS;
	}

	/* Success! */
	return SJME_ERROR_NONE;
}

sjme_errorCode sjme_nvm_task_frameLocalGet(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInRange(0, SJME_NUM_JAVA_TYPE_IDS) sjme_javaTypeId typeId,
	sjme_attrInPositive sjme_jint localIndex,
	sjme_attrInNotNull sjme_jvalueTyped* outValue,
	sjme_attrOutNullable sjme_nvm_store_slotInfo* outInfo)
{
	sjme_nvm_store_windowJava* java;
	sjme_errorCode error;
	sjme_nvm_store_slotInfo info;

	if (inFrame == NULL || outValue == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	if (typeId < 0 || typeId > SJME_NUM_JAVA_TYPE_IDS)
		return SJME_ERROR_INVALID_ARGUMENT;

	if (localIndex < 0 || localIndex >=
		inFrame->inCode->perType[SJME_NVM_CODE_INFO_ALL_TYPES].locals)
		return sjme_error_vmError(inFrame, SJME_ERROR_LOCAL_INDEX_INVALID);

	/* Obtain the Java language info. */
	java = NULL;
	if (sjme_error_is(error = sjme_nvm_store_windowLangJava(
		inFrame->storeWindow, &java, inFrame)) || java == NULL)
		return sjme_error_default(error);

	/* Obtain the slot to read from. */
	memset(&info, 0, sizeof(info));
	if (sjme_error_is(error = sjme_nvm_store_windowSlot(inFrame->storeWindow,
		&info, localIndex,
		SJME_NVM_STORE_SLOT_TYPE_LOCAL,
		SJME_NVM_STORE_READ, typeId)))
		return sjme_error_default(error);

	/* Nothing here to read? */
	if (typeId != SJME_NUM_JAVA_TYPE_IDS && info.storage == NULL)
		return SJME_ERROR_LOCAL_INVALID_READ;

	/* Wipe the output value if nothing is there. */
	if (info.storage == NULL)
	{
		memset(outValue, 0, sizeof(*outValue));
		outValue->t = SJME_NUM_JAVA_TYPE_IDS;
	}

	/* Read out the value. */
	else
	{
		/* Read out. */
		if (sjme_error_is(error = sjme_nvm_vmField_cisGet(info.storage,
			info.type,
			SJME_VLG_JVALUE_TYPED_P(outValue))))
			return sjme_error_default(error);
	}

	/* Copy slot info? */
	if (outInfo != NULL)
		memmove(outInfo, &info, sizeof(*outInfo));

	/* Success! */
	return SJME_ERROR_NONE;
}

sjme_errorCode sjme_nvm_task_frameLocalPush(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit,
	sjme_attrInValue sjme_javaTypeId typeId,
	sjme_attrInPositive sjme_jint localIndex)
{
	sjme_errorCode error;
	sjme_jvalueTyped tempValue;

	if (inFrame == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	/* Read local index. */
	memset(&tempValue, 0, sizeof(tempValue));
	if (sjme_error_is(error = sjme_nvm_task_frameLocalGet(inFrame,
		typeId, localIndex, &tempValue, NULL)))
		return sjme_error_vmError(inFrame, error);

	/* Forward to stack. */
	return sjme_nvm_task_frameStackPush(inFrame, commit, &tempValue);
}

sjme_errorCode sjme_nvm_task_frameLocalSetL(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNullable sjme_nvm_frame_gcCommit* commit,
	sjme_attrInPositive sjme_jint localIndex,
	sjme_attrInNotNull const sjme_jvalueTyped* inValue)
{
	sjme_errorCode error;
	sjme_nvm_store_windowJava* java;
	sjme_nvm_store_slotInfo info;

	if (inFrame == NULL || inValue == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	if (inValue->t < 0 || inValue->t >= SJME_NUM_JAVA_TYPE_IDS)
		return SJME_ERROR_INVALID_ARGUMENT;

	/* Obtain the Java language info. */
	java = NULL;
	if (sjme_error_is(error = sjme_nvm_store_windowLangJava(
		inFrame->storeWindow, &java, inFrame)) || java == NULL)
		return sjme_error_default(error);

	/* Obtain the slot to write at. */
	memset(&info, 0, sizeof(info));
	if (sjme_error_is(error = sjme_nvm_store_windowSlot(inFrame->storeWindow,
		&info, localIndex,
		SJME_NVM_STORE_SLOT_TYPE_LOCAL,
		SJME_NVM_STORE_WRITE_PROMOTE,
		inValue->t)))
		return sjme_error_default(error);

	/* Overfill wide. */
	if (SJME_TYPEID_IS_WIDE(inValue->t))
	{
		/* This is considered an overflow as we would be at the very end. */
		if (info.chain.next == NULL)
			return SJME_ERROR_STACK_OVERFLOW;

		/* Set as wide. */
		info.chain.next->type = SJME_NVM_STORE_SLOT_MARKER_WIDE;
	}

	/* If old type is not compatible, we just have to wipe the old value. */
	if (info.chain.at->type != inValue->t)
		if (info.rawP != NULL && info.rawLen > 0)
			memset(info.rawP, 0, info.rawLen);

	/* Write the value. */
	if (sjme_error_is(error = sjme_nvm_vmField_cisSet(info.storage,
		inValue->t, commit, SJME_VLS_JVALUE_TYPED_P(inValue))))
		return sjme_error_default(error);

	/* Set the type. */
	info.chain.at->type = (sjme_jubyte)inValue->t;

	/* Success! */
	return SJME_ERROR_NONE;
}

sjme_errorCode sjme_nvm_task_framePool(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInPositiveNonZero sjme_jint poolIndex,
	sjme_attrOutNotNull sjme_nvm_class_poolEntry** outEntry,
	sjme_attrInRange(0, SJME_NUM_CLASS_POOL_TYPE)
	sjme_nvm_class_poolType inType,
	sjme_attrInRange(0, SJME_NUM_CLASS_POOL_TYPE)
	sjme_nvm_class_poolType inTypeB,
	...)
{
	sjme_list(sjme_nvm_class_poolEntry)* pool;
	sjme_nvm_class_poolEntry* result;
	sjme_jint argType;
	va_list arg;

	if (inFrame == NULL || outEntry == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	/* Is the index valid? */
	pool = inFrame->pool->pool;
	if (poolIndex <= 0 || poolIndex >= pool->length)
		return sjme_error_vmError(inFrame,
			SJME_ERROR_INVALID_CLASS_POOL_INDEX);

	/* Get entry here, check for base validity. */
	result = &pool->elements[poolIndex];
	if (result->type == inType)
		goto skip_success;

	/* Check second validity, if not zero. */
	if (inTypeB == 0)
		goto fail_notMatched;
	else if (result->type == inTypeB)
		goto skip_success;

	/* Check continual multi-type checks, until zero */
	va_start(arg, inTypeB);
	for (;;)
	{
		/* Read in. */
		argType = va_arg(arg, int);

		/* Not matched? */
		if (argType == 0)
		{
			va_end(arg);
			goto fail_notMatched;
		}

		/* Matched? */
		if (result->type == argType)
		{
			va_end(arg);
			break;
		}
	}

skip_success:
	*outEntry = result;
	return SJME_ERROR_NONE;

fail_notMatched:
	return sjme_error_vmError(inFrame,
		SJME_ERROR_WRONG_CLASS_POOL_INDEX_TYPE);
}

sjme_errorCode sjme_nvm_task_frameStackClear(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit)
{
	sjme_errorCode error;
	sjme_jvalueTyped temp;
	sjme_nvm_store_windowJava* java;

	if (inFrame == NULL || commit == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	/* Obtain the Java language info. */
	java = NULL;
	if (sjme_error_is(error = sjme_nvm_store_windowLangJava(
		inFrame->storeWindow, &java, inFrame)) || java == NULL)
		return sjme_error_default(error);

	/* Keep draining the stack until nothing is left. */
	while (java->stackTop > 0)
	{
		/* Peek top value. */
		memset(&temp, 0, sizeof(temp));
		if (sjme_error_is(error = sjme_nvm_task_frameStackTop(inFrame,
			0, SJME_JNI_FALSE, &temp, NULL)))
			return sjme_error_vmError(inFrame, error);

		/* Pop it. */
		if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
			temp.t, commit, &temp)))
			return sjme_error_vmError(inFrame, error);
	}

	/* Success! */
	return SJME_ERROR_NONE;
}

sjme_errorCode sjme_nvm_task_frameStackPeek(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInRange(0, SJME_NUM_JAVA_TYPE_IDS) sjme_javaTypeId typeId,
	sjme_attrInNotNull sjme_jvalueTyped* outValue)
{
	sjme_errorCode error;
	sjme_jvalueTyped temp;

	/* Peek top value. */
	memset(&temp, 0, sizeof(temp));
	if (sjme_error_is(error = sjme_nvm_task_frameStackTop(inFrame,
		0, SJME_JNI_FALSE, &temp, NULL)))
		return sjme_error_vmError(inFrame, error);

	/* Must be the same type. */
	if (typeId != SJME_NUM_JAVA_TYPE_IDS && temp.t != typeId)
		return sjme_error_vmError(inFrame, SJME_ERROR_STACK_INVALID_READ);

	/* Success! */
	memmove(outValue, &temp, sizeof(*outValue));
	return SJME_ERROR_NONE;
}

sjme_errorCode sjme_nvm_task_frameStackPop(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInRange(0, SJME_NUM_JAVA_TYPE_IDS) sjme_javaTypeId typeId,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit,
	sjme_attrInNotNull sjme_jvalueTyped* outValue)
{
	sjme_errorCode error;
	sjme_jvalueTyped temp;
	sjme_nvm_store_windowJava* java;
	sjme_nvm_store_slotInfo info;

	if (inFrame == NULL || outValue == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	if ((typeId < 0 || typeId >= SJME_NUM_JAVA_TYPE_IDS) &&
		typeId != SJME_STACK_TYPE_NARROW &&
		typeId != SJME_STACK_TYPE_WIDE)
		return SJME_ERROR_INVALID_ARGUMENT;

	/* Obtain the Java language info. */
	java = NULL;
	if (sjme_error_is(error = sjme_nvm_store_windowLangJava(
		inFrame->storeWindow, &java, inFrame)) || java == NULL)
		return sjme_error_default(error);

	/* Peek top value. */
	memset(&temp, 0, sizeof(temp));
	memset(&info, 0, sizeof(info));
	if (sjme_error_is(error = sjme_nvm_task_frameStackTop(inFrame,
		0, SJME_JNI_FALSE, &temp, &info)))
		return sjme_error_vmError(inFrame, error);

	/* Must be the same type. */
	if (typeId != SJME_NUM_JAVA_TYPE_IDS && temp.t != typeId)
	{
		/* If not wanting wide or narrow, then invalid. */
		if (typeId != SJME_STACK_TYPE_NARROW &&
			typeId != SJME_STACK_TYPE_WIDE)
			return sjme_error_vmError(inFrame, SJME_ERROR_STACK_INVALID_READ);

		/* Slot width is incorrect? */
		if (SJME_TYPEID_SLOTS_JAVA(temp.t) != (typeId ==
			SJME_STACK_TYPE_WIDE ? 2 : 1))
			return sjme_error_vmError(inFrame, SJME_ERROR_STACK_INVALID_READ);
	}

	/* Commit objects? */
	if (commit != NULL && temp.t == SJME_JAVA_TYPE_ID_OBJECT &&
		temp.v.l != NULL)
		if (sjme_error_is(error = sjme_nvm_task_frameCommitPush(
			inFrame, commit, temp.v.l)))
			return sjme_error_default(error);

	/* Reduce the stack top. */
	java->stackTop -= SJME_TYPEID_SLOTS_JAVA(temp.t);

	/* Wipe the slot. */
	info.chain.at->type = SJME_NVM_STORE_SLOT_MARKER_VOID;
	if (SJME_TYPEID_IS_WIDE(temp.t))
		info.chain.next->type = SJME_NVM_STORE_SLOT_MARKER_VOID;

	/* Wipe the value stored here so that it does not stick around. */
	if (info.rawP != NULL && info.rawLen > 0)
		memset(info.rawP, 0, info.rawLen);

	/* Success! */
	memmove(outValue, &temp, sizeof(*outValue));
	return SJME_ERROR_NONE;
}

sjme_errorCode sjme_nvm_task_frameStackPopA(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNotNullBuf(argC) sjme_javaTypeId* argT,
	sjme_attrInNotNullBuf(argC) sjme_jvalueTyped* argV)
{
	sjme_errorCode error;
	sjme_jint i;

	if (inFrame == NULL || commit == NULL || argT == NULL || argV == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	if (argC < 0)
		return SJME_ERROR_INVALID_ARGUMENT;

	/* Always pop from the end first. */
	for (i = argC - 1; i >= 0; i--)
		if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
			argT[i], commit, &argV[i])))
			return sjme_error_vmError(inFrame, error);

	/* Success! */
	return SJME_ERROR_NONE;
}

sjme_errorCode sjme_nvm_task_frameStackPush(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit,
	sjme_attrInNotNull sjme_jvalueTyped* inValue)
{
	sjme_errorCode error;
	sjme_nvm_store_windowJava* java;
	sjme_jint newTop;
	sjme_nvm_store_slotInfo info;

	if (inFrame == NULL || inValue == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	/* Obtain the Java language info. */
	java = NULL;
	if (sjme_error_is(error = sjme_nvm_store_windowLangJava(
		inFrame->storeWindow, &java, inFrame)) || java == NULL)
		return sjme_error_vmError(inFrame, error);

	/* Would the stack overflow pushing this type? */
	newTop = java->stackTop + SJME_TYPEID_SLOTS_JAVA(inValue->t);
	if (newTop > java->maxStack)
		return SJME_ERROR_STACK_OVERFLOW;

	/* Obtain the slot to write at. */
	memset(&info, 0, sizeof(info));
	if (sjme_error_is(error = sjme_nvm_store_windowSlot(inFrame->storeWindow,
		&info, java->stackTop,
		SJME_NVM_STORE_SLOT_TYPE_STACK,
		SJME_NVM_STORE_WRITE_PROMOTE,
		inValue->t)))
		return sjme_error_vmError(inFrame, error);

	/* Overfill wide. */
	if (SJME_TYPEID_IS_WIDE(inValue->t))
	{
		/* This is considered an overflow as we would be at the very end. */
		if (info.chain.next == NULL)
			return SJME_ERROR_STACK_OVERFLOW;

		/* Set as wide. */
		info.chain.next->type = SJME_NVM_STORE_SLOT_MARKER_WIDE;
	}

	/* Wipe any pre-existing value here in the event it was not cleared. */
	/* This is a stack push, which completely destroys anything that was */
	/* here regardless. */
	if (info.rawP != NULL && info.rawLen > 0)
		memset(info.rawP, 0, info.rawLen);

	/* Write the value. */
	if (sjme_error_is(error = sjme_nvm_vmField_cisSet(info.storage,
		inValue->t, commit, SJME_VLS_JVALUE_TYPED_P(inValue))))
		return sjme_error_vmError(inFrame, error);

	/* Set the type. */
	info.chain.at->type = (sjme_jubyte)inValue->t;

	/* Bump up the stack. */
	java->stackTop = newTop;

	/* Success! */
	return SJME_ERROR_NONE;
}

sjme_errorCode sjme_nvm_task_frameStackPushClassPD(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit,
	sjme_attrInNotNull sjme_nvm_stringPool_string inClassName)
{
	sjme_errorCode error;
	sjme_jvalueTyped value;

	if (inFrame == NULL || inClassName == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	/* Lookup class. */
	value.v.l = NULL;
	if (sjme_error_is(error = sjme_nvm_vmClass_loaderLoad(
		SJME_F_CL(inFrame), SJME_AS_JCLASSP(&value.v.l),
		SJME_F_T(inFrame),
		inClassName->seq, SJME_JNI_TRUE)) || value.v.l == NULL)
		return sjme_error_default(error);

	/* Push value. */
	value.t = SJME_JAVA_TYPE_ID_OBJECT;
	return sjme_nvm_task_frameStackPush(inFrame, commit, &value);
}

sjme_errorCode sjme_nvm_task_frameStackPushStringP(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit,
	sjme_attrInNotNull sjme_nvm_stringPool_string inString)
{
	sjme_errorCode error;
	sjme_jvalueTyped value;

	if (inFrame == NULL || inString == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	/* Load in string. */
	memset(&value, 0, sizeof(value));
	value.t = SJME_JAVA_TYPE_ID_OBJECT;
	if (sjme_error_is(error = sjme_nvm_task_threadStringValueOfP(
			SJME_F_T(inFrame),
			SJME_AS_JSTRINGP(&value.v.l), inString)) ||
		value.v.l == NULL)
		return sjme_error_vmError(inFrame, error);

	/* Push value. */
	return sjme_nvm_task_frameStackPush(inFrame, commit, &value);
}

sjme_errorCode sjme_nvm_task_frameStackTop(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInPositive sjme_jint depth,
	sjme_attrInValue sjme_jboolean bySlots,
	sjme_attrOutNotNull sjme_jvalueTyped* outValue,
	sjme_attrOutNullable sjme_nvm_store_slotInfo* outInfo)
{
	sjme_errorCode error;
	sjme_nvm_store_windowJava* java;
	sjme_jint desiredAt;
	sjme_nvm_store_slotInfo info;

	if (inFrame == NULL || outValue == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	if (depth < 0)
		return SJME_ERROR_INVALID_ARGUMENT;

	/* Obtain the Java language info. */
	java = NULL;
	if (sjme_error_is(error = sjme_nvm_store_windowLangJava(
		inFrame->storeWindow, &java, inFrame)) || java == NULL)
		return sjme_error_default(error);

	/* Keep eating depth. */
	desiredAt = java->stackTop;
	while ((depth--) >= 0)
	{
		/* Bump down and check overflow */
		desiredAt--;
		if (desiredAt < 0)
			return SJME_ERROR_STACK_UNDERFLOW;

		/* Get the slot here. */
		memset(&info, 0, sizeof(info));
		if (sjme_error_is(error = sjme_nvm_store_windowSlotInfo(
			inFrame->storeWindow, &info,
			desiredAt, SJME_NVM_STORE_SLOT_TYPE_STACK)))
			return sjme_error_default(error);

		/* Skip wide, but only if going by type and not by slot. */
		if (!bySlots && info.type == SJME_NVM_STORE_SLOT_MARKER_WIDE)
			desiredAt--;
	}

	/* Obtain the slot to read from. */
	memset(&info, 0, sizeof(info));
	if (sjme_error_is(error = sjme_nvm_store_windowSlot(inFrame->storeWindow,
		&info, desiredAt,
		SJME_NVM_STORE_SLOT_TYPE_STACK,
		SJME_NVM_STORE_READ,
		SJME_NUM_JAVA_TYPE_IDS)))
		return sjme_error_default(error);
	
	/* If going by slot, we cannot read a wide marker. */
	if (bySlots && info.type == SJME_NVM_STORE_SLOT_MARKER_WIDE)
		return SJME_ERROR_STACK_INVALID_READ;

	/* Read out the value. */
	if (sjme_error_is(error = sjme_nvm_vmField_cisGet(info.storage, info.type,
		SJME_VLG_JVALUE_TYPED_P(outValue))))
		return sjme_error_default(error);

	/* Wanting a copy of the info? */
	if (outInfo != NULL)
		memmove(outInfo, &info, sizeof(*outInfo));

	/* Success! */
	return SJME_ERROR_NONE;
}

sjme_errorCode sjme_nvm_task_frameWaitFor(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_conditionFunc conditionFunc,
	sjme_attrInNegativeOnePositive sjme_jint timeout,
	sjme_attrInValue sjme_intPointer value)
{
	sjme_errorCode error;
	sjme_nvm inState;
	sjme_jvalueTyped push;

	if (inFrame == NULL || conditionFunc == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	if (timeout < -1)
		return SJME_ERROR_INVALID_ARGUMENT;

	/* Clear the push target. */
	memset(&push, 0, sizeof(push));
	push.t = SJME_JAVA_TYPE_ID_VOID;

	/* If we are cooperative threaded, call the condition immediately. */
	inState = SJME_F_S(inFrame);
	if (inState->threadModel == SJME_NVM_MLE_THREAD_SINGLE_COOP ||
		inState->threadModel == SJME_NVM_MLE_THREAD_SINGLE_PREEMPT)
	{
		/* Call the handler. */
		if (sjme_error_is(error = conditionFunc(inFrame, value, &push)))
			return sjme_error_default(error);
	}

	/* Otherwise, a bit more complicated. */
	else
	{
		sjme_todo("Impl?");
		return sjme_error_notImplemented(0);
	}

	/* Push the value to the stack, if not NULL. */
	if (push.t != SJME_JAVA_TYPE_ID_VOID)
	{
		if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
			NULL, &push)))
			return sjme_error_default(error);
	}

	/* Success! */
	return SJME_ERROR_NONE;
}
