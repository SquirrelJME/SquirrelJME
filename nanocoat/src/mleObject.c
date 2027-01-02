/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

#include "sjme/nvm/cleanup.h"
#include "sjme/config.h"
#include "sjme/nvm/instanceInspect.h"
#include "sjme/nvm/mle.h"
#include "sjme/nvm/mleShelves.h"

#pragma region(mleInfo)
	#define SJME_NVM_MLE_SHELF ObjectShelf
#pragma endregion(mleInfo)

#pragma region(arrayCharsToBytes)
SJME_NVM_MLE_FUNCTION_DECL(arrayCharsToBytes)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(arrayCharsToBytes)

#pragma region(arrayCheckStore)
SJME_NVM_MLE_FUNCTION_DECL(arrayCheckStore)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(arrayCheckStore)

#pragma region(arrayClone)
SJME_NVM_MLE_FUNCTION_DECL(arrayClone)
{
	sjme_errorCode error;
	sjme_jarray array;
	sjme_jarray clone;
	sjme_jobject copyRef;
	sjme_jint length, i;
	sjme_jclass isClass, componentType;

	/* Must be an actual array. */
	array = (sjme_jarray)argV[0].v.l;
	if (!sjme_nvm_isAR(array, SJME_NVM_STRUCT_ARRAY_INSTANCE))
		return SJME_ERROR_MLE_CALL;

	/* Lock the array. */
	if (sjme_error_is(error = sjme_thread_spinLockGrab(
		&array->object.common.lock)))
		return sjme_error_vmError(inFrame, error);

	/* Remember the length, since we will be locking. */
	length = array->e.length;
	
	/* Length mismatch? */
	if (array->e.length != sjme_atomic_g(sjme_jint, &array->length))
		return SJME_ERROR_MEMORY_CORRUPTION;
	
	/* Get component class details. */
	isClass = sjme_atomic_g(sjme_jclass, &array->object.isClass);
	if (isClass == NULL)
	{
		error = SJME_ERROR_ILLEGAL_STATE;
		goto fail_noIsClass;
	}
	
	/* And the component type. */
	componentType = sjme_atomic_g(sjme_jclass, &isClass->componentType);
	if (componentType == NULL)
	{
		error = SJME_ERROR_ILLEGAL_STATE;
		goto fail_noComponentType;
	}

	/* Allocate a new array which uses the same type. */
	clone = NULL;
	if (sjme_error_is(error = sjme_nvm_instance_objectArrayNew(
		SJME_F_T(inFrame), SJME_AS_JARRAYP(&clone),
		componentType, length)) || clone == NULL)
		goto fail_alloc;
	
	/* Copy the array values. */
	if (sjme_error_is(error = sjme_nvm_instance_arrayCopyJ(
		array, 0,
		clone, 0, length, NULL)))
		goto fail_copy;
	
	/* Release lock. */
	if (sjme_error_is(error = sjme_thread_spinLockRelease(
		&array->object.common.lock, NULL)))
		return sjme_error_vmError(inFrame, error);

	/* Return the resultant clone. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = SJME_AS_JOBJECT(clone);
	return SJME_ERROR_NONE;

fail_copy:
fail_alloc:
fail_noIsClass:
fail_noComponentType:
	sjme_thread_spinLockRelease(&array->object.common.lock, NULL);
	return sjme_error_vmError(inFrame, error);
}
#pragma endregion(arrayClone)

#pragma region(arrayCopyboolean)
SJME_NVM_MLE_FUNCTION_DECL_ALT(arrayCopy, boolean)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(arrayCopyboolean)

#pragma region(arrayCopygeneric)
SJME_NVM_MLE_FUNCTION_DECL_ALT(arrayCopy, generic)
{
	sjme_jarray src, dst;
	sjme_jint srcOff, dstOff, len;
	sjme_jint mul;

	/* Gather inputs. */
	src = (sjme_jarray)argV[0].v.l;
	srcOff = argV[1].v.i;
	dst = (sjme_jarray)argV[2].v.l;
	dstOff = argV[3].v.i;
	len = argV[4].v.i;

	/* Check arguments. */
	if (src == NULL || dst == NULL ||
		!sjme_nvm_isAR(src, SJME_NVM_STRUCT_ARRAY_INSTANCE) ||
		!sjme_nvm_isAR(dst, SJME_NVM_STRUCT_ARRAY_INSTANCE) ||
		src->e.type != dst->e.type ||
		srcOff < 0 || (srcOff + len) < 0 || (srcOff + len) > src->e.length ||
		dstOff < 0 || (dstOff + len) < 0 || (dstOff + len) > dst->e.length ||
		len < 0)
		return SJME_ERROR_MLE_CALL;
	
	/* Length mismatch? */
	if (dst->e.length != sjme_atomic_g(sjme_jint, &dst->length))
		return SJME_ERROR_MEMORY_CORRUPTION;
	if (src->e.length != sjme_atomic_g(sjme_jint, &src->length))
		return SJME_ERROR_MEMORY_CORRUPTION;

	/* This is just a memmove, based on the actual type size. */
	mul = sjme_nvm_typeMul[src->e.type];
	memmove(sjme_po(&dst->e.values, dstOff * mul),
		sjme_po(&src->e.values, srcOff * mul),
		mul * len);

	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(arrayCopygeneric)

#pragma region(arrayFillboolean)
SJME_NVM_MLE_FUNCTION_DECL_ALT(arrayFill, boolean)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(arrayFillboolean)

#pragma region(arrayFillgeneric)
SJME_NVM_MLE_FUNCTION_DECL_ALT(arrayFill, generic)
{
#define MAX_BYTES 8
	sjme_jarray into;
	sjme_jint off, len;
	sjme_jint mul, i, dup;
	sjme_pointer at;
	sjme_jubyte raw[MAX_BYTES];
	
	/* Gather inputs. */
	into = (sjme_jarray)argV[0].v.l;
	off = argV[1].v.i;
	len = argV[2].v.i;

	/* Check arguments. */
	if (into == NULL ||
		!sjme_nvm_isAR(into, SJME_NVM_STRUCT_ARRAY_INSTANCE) ||
		off < 0 || len < 0 || (off + len) < 0 || (off + len) > into->e.length)
		return SJME_ERROR_MLE_CALL;
	
	/* Length mismatch? */
	if (into->e.length != sjme_atomic_g(sjme_jint, &into->length))
		return SJME_ERROR_MEMORY_CORRUPTION;

	/* Determine the value being written. */
	mul = sjme_nvm_typeMul[into->e.type];
	memmove(&raw[0], &argV[3].v, mul);

	/* We can optimize this more by filling more bytes at once if the value */
	/* is smaller. */
	dup = MAX_BYTES / mul;
	for (i = 1, at = &raw[mul]; i < dup;
		i++, at = sjme_po(at, mul))
		memmove(at, &raw[0], mul);

	/* Write the buffer into the target. */
	for (at = sjme_po(&into->e.values, off * mul);
		len > 0; len -= dup, at = sjme_po(at, MAX_BYTES))
		memmove(at, &raw[0],
			(len * mul < MAX_BYTES ? len * mul : MAX_BYTES));
	
	/* Length mismatch? */
	if (into->e.length != sjme_atomic_g(sjme_jint, &into->length))
		return SJME_ERROR_MEMORY_CORRUPTION;

	/* Success! */
	return SJME_ERROR_NONE;
#undef MAX_BYTES
}
#pragma endregion(arrayFillgeneric)

#pragma region(arrayIntsToBytes)
SJME_NVM_MLE_FUNCTION_DECL(arrayIntsToBytes)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(arrayIntsToBytes)

#pragma region(arrayLength)
SJME_NVM_MLE_FUNCTION_DECL(arrayLength)
{
	sjme_jarray array;

	/* Cannot be null. */
	array = (sjme_jarray)argV[0].v.l;
	if (array == NULL)
		return SJME_ERROR_MLE_CALL;
	
	/* If an array, get the length. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	if (sjme_nvm_isAR(array, SJME_NVM_STRUCT_ARRAY_INSTANCE))
	{
		/* Length mismatch? */
		if (array->e.length != sjme_atomic_g(sjme_jint, &array->length))
			return SJME_ERROR_MEMORY_CORRUPTION;
		
		argR->v.i = array->e.length;
	}
	else
		argR->v.i = -1;

	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(arrayLength)

#pragma region(arrayNew)
SJME_NVM_MLE_FUNCTION_DECL(arrayNew)
{
	sjme_errorCode error;
	sjme_jclass arrayType, componentType;
	sjme_jint length;
	sjme_jarray result;
	
	/* The class must be valid. */
	arrayType = (sjme_jclass)argV[0].v.l;
	if (!sjme_nvm_isAR(arrayType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Array cannot be negative. */
	length = argV[1].v.i;
	if (length < 0)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NEGATIVE_ARRAY_SIZE);
	
	/* Make sure the actual array type is initialized. */
	if (sjme_error_is(error = sjme_nvm_vmClass_checkInit(arrayType,
		SJME_F_T(inFrame))))
		return sjme_error_vmError(inFrame, error);
	
	/* Not an actual array type? */
	componentType = sjme_atomic_g(sjme_jclass, &arrayType->componentType);
	if (sjme_atomic_g(sjme_jint, &arrayType->numDimensions) <= 0 ||
		!sjme_nvm_isAR(componentType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Initialize the array. */
	result = NULL;
	if (sjme_error_is(error = sjme_nvm_instance_objectArrayNew(
		SJME_F_T(inFrame), &result, componentType, length)) || result == NULL)
	{
		/* Some other error? */
		if (!sjme_error_isOneOf(error,
			SJME_ERROR_INVALID_ARGUMENT,
			SJME_ERROR_NEGATIVE_ARRAY_SIZE,
			SJME_ERROR_TOO_LARGE,
			SJME_ERROR_OUT_OF_MEMORY,
			0))
			return sjme_error_vmError(inFrame, error);
		
		/* Normal MLE failure. */
		return sjme_error_mleCall(inFrame, error);
	}
	
	/* Return the resultant array. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)result;
	return SJME_ERROR_NONE;
}
#pragma endregion(arrayNew)

#pragma region(arrayShortsToBytes)
SJME_NVM_MLE_FUNCTION_DECL(arrayShortsToBytes)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(arrayShortsToBytes)

#pragma region(holdsLock)
SJME_NVM_MLE_FUNCTION_DECL(holdsLock)
{
	sjme_errorCode error;
	sjme_nvm_thread thread;
	sjme_jobject object;
	
	/* Grab arguments. */
	thread = (sjme_nvm_thread)argV[0].v.l;
	object = argV[1].v.l;
	
	/* Check arguments. */
	if (thread == NULL || object == NULL ||
		!sjme_nvm_isAR(thread, SJME_NVM_STRUCT_THREAD_INSTANCE) ||
		!sjme_nvm_isAR(object, SJME_NVM_STRUCT_ANY_OBJECT_INSTANCE))
		return SJME_ERROR_MLE_CALL;
	
	/* Do we own the monitor or not? */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	if (sjme_error_is(error = sjme_nvm_instance_monitorIsOwner(
		SJME_F_T(inFrame), object)))
	{
		/* Some other error? */
		if (error != SJME_ERROR_NOT_LOCK_OWNER)
			return sjme_error_vmError(inFrame, error);
		
		/* Does not own it. */
		argR->v.i = 0;
	}
	
	/* Owns it. */
	else
		argR->v.i = 1;
	
#if defined(SJME_CONFIG_DEBUG)
	sjme_message("LOCK OWNER(%p, %p): %d (actual %p)",
		thread, object, (int)argR->v.i,
		sjme_atomic_g(sjme_nvm_thread, &object->monitorOwner));
#endif
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(holdsLock)

#pragma region(identityHashCode)
SJME_NVM_MLE_FUNCTION_DECL(identityHashCode)
{
	sjme_jobject object;

	/* Grab arguments. */
	object = argV[0].v.l;

	/* Cannot be null, or an invalid object. */
	if (object == NULL ||
		!sjme_nvm_isAR(object, SJME_NVM_STRUCT_ANY_OBJECT_INSTANCE))
		return SJME_ERROR_MLE_CALL;
	
	/* Use the hash that is stored in the object. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = argV->v.l->identityHash;
	return SJME_ERROR_NONE;
}
#pragma endregion(identityHashCode)

#pragma region(isArray)
SJME_NVM_MLE_FUNCTION_DECL(isArray)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(isArray)

#pragma region(isInstance)
SJME_NVM_MLE_FUNCTION_DECL(isInstance)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(isInstance)

#pragma region(newInstance)
SJME_NVM_MLE_FUNCTION_DECL(newInstance)
{
	sjme_errorCode error;
	sjme_jclass inType;
	sjme_jobject result;

	/* Must be an actual class type. */
	inType = (sjme_jclass)argV[0].v.l;
	if (!sjme_nvm_isAR(inType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return SJME_ERROR_MLE_CALL;
	
	/* Create new object instance. */
	result = NULL;
	if (sjme_error_is(error = sjme_nvm_instance_objectNew(SJME_F_T(inFrame),
		-1, SJME_NVM_STRUCT_OBJECT_INSTANCE, &result,
		inType)) || result == NULL)
		return sjme_error_vmError(inFrame,
			sjme_error_defaultOr(error, SJME_ERROR_MLE_CALL));
	
	/* Call the default constructor. */
	if (sjme_error_is(error = sjme_nvm_instance_defaultInit(SJME_F_T(inFrame),
		NULL, result, "()V", 0, NULL)))
		return sjme_error_vmError(inFrame,
			sjme_error_defaultOr(error, SJME_ERROR_MLE_CALL));
	
	/* Note that types in NanoCoat are just pure classes, so they are 1:1. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = result;
	return SJME_ERROR_NONE;
}
#pragma endregion(newInstance)

#pragma region(notify)
SJME_NVM_MLE_FUNCTION_DECL(notify)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(notify)

#pragma region(wait)
SJME_NVM_MLE_FUNCTION_DECL(wait)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(wait)

/** Duplicate defines for arrayCopy. */
#define SJME_NVM_MLE_DEFINE_ARRAY_COPY(name, type) \
	SJME_NVM_MLE_DEFINE_ALT(arrayCopy, name, \
		SJME_MD(SJME_MD_V, SJME_MD_A##type SJME_MD_I SJME_MD_A##type \
			SJME_MD_I SJME_MD_I), \
		SJME_MP(SJME_MP_V, SJME_MP_L SJME_MP_I SJME_MP_L SJME_MP_I SJME_MP_I))

/** Duplicate defines for arrayFile. */
#define SJME_NVM_MLE_DEFINE_ARRAY_FILL(name, type, promote) \
	SJME_NVM_MLE_DEFINE_ALT(arrayFill, name, \
		SJME_MD(SJME_MD_V, SJME_MD_A##type SJME_MD_I SJME_MD_I \
			SJME_MD_##type), \
		SJME_MP(SJME_MP_V, SJME_MP_L SJME_MP_I SJME_MP_I #promote))

SJME_NVM_MLE_SHELF_DECLARE(ObjectShelf) =
{
	SJME_NVM_MLE_DEFINE(arrayCharsToBytes,
		SJME_MD(SJME_MD_V,
			SJME_MD_A(SJME_MD_C)
			SJME_MD_I
			SJME_MD_A(SJME_MD_B)
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MP_V,
			SJME_MP_L
			SJME_MP_I
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(arrayCheckStore,
		SJME_MD(SJME_MD_Z,
			SJME_MD_OBJECT
			SJME_MD_OBJECT),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L)),
	
	SJME_NVM_MLE_DEFINE_ARRAY_COPY(boolean, Z),
	SJME_NVM_MLE_DEFINE_ARRAY_COPY(generic, B),
	SJME_NVM_MLE_DEFINE_ARRAY_COPY(generic, S),
	SJME_NVM_MLE_DEFINE_ARRAY_COPY(generic, C),
	SJME_NVM_MLE_DEFINE_ARRAY_COPY(generic, I),
	SJME_NVM_MLE_DEFINE_ARRAY_COPY(generic, J),
	SJME_NVM_MLE_DEFINE_ARRAY_COPY(generic, F),
	SJME_NVM_MLE_DEFINE_ARRAY_COPY(generic, D),
	
	SJME_NVM_MLE_DEFINE(arrayClone,
		SJME_MD(SJME_MD_OBJECT, SJME_MD_OBJECT),
		SJME_MP(SJME_MP_L, SJME_MP_L)),
	
	SJME_NVM_MLE_DEFINE_ARRAY_FILL(boolean, Z, I),
	SJME_NVM_MLE_DEFINE_ARRAY_FILL(generic, B, I),
	SJME_NVM_MLE_DEFINE_ARRAY_FILL(generic, S, I),
	SJME_NVM_MLE_DEFINE_ARRAY_FILL(generic, C, I),
	SJME_NVM_MLE_DEFINE_ARRAY_FILL(generic, I, I),
	SJME_NVM_MLE_DEFINE_ARRAY_FILL(generic, J, J),
	SJME_NVM_MLE_DEFINE_ARRAY_FILL(generic, F, F),
	SJME_NVM_MLE_DEFINE_ARRAY_FILL(generic, D, D),
	
	SJME_NVM_MLE_DEFINE(arrayLength,
		SJME_MD(SJME_MD_I,
			SJME_MD_OBJECT),
		SJME_MP(SJME_MP_I,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(arrayIntsToBytes,
		SJME_MD(SJME_MD_V,
			SJME_MD_A(SJME_MD_I)
			SJME_MD_I
			SJME_MD_A(SJME_MD_B)
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MP_V,
			SJME_MP_L
			SJME_MP_I
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(arrayNew,
		SJME_MD(SJME_MD_OBJECT,
			SJME_MD_CLASS
			SJME_MD_I),
		SJME_MP(SJME_MP_L,
			SJME_MP_L
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(arrayShortsToBytes,
		SJME_MD(SJME_MD_V,
			SJME_MD_A(SJME_MD_S)
			SJME_MD_I
			SJME_MD_A(SJME_MD_B)
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MP_V,
			SJME_MP_L
			SJME_MP_I
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(holdsLock,
		SJME_MD(SJME_MD_Z,
			SJME_MD_THREAD
			SJME_MD_OBJECT),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(identityHashCode,
		SJME_MD(SJME_MD_I,
			SJME_MD_OBJECT),
		SJME_MP(SJME_MP_I,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(isArray,
		SJME_MD(SJME_MD_Z,
			SJME_MD_OBJECT),
		SJME_MP(SJME_MP_I,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(isInstance,
		SJME_MD(SJME_MD_Z,
			SJME_MD_OBJECT
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(newInstance,
		SJME_MD(SJME_MD_OBJECT,
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(notify,
		SJME_MD(SJME_MD_I,
			SJME_MD_OBJECT
			SJME_MD_Z),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(wait,
		SJME_MD(SJME_MD_I,
			SJME_MD_OBJECT
			SJME_MD_J
			SJME_MD_I),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_J
			SJME_MP_I)),
	
	SJME_NVM_MLE_STOP()
};
