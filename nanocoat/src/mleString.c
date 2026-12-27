/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

#include "sjme/config.h"
#include "sjme/nvm/cleanup.h"
#include "sjme/nvm/instanceInspect.h"
#include "sjme/nvm/mle.h"
#include "sjme/nvm/mleShelves.h"

#pragma region(mleInfo)
	#define SJME_NVM_MLE_SHELF StringShelf
#pragma endregion(mleInfo)

#pragma region(stringCharAt)
SJME_NVM_MLE_FUNCTION_DECL(stringCharAt)
{
	sjme_errorCode error;
	sjme_jstring string;
	sjme_jint index;
	sjme_jchar result;
	sjme_charSeq seq;
	
	string = (sjme_jstring)argV[0].v.l;
	index = argV[1].v.i;

	/* Must be an actual string. */
	if (!sjme_nvm_isAR(string, SJME_NVM_STRUCT_STRING_INSTANCE))
		return SJME_ERROR_MLE_CALL;

	/* Has the sequence ever been initialized? */
	seq = sjme_atomic_g(sjme_charSeq, &string->seq);
	if (seq == NULL)
		return SJME_ERROR_MLE_CALL;
	
	/* Read in character. */
	result = 0U;
	if (sjme_error_is(error = sjme_charSeq_charAt(seq, index, &result)))
	{
		/* Some other error? */
		if (error != SJME_ERROR_STRING_INDEX_OUT_OF_BOUNDS)
			return sjme_error_vmError(inFrame, error);
		
		return sjme_error_mleCall(inFrame, error);
	}

	/* Give the result. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = ((sjme_jint)result) & INT32_C(0xFFFF);
	return SJME_ERROR_NONE;
}
#pragma endregion(stringCharAt)

#pragma region(stringEquals)
SJME_NVM_MLE_FUNCTION_DECL(stringEquals)
{
	sjme_jstring a, b;
	sjme_charSeq seqA, seqB;

	/* Must be an actual strings. */
	a = (sjme_jstring)argV[0].v.l;
	b = (sjme_jstring)argV[1].v.l;
	if (!sjme_nvm_isAR(a, SJME_NVM_STRUCT_STRING_INSTANCE) ||
		!sjme_nvm_isAR(b, SJME_NVM_STRUCT_STRING_INSTANCE))
		return SJME_ERROR_MLE_CALL;
	
	/* Both sequences must be initialized. */
	seqA = sjme_atomic_g(sjme_charSeq, &a->seq);
	seqB = sjme_atomic_g(sjme_charSeq, &b->seq);
	if (seqA == NULL || seqB == NULL)
		return SJME_ERROR_MLE_CALL;
	
	/* Compare the two. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = (sjme_charSeq_equalsR(seqA, seqB) ? 1 : 0);
	return SJME_ERROR_NONE;
}
#pragma endregion(stringEquals)

#pragma region(stringHash)
SJME_NVM_MLE_FUNCTION_DECL(stringHash)
{
	sjme_jstring string;
	sjme_charSeq seq;

	/* Must be an actual string. */
	string = (sjme_jstring)argV[0].v.l;
	if (!sjme_nvm_isAR(string, SJME_NVM_STRUCT_STRING_INSTANCE))
		return SJME_ERROR_MLE_CALL;
	
	/* Has the sequence ever been initialized? */
	seq = sjme_atomic_g(sjme_charSeq, &string->seq);
	if (seq == NULL)
		return SJME_ERROR_MLE_CALL;

	/* This is a simple value copy operation. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = sjme_charSeq_hashR(seq);
	return SJME_ERROR_NONE;
}
#pragma endregion(stringHash)

#pragma region(stringInitchars)
SJME_NVM_MLE_FUNCTION_DECL_ALT(stringInit, chars)
{
	sjme_errorCode error;
	sjme_jstring string;
	sjme_jarray array;
	sjme_jint off, len;
	sjme_charSeq seq;

	/* Obtain all arguments. */
	string = (sjme_jstring)argV[0].v.l;
	array = (sjme_jarray)argV[1].v.l;
	off = argV[2].v.i;
	len = argV[3].v.i;

	/* Check arguments. */
	if (!sjme_nvm_isAR(string, SJME_NVM_STRUCT_STRING_INSTANCE) ||
		!sjme_nvm_isAR(array, SJME_NVM_STRUCT_ARRAY_INSTANCE) ||
		off < 0 || len < 0 || (off + len) < 0)
		return SJME_ERROR_MLE_CALL;
	
	/* The array must be valid. */
	if (sjme_error_is(error = sjme_nvm_instance_arrayCheckI(array,
		SJME_BASIC_TYPE_ID_CHARACTER, off, len)))
		goto fail_checkBound;

	/* Lock the string. */
	if (sjme_error_is(error = sjme_thread_spinLockGrab(
		&string->object.common.lock)))
		return sjme_error_vmError(inFrame, error);

	/* The sequence must not already be set. */
	seq = sjme_atomic_g(sjme_charSeq, &string->seq);
	if (seq != NULL)
		goto fail_hasSeq;

	/* Setup new sequence. */
	seq = NULL;
	if (sjme_error_is(error = sjme_charSeq_newWide(
		SJME_F_S(inFrame)->allocPool, &seq,
		&array->e.values.c[off], 0, len)) || 
		seq == NULL)
		goto fail_initSeq;

	/* Set sequence. */
	if (!sjme_atomic_cs(sjme_charSeq, &string->seq, NULL, seq))
	{
		error = SJME_ERROR_ILLEGAL_STATE;
		goto fail_collided;
	}

	/* Release the string. */
	if (sjme_error_is(error = sjme_thread_spinLockRelease(
		&string->object.common.lock, NULL)))
		return sjme_error_vmError(inFrame, error);

	/* Success! */
	return SJME_ERROR_NONE;
	
fail_hasSeq:
fail_initSeq:
fail_collided:
	sjme_thread_spinLockRelease(&string->object.common.lock, NULL);
	
fail_checkBound:
	/* Only map to MLE for these specific cases. */
	if (sjme_error_isOneOf(error,
		SJME_ERROR_ARRAY_STORE,
		SJME_ERROR_ARRAY_INDEX_OUT_OF_BOUNDS,
		SJME_ERROR_STRING_INDEX_OUT_OF_BOUNDS,
		SJME_ERROR_CLASS_CAST,
		0))
		return sjme_error_mleCall(inFrame, error);
	
	/* Some other error? */
	return sjme_error_vmError(inFrame, error);
}
#pragma endregion(stringInitchars)

