/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

#include "sjme/nvm/task.h"
#include "sjme/nvm/boot.h"
#include "sjme/nvm/nvm.h"
#include "sjme/nvm/nvmFunc.h"
#include "sjme/nvm/payload.h"
#include "sjme/nvm/loop.h"
#include "sjme/nvm/mleShelves.h"
#include "test.h"

#include "sjme/nvm/cleanup.h"
#include "sjme/nvm/instanceInspect.h"

typedef struct sjme_test_nano_result
{
	/** Was this captured? */
	sjme_jboolean captured;

	/** The value captured. */
	sjme_jvalueTyped value;
	
	/** The string captured. */
	sjme_charSeq string;
	
	/** The strings captured. */
	sjme_list(sjme_charSeq)* strings;
	
	/** The exception captured. */
	sjme_charSeq exception;
} sjme_test_nano_result;

static sjme_errorCode sjme_test_makeArrayPrimitive(
	sjme_nvm_frame inFrame,
	sjme_basicTypeId javaType,
	sjme_jvalueTyped* argR,
	sjme_jint argC,
	sjme_jvalueTyped* argV)
{
	sjme_errorCode error;
	sjme_jarray array;
	sjme_jint i, len;
	
	if (inFrame == NULL || argR == NULL || argV == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	/* Create the array. */
	array = NULL;
	len = argV[0].v.i;
	if (sjme_error_is(error = sjme_nvm_instance_objectArrayNewT(
		SJME_F_T(inFrame), &array, javaType, len)) ||
		array == NULL)
		return sjme_error_default(error);
	
	/* Return it. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)array;
	return SJME_ERROR_NONE;
}

#pragma region(makeArrayByte)
SJME_NVM_MLE_FUNCTION_DECL(makeArrayByte)
{
	return sjme_test_makeArrayPrimitive(inFrame,
		SJME_BASIC_TYPE_ID_BOOLEAN, argR, argC, argV);
}
#pragma endregion(makeArrayByte)

#pragma region(makeArrayChar)
SJME_NVM_MLE_FUNCTION_DECL(makeArrayChar)
{
	return sjme_test_makeArrayPrimitive(inFrame,
		SJME_BASIC_TYPE_ID_CHARACTER, argR, argC, argV);
}
#pragma endregion(makeArrayChar)

#pragma region(makeArrayDouble)
SJME_NVM_MLE_FUNCTION_DECL(makeArrayDouble)
{
	return sjme_test_makeArrayPrimitive(inFrame,
		SJME_BASIC_TYPE_ID_DOUBLE, argR, argC, argV);
}
#pragma endregion(makeArrayDouble)

#pragma region(makeArrayFloat)
SJME_NVM_MLE_FUNCTION_DECL(makeArrayFloat)
{
	return sjme_test_makeArrayPrimitive(inFrame,
		SJME_BASIC_TYPE_ID_FLOAT, argR, argC, argV);
}
#pragma endregion(makeArrayFloat)

#pragma region(makeArrayInt)
SJME_NVM_MLE_FUNCTION_DECL(makeArrayInt)
{
	return sjme_test_makeArrayPrimitive(inFrame,
		SJME_BASIC_TYPE_ID_INTEGER, argR, argC, argV);
}
#pragma endregion(makeArrayInt)

#pragma region(makeArrayLong)
SJME_NVM_MLE_FUNCTION_DECL(makeArrayLong)
{
	return sjme_test_makeArrayPrimitive(inFrame,
		SJME_BASIC_TYPE_ID_LONG, argR, argC, argV);
}
#pragma endregion(makeArrayLong)

#pragma region(makeArrayShort)
SJME_NVM_MLE_FUNCTION_DECL(makeArrayShort)
{
	return sjme_test_makeArrayPrimitive(inFrame,
		SJME_BASIC_TYPE_ID_SHORT, argR, argC, argV);
}
#pragma endregion(makeArrayShort)

#pragma region(makeArrayBoolean)
SJME_NVM_MLE_FUNCTION_DECL(makeArrayBoolean)
{
	return sjme_test_makeArrayPrimitive(inFrame,
		SJME_BASIC_TYPE_ID_BOOLEAN, argR, argC, argV);
}
#pragma endregion(makeArrayBoolean)

#pragma region(makeArrayNull)
SJME_NVM_MLE_FUNCTION_DECL(makeArrayNull)
{
	/* Just return null. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = NULL;
	return SJME_ERROR_NONE;
}
#pragma endregion(makeArrayNull)

#pragma region(makeArrayString)
SJME_NVM_MLE_FUNCTION_DECL(makeArrayString)
{
#define BUF_SIZE 32
	sjme_errorCode error, otherError;
	sjme_jint i, len;
	sjme_jarray rv;
	sjme_cchar buf[BUF_SIZE];
	sjme_jstring element;
	
	/* Array cannot be negative. */
	len = argV[0].v.i;
	if (len < 0)
		return sjme_die("Negative array size.");

	/* Directly allocate array. */
	rv = NULL;
	if (sjme_error_is(error = sjme_nvm_instance_objectArrayNew(
		SJME_F_T(inFrame), &rv,
		sjme_nvm_task_commonClassR(SJME_F_T(inFrame),
			SJME_NVM_COMMON_STRING), len)) || rv == NULL)
		goto fail_allocArray;
	
	/* Setup string values in the array. */
	for (i = 0; i < len; i++)
	{
		/* Build a sample string. */
		memset(buf, 0, sizeof(buf));
		snprintf(buf, BUF_SIZE - 1,
			"string%d", i);
		buf[BUF_SIZE - 1] = '\0';
		
		/* Create string, do not make intern strings. */
		element = NULL;
		if (sjme_error_is(error = sjme_nvm_task_threadStringValueOfUtf(
			SJME_F_T(inFrame), (sjme_jstring*)&element,
			SJME_JNI_FALSE, buf)) || element == NULL)
			goto fail_stringValue;
		
		/* These do need to be counted up. */
		if (sjme_error_is(error = sjme_nvm_vmField_cisSetS(
			&rv->e, i, NULL, SJME_VLS_JOBJECT(element))))
			goto fail_arraySet;
	}
	
	/* Return the array. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)rv;
	return SJME_ERROR_NONE;
	
fail_stringValue:
fail_arraySet:
fail_allocArray:
	/* Deallocate. */
	if (rv != NULL)
	{
		if (sjme_error_is(otherError = sjme_nvm_instance_countDown(
			(sjme_jobject)rv)))
			return sjme_error_vmError(inFrame, otherError);
	}
	
	return sjme_error_vmError(inFrame, error);
#undef BUF_SIZE
}
#pragma endregion(makeArrayString)

#pragma region(resultprimitive)
SJME_NVM_MLE_FUNCTION_DECL_ALT(result, primitive)
{
	sjme_test_nano_result* result;
	
	/* Recover result. */
	result = SJME_F_S(inFrame)->hookData;
	if (result == NULL)
		return sjme_die("No hookData.");
	
	/* Result can only be called once! */
	if (result->captured)
		return sjme_die("Result already captured.");
	
	/* Set test string result. */
	result->captured = SJME_JNI_TRUE;
	result->value.t = argV[0].t;
	result->value.v.i = argV[0].v.i;
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(resultprimitive)

#pragma region(resultstring)
SJME_NVM_MLE_FUNCTION_DECL_ALT(result, string)
{
	sjme_errorCode error;
	sjme_test_nano_result* result;
	sjme_jstring string;
	
	/* String cannot be null. */
	string = (sjme_jstring)argV[0].v.l;
	if (string < 0)
		return sjme_die("Null string.");
	
	/* Recover result. */
	result = SJME_F_S(inFrame)->hookData;
	if (result == NULL)
		return sjme_die("No hookData.");
	
	/* Result can only be called once! */
	if (result->captured)
		return sjme_die("Result already captured.");
	
	/* Set test string result. */
	result->captured = SJME_JNI_TRUE;
	result->value.t = SJME_JAVA_TYPE_ID_OBJECT;
	
	/* Duplicate string so the object can go through normal GC. */
	if (sjme_error_is(error = sjme_charSeq_dup(SJME_F_S(inFrame)->allocPool,
		&result->string,
		sjme_atomic_g(sjme_charSeq, &string->seq))) ||
		result->string == NULL)
		return sjme_die("Failed to dup string: %d", error);
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(resultstring)

#pragma region(resultprimitives)
SJME_NVM_MLE_FUNCTION_DECL_ALT(result, primitives)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(resultprimitives)

#pragma region(resultstrings)
SJME_NVM_MLE_FUNCTION_DECL_ALT(result, strings)
{
	sjme_errorCode error;
	sjme_test_nano_result* result;
	sjme_jarray strings;
	sjme_jstring string;
	sjme_jint len, i;
	sjme_list(sjme_charSeq)* storage;
	
	/* The input array cannot be null. */
	strings = (sjme_jarray)argV[0].v.l;
	if (sjme_error_is(error = sjme_nvm_instance_arrayCheck(strings,
		SJME_BASIC_TYPE_ID_OBJECT)))
		return sjme_die("Not an object array (%d).", (int)error);
	
	/* Recover result. */
	result = SJME_F_S(inFrame)->hookData;
	if (result == NULL)
		return sjme_die("No hookData.");
	
	/* Result can only be called once! */
	if (result->captured)
		return sjme_die("Result already captured.");
	
	/* Setup resultant string list. */
	len = strings->e.length;
	storage = NULL;
	if (sjme_error_is(error = sjme_list_alloc(
		SJME_F_S(inFrame)->allocPool,
		len, &storage, sjme_charSeq, 0)) || storage == NULL)
		return sjme_die("Failed to alloc (%d).", (int)error);
	
	/* Copy all the string references. */
	for (i = 0; i < len; i++)
	{
		/* Get string value here. */
		string = NULL;
		if (sjme_error_is(error = sjme_nvm_instance_arrayGetC(
			SJME_F_T(inFrame),
			strings, SJME_NVM_COMMON_STRING, i,
			SJME_AS_JOBJECTP(&string))))
			return sjme_die("Could not get value (%d).", (int)error);
		
		/* Do not try dupping null string, however it is still valid. */
		if (string == NULL)
			continue;
		
		/* Copy the seq out. */
		if (sjme_error_is(error = sjme_charSeq_dup(
			SJME_F_S(inFrame)->allocPool, &storage->elements[i],
			sjme_atomic_g(sjme_charSeq, &string->seq))) ||
			storage->elements[i] == NULL)
			return sjme_die("Could not dup string (%d).", (int)error);
	}
	
	/* Set test string result. */
	result->captured = SJME_JNI_TRUE;
	result->value.t = SJME_JAVA_TYPE_ID_OBJECT;
	result->strings = storage;
	
	/* Success! */
	return SJME_ERROR_NONE;
	
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
#if 0
	if (sjme_error_is(error = ))
		return sjme_die("Failed to allocate array: %d", error);
	
	/* Duplicate array so the object can go through normal GC. */
	
	
	if (sjme_error_is(error = sjme_charSeq_dup(SJME_F_S(inFrame)->allocPool,
		&result->string,
		sjme_atomic_g(sjme_charSeq, &string->seq))) ||
		result->string == NULL)
		return sjme_die("Failed to dup string: %d", error);
	
	/* Success! */
	return SJME_ERROR_NONE;
#endif
}
#pragma endregion(resultstrings)

#pragma region(resultvoid)
SJME_NVM_MLE_FUNCTION_DECL_ALT(result, void)
{
	sjme_test_nano_result* result;
	
	/* Recover result. */
	result = SJME_F_S(inFrame)->hookData;
	if (result == NULL)
		return sjme_die("No hookData.");
	
	/* Result can only be called once! */
	if (result->captured)
		return sjme_die("Result already captured.");
	
	/* Set test string result. */
	result->captured = SJME_JNI_TRUE;
	result->value.t = SJME_JAVA_TYPE_ID_VOID;
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(resultvoid)

SJME_NVM_MLE_SHELF_DECLARE(NanoShelf) =
{
	SJME_NVM_MLE_DEFINE(makeArrayByte,
		SJME_MD(SJME_MD_A(SJME_MD_B), SJME_MD_I),
		SJME_MP(SJME_MP_OBJECT, SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(makeArrayChar,
		SJME_MD(SJME_MD_A(SJME_MD_C), SJME_MD_I),
		SJME_MP(SJME_MP_OBJECT, SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(makeArrayDouble,
		SJME_MD(SJME_MD_A(SJME_MD_D), SJME_MD_I),
		SJME_MP(SJME_MP_OBJECT, SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(makeArrayFloat,
		SJME_MD(SJME_MD_A(SJME_MD_F), SJME_MD_I),
		SJME_MP(SJME_MP_OBJECT, SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(makeArrayInt,
		SJME_MD(SJME_MD_A(SJME_MD_I), SJME_MD_I),
		SJME_MP(SJME_MP_OBJECT, SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(makeArrayLong,
		SJME_MD(SJME_MD_A(SJME_MD_J), SJME_MD_I),
		SJME_MP(SJME_MP_OBJECT, SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(makeArrayShort,
		SJME_MD(SJME_MD_A(SJME_MD_S), SJME_MD_I),
		SJME_MP(SJME_MP_OBJECT, SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(makeArrayBoolean,
		SJME_MD(SJME_MD_A(SJME_MD_Z), SJME_MD_I),
		SJME_MP(SJME_MP_OBJECT, SJME_MP_I)),
	
	SJME_NVM_MLE_DEFINE(makeArrayNull,
		SJME_MD(SJME_MD_A(SJME_MD_STRING), SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_OBJECT, SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(makeArrayString,
		SJME_MD(SJME_MD_A(SJME_MD_STRING), SJME_MD_I),
		SJME_MP(SJME_MP_OBJECT, SJME_MP_I)),
	
	SJME_NVM_MLE_DEFINE_ALT(result, primitive,
		SJME_MD(SJME_MD_V, SJME_MD_D),
		SJME_MP(SJME_MP_V, SJME_MP_D)),
	SJME_NVM_MLE_DEFINE_ALT(result, primitive,
		SJME_MD(SJME_MD_V, SJME_MD_F),
		SJME_MP(SJME_MP_V, SJME_MP_F)),
	SJME_NVM_MLE_DEFINE_ALT(result, primitive,
		SJME_MD(SJME_MD_V, SJME_MD_I),
		SJME_MP(SJME_MP_V, SJME_MP_I)),
	SJME_NVM_MLE_DEFINE_ALT(result, primitive,
		SJME_MD(SJME_MD_V, SJME_MD_J),
		SJME_MP(SJME_MP_V, SJME_MP_J)),
	
	SJME_NVM_MLE_DEFINE_ALT(result, string,
		SJME_MD(SJME_MD_V, SJME_MD_STRING),
		SJME_MP(SJME_MP_V, SJME_MP_OBJECT)),
	
	SJME_NVM_MLE_DEFINE_ALT(result, primitives,
		SJME_MD(SJME_MD_V, SJME_MD_A(SJME_MD_B)),
		SJME_MP(SJME_MP_V, SJME_MP_OBJECT)),
	SJME_NVM_MLE_DEFINE_ALT(result, primitives,
		SJME_MD(SJME_MD_V, SJME_MD_A(SJME_MD_C)),
		SJME_MP(SJME_MP_V, SJME_MP_OBJECT)),
	SJME_NVM_MLE_DEFINE_ALT(result, primitives,
		SJME_MD(SJME_MD_V, SJME_MD_A(SJME_MD_D)),
		SJME_MP(SJME_MP_V, SJME_MP_OBJECT)),
	SJME_NVM_MLE_DEFINE_ALT(result, primitives,
		SJME_MD(SJME_MD_V, SJME_MD_A(SJME_MD_F)),
		SJME_MP(SJME_MP_V, SJME_MP_OBJECT)),
	SJME_NVM_MLE_DEFINE_ALT(result, primitives,
		SJME_MD(SJME_MD_V, SJME_MD_A(SJME_MD_I)),
		SJME_MP(SJME_MP_V, SJME_MP_OBJECT)),
	SJME_NVM_MLE_DEFINE_ALT(result, primitives,
		SJME_MD(SJME_MD_V, SJME_MD_A(SJME_MD_J)),
		SJME_MP(SJME_MP_V, SJME_MP_OBJECT)),
	SJME_NVM_MLE_DEFINE_ALT(result, primitives,
		SJME_MD(SJME_MD_V, SJME_MD_A(SJME_MD_S)),
		SJME_MP(SJME_MP_V, SJME_MP_OBJECT)),
	SJME_NVM_MLE_DEFINE_ALT(result, primitives,
		SJME_MD(SJME_MD_V, SJME_MD_A(SJME_MD_Z)),
		SJME_MP(SJME_MP_V, SJME_MP_OBJECT)),
	
	SJME_NVM_MLE_DEFINE_ALT(result, strings,
		SJME_MD(SJME_MD_V, SJME_MD_A(SJME_MD_STRING)),
		SJME_MP(SJME_MP_V, SJME_MP_OBJECT)),
	
	SJME_NVM_MLE_DEFINE_ALT(result, void,
		SJME_MD(SJME_MD_V, SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_V, SJME_MDMP___NO_ARGS__)),
	
	SJME_NVM_MLE_STOP()
};

static sjme_errorCode sjme_test_nano_nativeCall(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_jmethodID methodID,
	sjme_attrInNotNull sjme_nvm_class_methodInfo methodInfo,
	sjme_attrInNotNull sjme_jvalueTyped* argR,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNullable sjme_jvalueTyped* argV)
{
	sjme_test_nano_result* result;
	
	if (inFrame == NULL || methodID == NULL || argR == NULL || argR == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	if (argC < 0)
		return SJME_ERROR_INVALID_ARGUMENT;

	if (argC > 0 && argV == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	/* Recover result. */
	result = SJME_F_S(inFrame)->hookData;
	if (result == NULL)
		return SJME_ERROR_ILLEGAL_STATE;

	/* Is this the correct class and method? */
	if (!sjme_charSeq_equalsUtfR(sjme_atomic_g(sjme_nvm_class_info,
		&methodInfo->inClass)->name->seq, "nano/NanoShelf"))
		return SJME_ERROR_UNKNOWN_NATIVE_FUNCTION;
	
	/* Forward MLE call. */
	return sjme_mle_mleCallShelfM(inFrame, &sjme_nvm_mleNanoShelf[0],
		methodID->member.name->seq,
		methodID->member.type->seq,
		argR, argC, argV);
}

static sjme_errorCode sjme_test_nano_uncaught(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInNotNull sjme_jthrowable uncaught)
{
	sjme_errorCode error;
	sjme_test_nano_result* result;
	
	if (inThread == NULL || uncaught == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Recover result. */
	result = SJME_F_S(inThread)->hookData;
	if (result == NULL)
		return SJME_ERROR_ILLEGAL_STATE;
	
	/* An exception was captured. */
	result->captured = SJME_JNI_TRUE;
	result->value.t = SJME_NUM_JAVA_TYPE_IDS;
	
	/* Duplicate string so the object can go through normal GC. */
	if (sjme_error_is(error = sjme_charSeq_dup(SJME_T_S(inThread)->allocPool,
		&result->exception, sjme_atomic_g(sjme_jclass, 
			&uncaught->object.isClass)->fieldName)) ||
		result->exception == NULL)
		return sjme_die("Failed to dup string: %d", error);
	
	/* Success! */
	return SJME_ERROR_NONE;
}

static const sjme_nvm_stateHooks sjme_test_nano_hooks =
{
	sjme_sm(.gc, NULL),
	sjme_sm(.nativeCall, sjme_test_nano_nativeCall),
	sjme_sm(.uncaught, sjme_test_nano_uncaught),
};

static sjme_errorCode sjme_test_checkAnnotation(
	sjme_attrInNotNull sjme_nvm_class_annotation expected,
	sjme_attrInNotNull sjme_test_nano_result* result)
{
	sjme_jint i, n, j, z, t, matched;
	sjme_list(sjme_nvm_class_annotationValue)* values;
	sjme_nvm_class_annotationValue* value;
	sjme_charSeq sa, sb;
	const sjme_nvm_class_annotationValue* elemVal;
	
	if (expected == NULL || result == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* There are no values? */
	values = expected->values;
	if (values == NULL || expected->numValues <= 0 ||
		values->length <= 0)
		return SJME_ERROR_NANOTEST_EXPECTED_NO_VALUE;
	
	/* Go through and find the matching annotation value. */
	matched = 0;
	for (i = 0, n = values->length; i < n; i++)
	{
		/* The value this is checking against. */
		value = &values->elements[i];
		
		/* Java type value. */
		if (sjme_charSeq_equalsUtfR(value->fieldName->seq,
			"expectedInteger") &&
			value->value.java.v.i != INT32_MIN)
		{
			if (result->captured &&
				result->value.t == SJME_JAVA_TYPE_ID_INTEGER &&
				0 == memcmp(&value->value.java.v.i,
					&result->value.v.i,
					sizeof(result->value.v.i)))
				matched++;
		}
		else if (sjme_charSeq_equalsUtfR(value->fieldName->seq,
			"expectedLong") &&
			value->value.java.v.j.full != INT64_MIN)
		{
			if (result->captured &&
				result->value.t == SJME_JAVA_TYPE_ID_LONG &&
				0 == memcmp(&value->value.java.v.j,
					&result->value.v.j,
					sizeof(result->value.v.j)))
				matched++;
		}
		else if (sjme_charSeq_equalsUtfR(value->fieldName->seq,
			"expectedFloat") &&
			value->value.java.v.f.bits != INT32_C(2143289344))
		{
			if (result->captured &&
				result->value.t == SJME_JAVA_TYPE_ID_FLOAT &&
				0 == memcmp(&value->value.java.v.f,
					&result->value.v.f,
					sizeof(result->value.v.f)))
				matched++;
		}
		else if (sjme_charSeq_equalsUtfR(value->fieldName->seq,
			"expectedDouble") &&
			value->value.java.v.d.longBits != INT64_C(9221120237041090560))
		{
			if (result->captured &&
				result->value.t == SJME_JAVA_TYPE_ID_DOUBLE &&
				0 == memcmp(&value->value.java.v.d,
					&result->value.v.d,
					sizeof(result->value.v.d)))
				matched++;
		}
		
		/* Exception. */
		else if (sjme_charSeq_equalsUtfR(value->fieldName->seq,
			"thrown") &&
			value->value.string != NULL)
		{
			/* Is this the same one? */
			if (sjme_charSeq_equalsR(value->value.string->seq,
				result->exception))
				matched++;
		}
		
		/* String. */
		else if (sjme_charSeq_equalsUtfR(value->fieldName->seq,
			"expectedString") &&
			value->value.string != NULL)
		{
			/* Is this the same string? */
			if (result->string != NULL &&
				sjme_charSeq_equalsR(value->value.string->seq,
				result->string))
				matched++;
		}
		
		/* Void, as nothing can directly use void. */
		else if (sjme_charSeq_equalsUtfR(value->fieldName->seq,
			"expectedVoid") &&
			value->value.java.v.i != 0)
		{
			if (result->captured &&
				result->value.t == SJME_JAVA_TYPE_ID_VOID)
				matched++;
		}
		
		/* Expected strings. */
		else if (sjme_charSeq_equalsUtfR(value->fieldName->seq,
			"expectedStrings") &&
			value->value.array != NULL)
		{
			if (result->captured && result->strings != NULL)
			{
				/* Need to count totals. */
				t = 0;
				for (j = 0, z = result->strings->length; j < z; j++)
				{
					elemVal = &value->value.array->elements[j];

					/* Ignore non-strings. */
					if (elemVal->tag != 
						SJME_NVM_CLASS_ANNOTATION_TAG_STRING)
						continue;
					
					/* Get both strings. */
					/* Note that NULL is valid, since annotations cannot */
					/* contain null, "null" is an alias for null. */ 
					sa = result->strings->elements[j];
					sb = (elemVal->value.string == NULL ||
						sjme_charSeq_equalsUtfR(elemVal->value.string->seq,
							"null") ? NULL :
						elemVal->value.string->seq);
					
					/* Hopefully they are the same, or both null. */
					if (sjme_charSeq_equalsR(sa, sb))
						t++;
				}
				
				/* Same match count? */
				if (t == result->strings->length)
					matched++;
			}
		}
		
		/* Unknown. */
		else
		{
			sjme_todo("Unknown/unhandled annotation: %s",
				sjme_charSeq_tempUtf(value->fieldName->seq));
			return sjme_error_notImplemented(0);
		}
	}
	
	/* Were matches found? */
	if (matched > 0)
	{
		/* If there are multiple matches, then something is very wrong. */
		if (matched != 1)
		{
			sjme_emitB("Test matched %d expected values!", (int)matched);
			return SJME_ERROR_NOT_MATCHED;
		}
		
		/* Otherwise, success! */
		return SJME_ERROR_NONE;
	}
	
	/* None found. */
	return SJME_ERROR_NOT_MATCHED;
}

/**
 * NanoTests are meant to be as light as possible, only requiring the
 * target class and anything it relies upon. The purpose of these is to
 * make it so debugging issues is far easier to figure out, as there is
 * far simpler JVM state to sift through.
 * 
 * @param argc Argument count.
 * @param argv Arguments.
 * @return Standard exit codes.
 * @since 2025/09/24
 */
int main(int argc, sjme_lpstr* argv)
{
#define BUF_SIZE 128
	sjme_errorCode error;
	sjme_alloc_pool runPool, paramPool;
	sjme_nvm_bootParam bootParam;
	sjme_jint exitCode, i, n;
	sjme_seekable bootSeek;
	sjme_nvm_rom_suite bootSuite;
	sjme_list(sjme_lpstr)* classpath;
	sjme_list(sjme_lpstr)* mainArgs;
	sjme_nvm inState;
	sjme_jboolean terminated, skipMemCheck, skipClean;
	const sjme_nal* nal;
	sjme_lpstr classpathSplice;
	sjme_test_nano_result result;
	sjme_jint allocCount;
	sjme_jclass mainClass;
	sjme_nvm_task mainTask;
	sjme_cchar mainName[BUF_SIZE];
	sjme_list(sjme_nvm_class_annotation)* annotations;
	sjme_nvm_class_annotation annotation;
	
	/* Incorrect number of arguments? */
	if (argc < 6 || argv[5] == NULL)
	{
		sjme_message("Not enough arguments to NanoTest executable.");
		return EXIT_FAILURE;
	}

	/* Register the crash handler. */
	sjme_debug_crashRegister();
	
	/* Debug. */
	for (i = 0; i < argc; i++)
		sjme_message("argv[%d]: %s", i, argv[i]);
	
	/* Use default NAL to obtain the boot Jar. */
	nal = &sjme_nal_default;
	
	/* Allocate main pool. */
	runPool = NULL;
	if (sjme_error_is(error = sjme_alloc_poolInitMalloc(&runPool,
		SJME_JVM_INIT_MEMORY)) || runPool == NULL)
		goto fail_poolInit;
	
	/* Allocate parameter pool. */
#if 1
	paramPool = runPool;
#else
	paramPool = NULL;
	if (sjme_error_is(error = sjme_alloc_poolInitMalloc(&paramPool,
		SJME_JVM_INIT_MEMORY_AUX_TINY)) || paramPool == NULL)
		goto fail_poolInit;
#endif
	
	/* Open seekable to the boot Jar. */
	bootSeek = NULL;
	if (sjme_error_is(error = nal->fileOpen(paramPool, argv[1],
		&bootSeek, SJME_NAL_OPEN_READ,
		SJME_NAL_ADVISE_WHOLE_RANDOM)) || bootSeek == NULL)
		goto fail_openBootJar;
	
	/* Load boot suite. */
	bootSuite = NULL;
	if (sjme_error_is(error = sjme_nvm_rom_suiteFromZipSeekable(
		paramPool, &bootSuite, bootSeek, SJME_NVM_BOOT_CLUTTER_RELEASE)) ||
		bootSuite == NULL)
		goto fail_loadBootJar;
	
	/* Splice up the classpath. */
	n = strlen(argv[3]) + 1;
	classpathSplice = NULL;
	if (sjme_error_is(error = sjme_alloc(paramPool, n + 1,
		(sjme_pointer*)&classpathSplice)) || classpathSplice == NULL)
		goto fail_splicePath;
	
	/* Turn colons into NULs for splitting. */
	for (i = 0; i < n; i++)
		if (argv[3][i] == ':')
			classpathSplice[i] = '\0';
		else
			classpathSplice[i] = argv[3][i];
	classpathSplice[n] = '\0';
	
	/* Setup classpath to use. */
	classpath = NULL;
	if (sjme_error_is(error = sjme_list_flattenArgNul(paramPool,
		&classpath, classpathSplice)) ||
		classpath == NULL)
		goto fail_initClasspath;

	/* No longer needed. */
	if (sjme_error_is(error = sjme_alloc_free(classpathSplice)))
		goto fail_freeSplice;
	classpathSplice = NULL;
	
	/* Debug. */
	for (i = 0; i < classpath->length; i++)
		sjme_message("classpath[%d]: %s", i, classpath->elements[i]);
		
	/* Setup main arguments to use, of which there are none. */
	mainArgs = NULL;
	if (sjme_error_is(error = sjme_list_alloc(paramPool, 0, &mainArgs,
		sjme_lpstr, 0)) || mainArgs == NULL)
		goto fail_initMainArgs;

	/* Clear result for later test expectations. */
	memset(&result, 0, sizeof(result));
	result.value.t = SJME_JAVA_TYPE_ID_VOID;
	
	/* Setup boot parameters. */
	memset(&bootParam, 0, sizeof(bootParam));
	bootParam.nal = &sjme_nal_test;
	bootParam.bootSuite = bootSuite;
	bootParam.freeBootSuite = SJME_JNI_TRUE;
	bootParam.runTarget.mainClass = argv[4];
	bootParam.runTarget.byName = (sjme_list(sjme_lpcstr)*)classpath;
#if 0
	bootParam.freeMainClassPathByName = SJME_JNI_TRUE;
#endif
	bootParam.runTarget.mainArgs = (sjme_list(sjme_lpcstr)*)mainArgs;
#if 0
	bootParam.freeMainArgs = SJME_JNI_TRUE;
#endif
	bootParam.extraCloseHandle = SJME_AS_CLOSEABLE(bootSeek);

	/* Hooks specifically for NanoTest. */
	bootParam.hooks = &sjme_test_nano_hooks;
	bootParam.hookData = &result;

	/* JDWP Debugging. */
	bootParam.jdwpAddress = "localhost";
	bootParam.jdwpPort = 5005;
	bootParam.jdwpListening = SJME_JNI_FALSE;
	
	/* ScritchUI is not used for nano tests. */
	bootParam.noScritchUi = SJME_JNI_TRUE;
	
	/* Skip the memory check? */
	skipMemCheck = SJME_JNI_FALSE;
	if (argv[5][0] == 'M' || argv[5][0] == 'C')
		skipMemCheck = SJME_JNI_TRUE;
	
	/* Skip all cleaning? This is for logic sanity. */
	skipClean = SJME_JNI_FALSE;
	if (argv[5][0] == 'C')
	{
		skipClean = SJME_JNI_TRUE;
		bootParam.noCleaning = SJME_JNI_TRUE;
	}
	
	/* Boot the virtual machine. */
	inState = NULL;
	mainTask = NULL;
	if (sjme_error_is(error = sjme_nvm_boot(runPool,
		&bootParam, &inState, &mainTask)) ||
		inState == NULL || mainTask == NULL)
		goto fail_boot;

	/* Convert main class to slashes. */
	memset(&mainName, 0, sizeof(mainName));
	snprintf(mainName, BUF_SIZE - 1, "%s", argv[4]);
	for (i = 0; i < BUF_SIZE; i++)
		if (mainName[i] == '.')
			mainName[i] = '/';
	
	/* Locate the main class, to get the expected value. */
	mainClass = NULL;
	if (sjme_error_is(error = sjme_nvm_vmClass_loaderLoadU(
		mainTask->classLoader, &mainClass,
		sjme_atomic_g(sjme_nvm_thread, &mainTask->globals.mainThread),
		mainName, SJME_JNI_TRUE)) || mainClass == NULL)
		goto fail_findMain;
	
	/* There needs to be defined annotations. */
	annotations = SJME_CL_I(mainClass)->annotations;
	if (annotations == NULL || annotations->length <= 0)
	{
		error = SJME_ERROR_NANOTEST_NO_ANNOTATIONS;
		goto fail_noAnnotations;
	}
	
	/* Parse the detail annotation. */
	for (i = 0, n = annotations->length; i < n; i++)
	{
		/* Skip blanks. */
		annotation = annotations->elements[i];
		if (annotation == NULL)
			continue;
		
		/* Ignore non-NanoDetails, as those belong to something else. */
		if (!sjme_charSeq_equalsUtfR(annotation->className->seq,
			"Lnano/NanoDetails;"))
			continue;
		
		/* We found the annotation we are looking for. */
		break;
	}

	/* Iterate the virtual machine loop. */
	sjme_messageB("++++++++++++++++++++++++++++++++++++++++++++++++++++++++");
	for (terminated = SJME_JNI_FALSE; !terminated;)
	{
		/* Let other threads run. */
		sjme_thread_yield();
		
		/* Ticker tape. */
		sjme_emitB("--------------------------------------------------------");
		
		/* Emit a backtrace for the current test progress. */
		sjme_nvm_task_stackTraceThread(
			sjme_atomic_g(sjme_nvm_thread, &mainTask->globals.mainThread));
		
		/* Tick the virtual machine. */
		if (sjme_error_is(error = sjme_nvm_loop_tick(inState,
			SJME_TEST_TICK_RATE,
			NULL, &terminated, SJME_JNI_FALSE)))
		{
			/* Fail unless this was interrupted. */
			if (error == SJME_ERROR_INTERRUPTED)
				continue;
			
			/* Uncaught exception, which is what we might want, however */
			/* the hook and cleanup were already called. */
			else if (error == SJME_ERROR_UNCAUGHT_EXCEPTION)
				break;
			
			/* Everything else. */
			else
			{
				/* Fail tape. */
				sjme_emitB(
					"!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!");
				
				/* Emit a backtrace for the current test progress. */
				sjme_nvm_task_stackTraceThread(
					sjme_atomic_g(sjme_nvm_thread,
					&mainTask->globals.mainThread));
				
				sjme_emitB("Loop failure: %d", 
					(int)error);
				goto fail_loop;
			}
		}
		
		/* Done? */
		if (terminated)
			sjme_emitB("Terminated! (%d)",
				(int)error);
	}
	sjme_messageB("========================================================");

	/* Check test result regardless of success. */
	/* If not captured, then the test fails. */
	exitCode = -1;
	if (!result.captured)
	{
		sjme_emitB("NO TEST RESULT CAPTURED!");
		
		error = SJME_ERROR_NO_TEST_RESULT;
		goto fail_notCaptured;
	}
	
	/* Check the result annotation. */
	if (sjme_error_is(error = sjme_test_checkAnnotation(
		annotation, &result)))
	{
		if (error != SJME_ERROR_NOT_MATCHED)
			goto fail_unexpected;
			
		/* Failed because of this. */
		exitCode = SJME_TEST_RESULT_FAIL;
	}
	
	/* This is considered a pass. */
	else
		exitCode = SJME_TEST_RESULT_PASS;
	
	/* Only destroy the VM if cleaning. */
	if (!skipClean)
	{
		/* Destroy the VM before exit. */
		if (sjme_error_is(error = sjme_nvm_destroy(inState, &exitCode)))
		{
			sjme_emitB("DESTROY FAILED! (%d)",
				(int)error);
			
			/* Failed because of this. */
			exitCode = SJME_TEST_RESULT_FAIL;
		}
	}
	
	/* Skip deleting these if not cleaning. */
	if (!skipClean)
	{
		/* Free result string if it was created. */
		if (result.string != NULL)
		{
			if (sjme_error_is(error = sjme_charSeq_delete(result.string)))
				goto fail_deleteResultString;
			result.string = NULL;
		}
	
		/* Free result exception if it was created. */
		if (result.exception != NULL)
		{
			if (sjme_error_is(error = sjme_charSeq_delete(result.exception)))
				goto fail_deleteResultString;
			result.exception = NULL;
		}
	}

	/* Do we specifically care if we are checking memory? */
	if (!skipMemCheck)
	{
		/* There must be no memory blocks allocated, destruction should be */
		/* in an entirely clean slate with nothing left over. */
		allocCount = -1;
		if (sjme_error_is(error = sjme_alloc_poolSpaceTotalSize(runPool,
			NULL, NULL, NULL,
			&allocCount)) || allocCount < 0)
			goto fail_countBlocks;

		/* There must be zero blocks. */
		if (allocCount != 0)
		{
			/* Failed because of this. */
			exitCode = SJME_TEST_RESULT_FAIL;
			
#if defined(SJME_CONFIG_DEBUG)
			/* Dump memory state. */
			sjme_alloc_poolDump(runPool, SJME_JNI_TRUE);
#endif
		
#if !defined(SJME_CONFIG_DEBUG_NO_REAL_GC)
			/* Fail. */
			error = SJME_ERROR_MEMORY_EXISTS;
			goto fail_existingBlocks;
#endif
		}
	}
	
	/* Return with the exit code. */
	return exitCode;

fail_unexpected:
fail_noAnnotations:
fail_findMain:
fail_countBlocks:
fail_deleteResultString:
fail_notCaptured:
fail_loop:
fail_boot:
fail_initMainArgs:
fail_freeSplice:
fail_initClasspath:
fail_splicePath:
fail_loadBootJar:
fail_openBootJar:
fail_poolInit:
	sjme_message("Failed NanoTest (via Error): %d", error);
	return EXIT_FAILURE;
	
#if defined(SJME_CONFIG_DEBUG)
	/* Always dump memory state for any other error. */
	if (runPool != NULL)
		sjme_alloc_poolDump(runPool, SJME_JNI_TRUE);
#endif
	
fail_existingBlocks:
	sjme_message("Failed NanoTest: %d", error);
	return EXIT_FAILURE;
#undef BUF_SIZE
}
