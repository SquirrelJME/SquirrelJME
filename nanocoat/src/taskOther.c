/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

#include "sjme/nvm/cleanup.h"
#include "sjme/nvm/loop.h"
#include "sjme/nvm/task.h"

sjme_errorCode sjme_nvm_task_explicitEnter(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInNotNull sjme_jmethodID methodId,
	sjme_attrInRange(0, SJME_NVM_NUM_METHOD_CALL_TYPE)
		sjme_nvm_methodCallType callType,
	sjme_attrInNullable sjme_jvalueTyped* argRCopy,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNullable sjme_jvalueTyped* argV)
{
	sjme_errorCode error;
	sjme_nvm inState;
	sjme_nvm_frame subFrame;
	sjme_jvalueTyped returnVal;
	sjme_jclass instanceClass;
	
	if (inThread == NULL || methodId == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	if (argC > 0 && argV == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Recover state. */
	inState = SJME_T_S(inThread);

	/* This is the same check as in sjme_nvm_loop_tickExplicit(). */
	/* We do this now so that we do not bother entering the thread if it */
	/* turns out we cannot explicit run it anyway. */
	if ((inThread->flags & SJME_NVM_THREAD_IS_EXPLICIT) == 0)
	{
		/* This is the same check as in sjme_nvm_loop_tickExplicit(). */
		/* We are using the wrong thread model. */
		if (inState->threadModel != SJME_NVM_MLE_THREAD_SINGLE_COOP &&
			inState->threadModel != SJME_NVM_MLE_THREAD_SINGLE_PREEMPT)
			return SJME_ERROR_INVALID_ARGUMENT;
		
		/* This is the same check as in sjme_nvm_loop_tickExplicit(). */
		/* This is the wrong native thread, we cannot nest. */
		if (!sjme_thread_equal(sjme_thread_currentR(),
			sjme_atomic_g(sjme_thread, &inThread->nativeThread)))
			return SJME_ERROR_INVALID_EXPLICIT_NEST;
	}
	
	/* If this is a virtual method, we need to relocate it to get the */
	/* correct sub-class method. Otherwise, we will be performing a */
	/* pure virtual call on a super-class abstract potentially. */
	if (callType == SJME_NVM_CALL_VIRTUAL)
	{
		/* Must be an object. */
		if (argC <= 0 || argV[0].t != SJME_JAVA_TYPE_ID_OBJECT)
			return SJME_ERROR_ARGUMENT_TYPE_MISMATCH;
			
		/* And it must not be null. */
		if (argV[0].v.l == NULL)
			return SJME_ERROR_NULL_STACK_POINTER;
		
		/* Was this class garbage collected? */
		instanceClass = sjme_atomic_g(sjme_jclass, &argV[0].v.l->isClass);
		if (!sjme_nvm_isAR(instanceClass, 
			SJME_NVM_STRUCT_CLASS_INSTANCE))
			return SJME_ERROR_OBJECT_GONE;
		
		/* Relocate the method. */
		if (sjme_error_is(error = sjme_nvm_vmMethod_idById(
			instanceClass, inThread,
			methodId, &methodId)) || methodId == NULL)
			return sjme_error_default(error);
	}
	
	/* Enter the call. */
	subFrame = NULL;
	if (sjme_error_is(error = sjme_nvm_task_threadEnter(inThread,
		&subFrame, methodId, callType,
		argC, &argV[0])) || subFrame == NULL)
		return sjme_error_default(error);

	/* Explicitly tick the thread, we do not care for a return value. */
	memset(&returnVal, 0, sizeof(returnVal));
	if (sjme_error_is(error = sjme_nvm_loop_tickExplicit(inThread,
		subFrame, &returnVal)))
		return sjme_error_default(error);
	
	/* Do we care about the return value? */
	if (argRCopy != NULL)
		memmove(&argRCopy, &returnVal, sizeof(*argRCopy));
	
	/* Success! */
	return SJME_ERROR_NONE;
}

sjme_errorCode sjme_nvm_task_explicitEnterA(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInNotNull sjme_lpcstr inClass,
	sjme_attrInRange(0, SJME_NVM_CLASS_NUM_INSTANCE_TYPE)
		sjme_nvm_class_instanceType instanceType,
	sjme_attrInNotNull sjme_lpcstr inName,
	sjme_attrInNotNull sjme_lpcstr inType,
	sjme_attrInNullable sjme_jvalueTyped* argRCopy,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNullable sjme_jvalueTyped* argV)
{
	sjme_errorCode error;
	sjme_jclass foundClass;
	
	if (inThread == NULL || inClass == NULL || inName == NULL ||
		inType == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	if (instanceType < 0 || instanceType >= SJME_NVM_CLASS_NUM_INSTANCE_TYPE)
		return SJME_ERROR_INVALID_ARGUMENT;
	
	/* Locate the class. */
	foundClass = NULL;
	if (sjme_error_is(error = sjme_nvm_vmClass_loaderLoadU(
		SJME_F_CL(inThread), &foundClass, inThread, inClass,
		SJME_JNI_TRUE)) || foundClass == NULL)
		return sjme_error_default(error);
	
	/* Forward call. */
	return sjme_nvm_task_explicitEnterC(inThread, foundClass,
		instanceType, inName, inType, argRCopy, argC, argV);
}

sjme_errorCode sjme_nvm_task_explicitEnterC(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInNotNull sjme_jclass inClass,
	sjme_attrInRange(0, SJME_NVM_CLASS_NUM_INSTANCE_TYPE)
		sjme_nvm_class_instanceType instanceType,
	sjme_attrInNotNull sjme_lpcstr inName,
	sjme_attrInNotNull sjme_lpcstr inType,
	sjme_attrInNullable sjme_jvalueTyped* argRCopy,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNullable sjme_jvalueTyped* argV)
{
	sjme_errorCode error;
	sjme_nvm_methodCallType callType;
	sjme_jmethodID methodId;
	
	if (inThread == NULL || inClass == NULL || inName == NULL ||
		inType == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	if (instanceType < 0 || instanceType >= SJME_NVM_CLASS_NUM_INSTANCE_TYPE)
		return SJME_ERROR_INVALID_ARGUMENT;
	
	/* Map the call type, note that this is always treated as an */
	/* external call. */
	callType = (instanceType == SJME_NVM_CLASS_MEMBER_STATIC ?
		SJME_NVM_CALL_NON_VIRTUAL : SJME_NVM_CALL_VIRTUAL);
	
	/* Lookup the requested method. */
	methodId = NULL;
	if (sjme_error_is(error = sjme_nvm_vmMethod_idByNameTypeU(
		inClass,
		inThread,
		instanceType,
		SJME_JNI_TRUE,
		inName, inType,
		&methodId)) || methodId == NULL)
		return sjme_error_default(error);
	
	/* Forward call. */
	return sjme_nvm_task_explicitEnter(inThread, methodId,
		callType, argRCopy, argC, argV);
}

sjme_errorCode sjme_nvm_task_explicitEnterCC(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInValue sjme_nvm_task_commonClassId commonClass,
		sjme_nvm_class_instanceType instanceType,
	sjme_attrInNotNull sjme_lpcstr inName,
	sjme_attrInNotNull sjme_lpcstr inType,
	sjme_attrInNullable sjme_jvalueTyped* argRCopy,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNullable sjme_jvalueTyped* argV)
{
	sjme_errorCode error;
	sjme_jclass foundClass;
	
	if (inThread == NULL || inName == NULL ||inType == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	if (instanceType < 0 || instanceType >= SJME_NVM_CLASS_NUM_INSTANCE_TYPE)
		return SJME_ERROR_INVALID_ARGUMENT;
	
	/* Locate the class. */
	foundClass = NULL;
	if (sjme_error_is(error = sjme_nvm_task_commonClass(
		inThread, commonClass, &foundClass, SJME_JNI_TRUE)) || 
		foundClass == NULL)
		return sjme_error_default(error);
	
	/* Forward call. */
	return sjme_nvm_task_explicitEnterC(inThread, foundClass,
		instanceType, inName, inType, argRCopy, argC, argV);
}