#pragma region(stringInitemptyOrThis)
SJME_NVM_MLE_FUNCTION_DECL_ALT(stringInit, emptyOrThis)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(stringInitemptyOrThis)

#pragma region(stringInitstring)
SJME_NVM_MLE_FUNCTION_DECL_ALT(stringInit, string)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(stringInitstring)

#pragma region(stringIsIntern)
SJME_NVM_MLE_FUNCTION_DECL(stringIsIntern)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(stringIsIntern)

#pragma region(stringLength)
SJME_NVM_MLE_FUNCTION_DECL(stringLength)
{
	sjme_errorCode error;
	sjme_jstring string;
	sjme_charSeq seq;
	sjme_jint result;

	/* Must be an actual string. */
	string = (sjme_jstring)argV[0].v.l;
	if (!sjme_nvm_isAR(string, SJME_NVM_STRUCT_STRING_INSTANCE))
		return SJME_ERROR_MLE_CALL;

	/* Has the sequence ever been initialized? */
	seq = sjme_atomic_g(sjme_charSeq, &string->seq);
	if (seq == NULL)
		return SJME_ERROR_MLE_CALL;

	/* Obtain the string length. */
	result = -1;
	if (sjme_error_is(error = sjme_charSeq_length(seq, &result)) ||
		result < 0)
		return sjme_error_vmError(inFrame, error);
	
	/* This is a simple value copy operation. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = result;
	return SJME_ERROR_NONE;
}
#pragma endregion(stringLength)

#pragma region(stringToChar)
SJME_NVM_MLE_FUNCTION_DECL(stringToChar)
{
	sjme_errorCode error;
	sjme_jstring source;
	sjme_jint sourceOff;
	sjme_jarray dest;
	sjme_jint destOff;
	sjme_jint len, seqLen;
	sjme_jint i, s, d;
	sjme_charSeq seq;

	/* Map arguments. */
	source = (sjme_jstring)argV[0].v.l;
	sourceOff = argV[1].v.i;
	dest = (sjme_jarray)argV[2].v.l;
	destOff = argV[3].v.i;
	len = argV[4].v.i;

	/* The source must be a string. */
	if (!sjme_nvm_isAR(source, SJME_NVM_STRUCT_STRING_INSTANCE))
		return SJME_ERROR_MLE_CALL;
	
	/* Has the sequence ever been initialized? */
	seq = sjme_atomic_g(sjme_charSeq, &source->seq);
	if (seq == NULL)
		return SJME_ERROR_MLE_CALL;
	
	/* The destination array must be a char array and be in bounds. */
	/* In SpringCoat, this is: source.toString().getChars( */
	/* sourceOff, sourceOff + len, dest.array(), destOff); */
	if (sjme_error_is(error = sjme_nvm_instance_arrayCheckI(dest, 
		SJME_BASIC_TYPE_ID_CHARACTER, destOff, len)))
		goto fail_arrayCheck;
	
	/* The sequence length needs to be calculated possibly. */
	seqLen = -1;
	if (sjme_error_is(error = sjme_charSeq_length(seq, &seqLen)) ||
		seqLen < 0)
		goto fail_strLen;

	/* Check bounds. */
	if (sourceOff < 0 || destOff < 0 || len < 0 || seqLen < 0 ||
		(sourceOff + len) < 0 ||
		(destOff + len) < 0 ||
		(sourceOff + len) > seqLen ||
		(destOff + len) > dest->e.length)
		return SJME_ERROR_MLE_CALL;
	
	/* Read characters into the target. */
	for (i = 0, s = sourceOff, d = destOff; i < len; i++)
		dest->e.values.c[d++] = sjme_charSeq_charAtR(seq, s++);

	/* Void return. */
	return SJME_ERROR_NONE;
	
fail_strLen:
fail_arrayCheck:
	/* Only map to MLE for these specific cases. */
	if (sjme_error_isOneOf(error,
		SJME_ERROR_ARRAY_STORE,
		SJME_ERROR_ARRAY_INDEX_OUT_OF_BOUNDS,
		SJME_ERROR_STRING_INDEX_OUT_OF_BOUNDS,
		SJME_ERROR_CLASS_CAST,
		0))
		return sjme_error_mleCall(inFrame, error);
	
	/* Some other error? */
	return sjme_error_vmError(inFrame, error);
}
#pragma endregion(stringToChar)

#pragma region(stringValueOfchars)
SJME_NVM_MLE_FUNCTION_DECL_ALT(stringValueOf, chars)
{
	sjme_errorCode error;
	sjme_jboolean intern;
	sjme_jarray array;
	sjme_jint off, len;
	sjme_charSeqStatic seq;
	sjme_jstring result;

	/* Intern the string? */
	intern = !!argV[0].v.i;
	array = (sjme_jarray)argV[1].v.l;
	off = argV[2].v.i;
	len = argV[3].v.i;

	/* Must be an actual array. */
	if (sjme_error_is(error = sjme_nvm_instance_arrayCheckI(
		array, SJME_BASIC_TYPE_ID_CHARACTER, off, len)))
		goto fail_arrayCheck;
	
	/* Wrap a wide sequence. */
	memset(&seq, 0, sizeof(seq));
	if (sjme_error_is(error = sjme_charSeq_newWideStatic(&seq,
		&array->e.values.c[off], 0, len)))
		return sjme_error_vmError(inFrame, error);

	/* Obtain string value from the sequence. */
	result = NULL;
	if (sjme_error_is(error = sjme_nvm_task_threadStringValueOfCS(
		SJME_F_T(inFrame), &result, intern, NULL, &seq)) ||
		result == NULL)
		return sjme_error_vmError(inFrame, error);

	/* Success! */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)result;
	return SJME_ERROR_NONE;
	
fail_arrayCheck:
	/* Only map to MLE for these specific cases. */
	if (sjme_error_isOneOf(error,
		SJME_ERROR_ARRAY_INDEX_OUT_OF_BOUNDS,
		SJME_ERROR_STRING_INDEX_OUT_OF_BOUNDS,
		SJME_ERROR_NULL_STACK_POINTER,
		0))
		return sjme_error_mleCall(inFrame, error);
	
	/* Some other error? */
	return sjme_error_vmError(inFrame, error);
}
#pragma endregion(stringValueOfchars)

#pragma region(stringValueOfstring)
SJME_NVM_MLE_FUNCTION_DECL_ALT(stringValueOf, string)
{
	sjme_errorCode error;
	sjme_jboolean intern;
	sjme_jstring string;
	sjme_charSeq seq;
	sjme_jstring result;

	/* Intern the string? */
	intern = !!argV[0].v.i;
	string = (sjme_jstring)argV[1].v.l;

	/* Must be an actual string. */
	if (!sjme_nvm_isAR(string, SJME_NVM_STRUCT_STRING_INSTANCE))
		return SJME_ERROR_MLE_CALL;
	
	/* Has the sequence ever been initialized? */
	seq = sjme_atomic_g(sjme_charSeq, &string->seq);
	if (seq == NULL)
		return SJME_ERROR_MLE_CALL;

	/* Obtain string value from the sequence. */
	result = NULL;
	if (sjme_error_is(error = sjme_nvm_task_threadStringValueOfCS(
		SJME_F_T(inFrame), &result, intern, NULL, seq)) ||
		result == NULL)
		return sjme_error_default(error);

	/* Success! */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)result;
	return SJME_ERROR_NONE;
}
#pragma endregion(stringValueOfstring)

SJME_NVM_MLE_SHELF_DECLARE(StringShelf) =
{
	SJME_NVM_MLE_DEFINE(stringCharAt,
		SJME_MD(SJME_MD_C, SJME_MD_STRING SJME_MD_I),
		SJME_MP(SJME_MP_I, SJME_MP_L SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(stringEquals,
		SJME_MD(SJME_MD_Z, SJME_MD_STRING SJME_MD_STRING),
		SJME_MP(SJME_MP_I, SJME_MP_L SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(stringHash,
		SJME_MD(SJME_MD_I, SJME_MD_STRING),
		SJME_MP(SJME_MP_I, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE_ALT(stringInit, chars,
		SJME_MD(SJME_MD_V, SJME_MD_STRING SJME_MD_AC SJME_MD_I SJME_MD_I),
		SJME_MP(SJME_MP_V, SJME_MP_L SJME_MP_L SJME_MP_I SJME_MP_I)),
	SJME_NVM_MLE_DEFINE_ALT(stringInit, emptyOrThis,
		SJME_MD(SJME_MD_V, SJME_MD_STRING),
		SJME_MP(SJME_MP_V, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE_ALT(stringInit, string,
		SJME_MD(SJME_MD_V, SJME_MD_STRING SJME_MD_STRING),
		SJME_MP(SJME_MP_V, SJME_MP_L SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(stringIsIntern,
		SJME_MD(SJME_MD_Z, SJME_MD_STRING),
		SJME_MP(SJME_MP_I, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(stringLength,
		SJME_MD(SJME_MD_I, SJME_MD_STRING),
		SJME_MP(SJME_MP_I, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(stringToChar,
		SJME_MD(SJME_MD_V, SJME_MD_STRING SJME_MD_I
			SJME_MD_AC SJME_MD_I SJME_MD_I),
		SJME_MP(SJME_MP_V, SJME_MP_L SJME_MP_I SJME_MP_L SJME_MP_I SJME_MP_I)),
	SJME_NVM_MLE_DEFINE_ALT(stringValueOf, chars,
		SJME_MD(SJME_MD_STRING, SJME_MD_Z SJME_MD_AC SJME_MD_I SJME_MD_I),
		SJME_MP(SJME_MP_L, SJME_MP_I SJME_MP_L SJME_MP_I SJME_MP_I)),
	SJME_NVM_MLE_DEFINE_ALT(stringValueOf, string,
		SJME_MD(SJME_MD_STRING, SJME_MD_Z SJME_MD_STRING),
		SJME_MP(SJME_MP_L, SJME_MP_I SJME_MP_L)),
	SJME_NVM_MLE_STOP()
};
