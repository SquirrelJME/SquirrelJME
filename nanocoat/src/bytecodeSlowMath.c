/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

#include "sjme/config.h"
#include "sjme/softLong.h"
#include "sjme/softInteger.h"
#include "sjme/nvm/task.h"
#include "sjme/nvm/bytecode.h"
#include "sjme/nvm/bytecodeSlow.h"

/** Determines the binary function to use based on the opcode. */
#define SJME_NVM_BYTECODE_BINARY_MATH_TO_FUNC(x) \
	((sjme_nvm_byteCode_mathBinaryFunc)(((x) - 120) >> 1))

/** Determines the function to use based on the opcode. */
#define SJME_NVM_BYTECODE_MATH_TO_FUNC(x) \
	((sjme_nvm_byteCode_mathFunc)((((x) & 0xFF) - 96) >> 2))

/** Double NaN mask. */
#define SJME_NVM_NAN_DOUBLE INT64_C(0x7FF8000000000000)

/** Float NaN mask. */
#define SJME_NVM_NAN_FLOAT INT32_C(0x7F800000)

#pragma region(CastDoubleToX)
SJME_NVM_BYTECODE_SLOW(CastDoubleToX)
{
	sjme_jvalueTyped in, out;
	sjme_nvm_frame_gcCommit commit;
	SJME_NVM_BYTECODE_ENTRY;

	/* Read input value. */
	memset(&commit, 0, sizeof(commit));
	memset(&in, 0, sizeof(in));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_DOUBLE, &commit, &in)))
		return sjme_error_vmError(inFrame, error);

#if defined(SJME_CONFIG_HAS_DOUBLE_HARD)
	/* Determine output value. */
	memset(&out, 0, sizeof(out));
	switch (id)
	{
		case SJME_NVM_BYTECODE_JAVA_D2F:
#if defined(SJME_CONFIG_HAS_FLOAT_HARD)
			out.t = SJME_JAVA_TYPE_ID_FLOAT;
			out.v.f.native = (float)in.v.d.native;
#else
			sjme_todo("Impl?");
			return sjme_error_notImplemented(0);
#endif
			break;
		
		case SJME_NVM_BYTECODE_JAVA_D2I:
			out.t = SJME_JAVA_TYPE_ID_INTEGER;
			out.v.i = (sjme_jint)in.v.d.native;
			break;
		
		case SJME_NVM_BYTECODE_JAVA_D2L:
			out.t = SJME_JAVA_TYPE_ID_LONG;
			out.v.j.full = (int64_t)in.v.d.native;
			break;
		
		default:
			return sjme_error_vmError(inFrame,
				SJME_ERROR_INVALID_INSTRUCTION);
	}
#else
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
#endif

	/* Push to the stack. */
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &out)))
		return sjme_error_vmError(inFrame, error);

	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(CastFloatToX)
SJME_NVM_BYTECODE_SLOW(CastFloatToX)
{
	sjme_jvalueTyped in, out;
	sjme_nvm_frame_gcCommit commit;
	SJME_NVM_BYTECODE_ENTRY;

	/* Read input value. */
	memset(&in, 0, sizeof(in));
	memset(&commit, 0, sizeof(commit));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_FLOAT, &commit, &in)))
		return sjme_error_vmError(inFrame, error);

#if defined(SJME_CONFIG_HAS_FLOAT_HARD)
	/* Determine output value. */
	memset(&out, 0, sizeof(out));
	switch (id)
	{
		case SJME_NVM_BYTECODE_JAVA_F2D:
#if defined(SJME_CONFIG_HAS_DOUBLE_HARD)
			out.t = SJME_JAVA_TYPE_ID_DOUBLE;
			out.v.d.native = (double)in.v.f.native;
#else
			sjme_todo("Impl?");
			return sjme_error_notImplemented(0);
#endif
			break;
		
		case SJME_NVM_BYTECODE_JAVA_F2I:
			out.t = SJME_JAVA_TYPE_ID_INTEGER;
			out.v.i = (sjme_jint)in.v.f.native;
			break;
		
		case SJME_NVM_BYTECODE_JAVA_F2L:
			out.t = SJME_JAVA_TYPE_ID_LONG;
			out.v.j.full = (int64_t)in.v.f.native;
			break;
		
		default:
			return sjme_error_vmError(inFrame,
				SJME_ERROR_INVALID_INSTRUCTION);
	}
#else
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
#endif

	/* Push to the stack. */
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &out)))
		return sjme_error_vmError(inFrame, error);

	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(CastIntToX)
SJME_NVM_BYTECODE_SLOW(CastIntToX)
{
	sjme_jvalueTyped in, out;
	sjme_nvm_frame_gcCommit commit;
	SJME_NVM_BYTECODE_ENTRY;

	/* Read input value. */
	memset(&in, 0, sizeof(in));
	memset(&commit, 0, sizeof(commit));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_INTEGER, &commit, &in)))
		return sjme_error_vmError(inFrame, error);

	/* Determine output value. */
	memset(&out, 0, sizeof(out));
	switch (id)
	{
		case SJME_NVM_BYTECODE_JAVA_I2L:
			out.t = SJME_JAVA_TYPE_ID_LONG;
			out.v.j.part.lo = in.v.i;
			if ((in.v.i & INT32_C(0x80000000)) != 0)
				out.v.j.part.hi = INT32_C(-1);
			break;

		case SJME_NVM_BYTECODE_JAVA_I2F:
			out.t = SJME_JAVA_TYPE_ID_FLOAT;
#if defined(SJME_CONFIG_HAS_FLOAT_HARD)
			out.v.f.native = (float)in.v.i;
#else
			sjme_todo("Impl?");
			return sjme_error_notImplemented(0);
#endif
		break;

		case SJME_NVM_BYTECODE_JAVA_I2D:
			out.t = SJME_JAVA_TYPE_ID_DOUBLE;
#if defined(SJME_CONFIG_HAS_DOUBLE_HARD)
			out.v.d.native = (double)in.v.i;
#else
			sjme_todo("Impl?");
			return sjme_error_notImplemented(0);
#endif
			break;

		case SJME_NVM_BYTECODE_JAVA_I2B:
			out.t = SJME_JAVA_TYPE_ID_INTEGER;
			out.v.i = sjme_util_byteToInt(in.v.i);
			break;

		case SJME_NVM_BYTECODE_JAVA_I2C:
			out.t = SJME_JAVA_TYPE_ID_INTEGER;
			out.v.i = in.v.i & INT32_C(0xFFFF);
			break;

		case SJME_NVM_BYTECODE_JAVA_I2S:
			out.t = SJME_JAVA_TYPE_ID_INTEGER;
			out.v.i = sjme_util_shortToInt(in.v.i);
			break;
		
		default:
			return sjme_error_vmError(inFrame,
				SJME_ERROR_INVALID_INSTRUCTION);
	}

	/* Push to the stack. */
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &out)))
		return sjme_error_vmError(inFrame, error);

	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(CastLongToX)
SJME_NVM_BYTECODE_SLOW(CastLongToX)
{
	sjme_jvalueTyped in, out;
	sjme_nvm_frame_gcCommit commit;
	SJME_NVM_BYTECODE_ENTRY;

	/* Read input value. */
	memset(&in, 0, sizeof(in));
	memset(&commit, 0, sizeof(commit));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_LONG, &commit, &in)))
		return sjme_error_vmError(inFrame, error);

	/* Determine output value. */
	memset(&out, 0, sizeof(out));
	switch (id)
	{
		case SJME_NVM_BYTECODE_JAVA_L2I:
			out.t = SJME_JAVA_TYPE_ID_INTEGER;
			out.v.i = in.v.j.part.lo;
			break;

		case SJME_NVM_BYTECODE_JAVA_L2F:
			out.t = SJME_JAVA_TYPE_ID_FLOAT;
#if defined(SJME_CONFIG_HAS_FLOAT_HARD)
			out.v.f.native = (float)in.v.j.full;
#else
			sjme_todo("Impl?");
			return sjme_error_notImplemented(0);
#endif
		break;

		case SJME_NVM_BYTECODE_JAVA_L2D:
			out.t = SJME_JAVA_TYPE_ID_DOUBLE;
#if defined(SJME_CONFIG_HAS_DOUBLE_HARD)
			out.v.d.native = (double)in.v.j.full;
#else
			sjme_todo("Impl?");
			return sjme_error_notImplemented(0);
#endif
			break;
		
		default:
			return sjme_error_vmError(inFrame,
				SJME_ERROR_INVALID_INSTRUCTION);
	}

	/* Push to the stack. */
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &out)))
		return sjme_error_vmError(inFrame, error);

	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(CompareDouble)
SJME_NVM_BYTECODE_SLOW(CompareDouble)
{
	sjme_jvalueTyped a, b, result;
	sjme_nvm_frame_gcCommit commit;
	SJME_NVM_BYTECODE_ENTRY;
	
	/* Read in both values. */
	memset(&commit, 0, sizeof(commit));
	memset(&b, 0, sizeof(b));
	memset(&a, 0, sizeof(a));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_DOUBLE, &commit, &b)))
		return sjme_error_vmError(inFrame, error);
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_DOUBLE, &commit, &a)))
		return sjme_error_vmError(inFrame, error);

	/* Is NaN? */
	if (((a.v.d.longBits & SJME_NVM_NAN_DOUBLE) == SJME_NVM_NAN_DOUBLE) ||
		((b.v.d.longBits & SJME_NVM_NAN_DOUBLE) == SJME_NVM_NAN_DOUBLE))
		result.v.i = (id == SJME_NVM_BYTECODE_JAVA_DCMPL ? -1 : 1);
	
#if defined(SJME_CONFIG_HAS_DOUBLE_HARD)
	/* Compare the values. */
	else if (a.v.d.native > b.v.d.native)
		result.v.i = 1;
	else if (a.v.d.native < b.v.d.native)
		result.v.i = -1;
	else
		result.v.i = 0;
#else
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
#endif

	/* Push the result. */
	result.t = SJME_JAVA_TYPE_ID_INTEGER;
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &result)))
		return sjme_error_vmError(inFrame, error);

	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(CompareFloat)
SJME_NVM_BYTECODE_SLOW(CompareFloat)
{
	sjme_jvalueTyped a, b, result;
	sjme_nvm_frame_gcCommit commit;
	SJME_NVM_BYTECODE_ENTRY;
	
	/* Read in both values. */
	memset(&commit, 0, sizeof(commit));
	memset(&b, 0, sizeof(b));
	memset(&a, 0, sizeof(a));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_FLOAT, &commit, &b)))
		return sjme_error_vmError(inFrame, error);
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_FLOAT, &commit, &a)))
		return sjme_error_vmError(inFrame, error);

	/* Is NaN? */
	if (((a.v.f.bits & SJME_NVM_NAN_FLOAT) == SJME_NVM_NAN_FLOAT) ||
		((b.v.f.bits & SJME_NVM_NAN_FLOAT) == SJME_NVM_NAN_FLOAT))
		result.v.i = (id == SJME_NVM_BYTECODE_JAVA_FCMPL ? -1 : 1);
	
#if defined(SJME_CONFIG_HAS_FLOAT_HARD)
	/* Compare the values. */
	else if (a.v.f.native > b.v.f.native)
		result.v.i = 1;
	else if (a.v.f.native < b.v.f.native)
		result.v.i = -1;
	else
		result.v.i = 0;
#else
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
#endif

	/* Push the result. */
	result.t = SJME_JAVA_TYPE_ID_INTEGER;
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &result)))
		return sjme_error_vmError(inFrame, error);

	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(CompareLong)
SJME_NVM_BYTECODE_SLOW(CompareLong)
{
	sjme_jvalueTyped a, b, result;
	sjme_nvm_frame_gcCommit commit;
	SJME_NVM_BYTECODE_ENTRY;
	
	/* Read in both values. */
	memset(&commit, 0, sizeof(commit));
	memset(&b, 0, sizeof(b));
	memset(&a, 0, sizeof(a));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_LONG, &commit, &b)))
		return sjme_error_vmError(inFrame, error);
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_LONG, &commit, &a)))
		return sjme_error_vmError(inFrame, error);

	/* Compare the values. */
	if (a.v.j.full > b.v.j.full)
		result.v.i = 1;
	else if (a.v.j.full < b.v.j.full)
		result.v.i = -1;
	else
		result.v.i = 0;

	/* Push the result. */
	result.t = SJME_JAVA_TYPE_ID_INTEGER;
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &result)))
		return sjme_error_vmError(inFrame, error);

	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(MathBinaryInt)
SJME_NVM_BYTECODE_SLOW(MathBinaryInt)
{
	sjme_jvalueTyped a, b, result;
	sjme_nvm_frame_gcCommit commit;
	SJME_NVM_BYTECODE_ENTRY;
	
	/* Clear the commit. */
	memset(&commit, 0, sizeof(commit));

	/* Read in both values. */
	memset(&b, 0, sizeof(b));
	memset(&a, 0, sizeof(a));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_INTEGER, &commit, &b)))
		return sjme_error_vmError(inFrame, error);
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_INTEGER, &commit, &a)))
		return sjme_error_vmError(inFrame, error);

	/* Perform the math. */
	memset(&result, 0, sizeof(result));
	switch (SJME_NVM_BYTECODE_BINARY_MATH_TO_FUNC(id))
	{
		case SJME_NVM_BYTECODE_MATH_SHL:
			result.v.i = sjme_shl(a.v.i, b.v.i & 0x1F);
			break;

		case SJME_NVM_BYTECODE_MATH_SHR:
			result.v.i = sjme_shr(a.v.i, (b.v.i & 0x1F));
			break;

		case SJME_NVM_BYTECODE_MATH_USHR:
			/* Reverse masking so that the entire operation happens */
			/* purely with signed values. */
			result.v.i = sjme_ushr(a.v.i, b.v.i & 0x1F);
			break;

		case SJME_NVM_BYTECODE_MATH_AND:
			result.v.i = a.v.i & b.v.i;
			break;

		case SJME_NVM_BYTECODE_MATH_OR:
			result.v.i = a.v.i | b.v.i;
			break;

		case SJME_NVM_BYTECODE_MATH_XOR:
			result.v.i = a.v.i ^ b.v.i;
			break;
		
		default:
			return sjme_error_vmError(inFrame,
				SJME_ERROR_INVALID_INSTRUCTION);
	}

	/* Push the result. */
	result.t = SJME_JAVA_TYPE_ID_INTEGER;
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &result)))
		return sjme_error_vmError(inFrame, error);

	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(MathBinaryLong)
SJME_NVM_BYTECODE_SLOW(MathBinaryLong)
{
	sjme_jvalueTyped a, b, result;
	sjme_nvm_frame_gcCommit commit;
	sjme_nvm_byteCode_mathBinaryFunc opId;
	sjme_jboolean isShift;
	SJME_NVM_BYTECODE_ENTRY;
	
	/* Clear the commit. */
	memset(&commit, 0, sizeof(commit));
	
	/* Which operand is this? */
	opId = SJME_NVM_BYTECODE_BINARY_MATH_TO_FUNC(id);
	isShift = (opId == SJME_NVM_BYTECODE_MATH_SHL ||
		opId == SJME_NVM_BYTECODE_MATH_SHR ||
		opId == SJME_NVM_BYTECODE_MATH_USHR);

	/* Read in both values. */
	/* B may be an integer, if it is a shift. */
	memset(&b, 0, sizeof(b));
	memset(&a, 0, sizeof(a));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		(isShift ? SJME_JAVA_TYPE_ID_INTEGER :
			SJME_JAVA_TYPE_ID_LONG), &commit, &b)))
		return sjme_error_vmError(inFrame, error);
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_LONG, &commit, &a)))
		return sjme_error_vmError(inFrame, error);

	/* Perform the math. */
	memset(&result, 0, sizeof(result));
	switch (SJME_NVM_BYTECODE_BINARY_MATH_TO_FUNC(id))
	{
		case SJME_NVM_BYTECODE_MATH_SHL:
#if defined(SJME_CONFIG_HAS_NO_JLONG_MATH)
			sjme_softLong_shl(&result.v.j,
				&a.v.j, (sjme_jint)(b.v.i & INT32_C(0x3FL)));
#else
			result.v.j.full = a.v.j.full << (b.v.i & 0x3FL);
#endif
			break;

		case SJME_NVM_BYTECODE_MATH_SHR:
#if defined(SJME_CONFIG_HAS_NO_JLONG_MATH)
			sjme_softLong_shr(&result.v.j,
				&a.v.j, (sjme_jint)(b.v.i & INT32_C(0x3FL)));
#else
			result.v.j.full = a.v.j.full >> ((sjme_jlongNative)b.v.i & 0x3FL);
#endif
			break;

		case SJME_NVM_BYTECODE_MATH_USHR:
#if defined(SJME_CONFIG_HAS_NO_JLONG_MATH)
			sjme_softLong_ushr(&result.v.j,
				&a.v.j, (sjme_jint)(b.v.i & INT32_C(0x3FL)));
#else
			/* Reverse masking so that the entire operation happens */
			/* purely with signed values. */
			result.v.j.full = INT64_C(0x7FFFFFFF) >> 
				((sjme_jlongNative)b.v.i & 0x3FL);
			result.v.j.full = INT64_C(1) << 
				(63L - ((sjme_jlongNative)b.v.i & 0x3FL));
			result.v.j.full &= a.v.j.full >> 
				((sjme_jlongNative)b.v.i & 0x3FL);
#endif
			break;

		case SJME_NVM_BYTECODE_MATH_AND:
#if defined(SJME_CONFIG_HAS_NO_JLONG_MATH)
			sjme_softLong_and(&result.v.j,
				&a.v.j, &b.v.j);
#else
			result.v.j.full = a.v.j.full & b.v.j.full;
#endif
			break;

		case SJME_NVM_BYTECODE_MATH_OR:
#if defined(SJME_CONFIG_HAS_NO_JLONG_MATH)
			sjme_softLong_or(&result.v.j,
				&a.v.j, &b.v.j);
#else
			result.v.j.full = a.v.j.full | b.v.j.full;
#endif
			break;

		case SJME_NVM_BYTECODE_MATH_XOR:
#if defined(SJME_CONFIG_HAS_NO_JLONG_MATH)
			sjme_softLong_xor(&result.v.j,
				&a.v.j, &b.v.j);
#else
			result.v.j.full = a.v.j.full ^ b.v.j.full;
#endif
			break;
		
		default:
			return sjme_error_vmError(inFrame,
				SJME_ERROR_INVALID_INSTRUCTION);
	}

	/* Push the result. */
	result.t = SJME_JAVA_TYPE_ID_LONG;
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &result)))
		return sjme_error_vmError(inFrame, error);

	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(MathDouble)
SJME_NVM_BYTECODE_SLOW(MathDouble)
{
	sjme_jvalueTyped a, b, result;
	sjme_nvm_frame_gcCommit commit;
	SJME_NVM_BYTECODE_ENTRY;
	
	/* Clear the commit. */
	memset(&commit, 0, sizeof(commit));

	/* Read in both values. */
	memset(&b, 0, sizeof(b));
	memset(&a, 0, sizeof(a));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_DOUBLE, &commit, &b)))
		return sjme_error_vmError(inFrame, error);
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_DOUBLE, &commit, &a)))
		return sjme_error_vmError(inFrame, error);

#if defined(SJME_CONFIG_HAS_DOUBLE_HARD)
	memset(&result, 0, sizeof(result));
	switch (SJME_NVM_BYTECODE_MATH_TO_FUNC(id))
	{
		case SJME_NVM_BYTECODE_MATH_ADD:
			result.v.d.native = a.v.d.native + b.v.d.native;
			break;
			
		case SJME_NVM_BYTECODE_MATH_SUB:
			result.v.d.native = a.v.d.native - b.v.d.native;
			break;
		
		case SJME_NVM_BYTECODE_MATH_MUL:
			result.v.d.native = a.v.d.native * b.v.d.native;
			break;
		
		case SJME_NVM_BYTECODE_MATH_DIV:
			result.v.d.native = a.v.d.native / b.v.d.native;
			break;
		
		case SJME_NVM_BYTECODE_MATH_REM:
			result.v.d.native = fmod(a.v.d.native, b.v.d.native);
			break;

		default:
			return sjme_error_vmError(inFrame,
				SJME_ERROR_INVALID_INSTRUCTION);
	}
#else
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
#endif

	/* Push the result. */
	result.t = SJME_JAVA_TYPE_ID_DOUBLE;
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &result)))
		return sjme_error_vmError(inFrame, error);

	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(MathFloat)
SJME_NVM_BYTECODE_SLOW(MathFloat)
{
	sjme_jvalueTyped a, b, result;
	sjme_nvm_frame_gcCommit commit;
	SJME_NVM_BYTECODE_ENTRY;
	
	/* Clear the commit. */
	memset(&commit, 0, sizeof(commit));

	/* Read in both values. */
	memset(&b, 0, sizeof(b));
	memset(&a, 0, sizeof(a));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_FLOAT, &commit, &b)))
		return sjme_error_vmError(inFrame, error);
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_FLOAT, &commit, &a)))
		return sjme_error_vmError(inFrame, error);

#if defined(SJME_CONFIG_HAS_FLOAT_HARD)
	memset(&result, 0, sizeof(result));
	switch (SJME_NVM_BYTECODE_MATH_TO_FUNC(id))
	{
		case SJME_NVM_BYTECODE_MATH_ADD:
			result.v.f.native = a.v.f.native + b.v.f.native;
			break;
			
		case SJME_NVM_BYTECODE_MATH_SUB:
			result.v.f.native = a.v.f.native - b.v.f.native;
			break;
		
		case SJME_NVM_BYTECODE_MATH_MUL:
			result.v.f.native = a.v.f.native * b.v.f.native;
			break;
		
		case SJME_NVM_BYTECODE_MATH_DIV:
			result.v.f.native = a.v.f.native / b.v.f.native;
			break;
		
		case SJME_NVM_BYTECODE_MATH_REM:
			result.v.f.native = fmodf(a.v.f.native, b.v.f.native);
			break;

		default:
			return sjme_error_vmError(inFrame,
				SJME_ERROR_INVALID_INSTRUCTION);
	}
#else
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
#endif

	/* Push the result. */
	result.t = SJME_JAVA_TYPE_ID_FLOAT;
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &result)))
		return sjme_error_vmError(inFrame, error);

	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(MathInt)
SJME_NVM_BYTECODE_SLOW(MathInt)
{
	sjme_jvalueTyped a, b, result;
	sjme_nvm_frame_gcCommit commit;
	sjme_nvm_byteCode_mathFunc func;
	SJME_NVM_BYTECODE_ENTRY;
	
	/* Clear the commit. */
	memset(&commit, 0, sizeof(commit));

	/* Read in both values. */
	memset(&b, 0, sizeof(b));
	memset(&a, 0, sizeof(a));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_INTEGER, &commit, &b)))
		return sjme_error_vmError(inFrame, error);
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_INTEGER, &commit, &a)))
		return sjme_error_vmError(inFrame, error);
	
	/* Divide by zero? */
	func = SJME_NVM_BYTECODE_MATH_TO_FUNC(id);
	if ((func == SJME_NVM_BYTECODE_MATH_DIV ||
		func == SJME_NVM_BYTECODE_MATH_REM) &&
		b.v.i == 0)
	{
		/* Except exception. */
		if (sjme_error_is(error = sjme_nvm_task_frameEmitE(inFrame,
			SJME_ERROR_ARITHMETIC, NULL, NULL)))
			return sjme_error_vmError(inFrame, error);
		
		goto skip_except;
	}

	/* Perform the math. */
	memset(&result, 0, sizeof(result));
	switch (func)
	{
		case SJME_NVM_BYTECODE_MATH_ADD:
			result.v.i = a.v.i + b.v.i;
			break;
			
		case SJME_NVM_BYTECODE_MATH_SUB:
			result.v.i = a.v.i - b.v.i;
			break;
		
		case SJME_NVM_BYTECODE_MATH_MUL:
			result.v.i = a.v.i * b.v.i;
			break;
		
		case SJME_NVM_BYTECODE_MATH_DIV:
			result.v.i = a.v.i / b.v.i;
			break;
		
		case SJME_NVM_BYTECODE_MATH_REM:
			result.v.i = a.v.i % b.v.i;
			break;

		default:
			return sjme_error_vmError(inFrame,
				SJME_ERROR_INVALID_INSTRUCTION);
	}

	/* Push the result. */
	result.t = SJME_JAVA_TYPE_ID_INTEGER;
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &result)))
		return sjme_error_vmError(inFrame, error);

skip_except:
	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(MathLong)
SJME_NVM_BYTECODE_SLOW(MathLong)
{
	sjme_jvalueTyped a, b, result;
	sjme_nvm_frame_gcCommit commit;
	sjme_nvm_byteCode_mathFunc func;
	SJME_NVM_BYTECODE_ENTRY;
	
	/* Clear the commit. */
	memset(&commit, 0, sizeof(commit));

	/* Read in both values. */
	memset(&b, 0, sizeof(b));
	memset(&a, 0, sizeof(a));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_LONG, &commit, &b)))
		return sjme_error_vmError(inFrame, error);
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_LONG, &commit, &a)))
		return sjme_error_vmError(inFrame, error);
	
	/* Divide by zero? */
	func = SJME_NVM_BYTECODE_MATH_TO_FUNC(id);
	if ((func == SJME_NVM_BYTECODE_MATH_DIV ||
		func == SJME_NVM_BYTECODE_MATH_REM) &&
		(b.v.j.part.lo == 0U && b.v.j.part.hi == 0))
	{
		/* Except exception. */
		if (sjme_error_is(error = sjme_nvm_task_frameEmitE(inFrame,
			SJME_ERROR_ARITHMETIC, NULL, NULL)))
			return sjme_error_vmError(inFrame, error);
		
		goto skip_except;
	}

	/* Perform the math. */
	memset(&result, 0, sizeof(result));
	switch (func)
	{
		case SJME_NVM_BYTECODE_MATH_ADD:
#if defined(SJME_CONFIG_HAS_NO_JLONG_MATH)
			sjme_softLong_add(&result.v.j,
				&a.v.j, &b.v.j);
#else
			result.v.j.full = a.v.j.full + b.v.j.full;
#endif
			break;
			
		case SJME_NVM_BYTECODE_MATH_SUB:
#if defined(SJME_CONFIG_HAS_NO_JLONG_MATH)
			sjme_softLong_sub(&result.v.j,
				&a.v.j, &b.v.j);
#else
			result.v.j.full = a.v.j.full - b.v.j.full;
#endif
			break;
		
		case SJME_NVM_BYTECODE_MATH_MUL:
#if defined(SJME_CONFIG_HAS_NO_JLONG_MATH)
			sjme_softLong_mul(&result.v.j,
				&a.v.j, &b.v.j);
#else
			result.v.j.full = a.v.j.full * b.v.j.full;
#endif
			break;
		
		case SJME_NVM_BYTECODE_MATH_DIV:
#if defined(SJME_CONFIG_HAS_NO_JLONG_MATH)
			sjme_softLong_div(&result.v.j,
				&a.v.j, &b.v.j);
#else
			result.v.j.full = a.v.j.full / b.v.j.full;
#endif
			break;
		
		case SJME_NVM_BYTECODE_MATH_REM:
#if defined(SJME_CONFIG_HAS_NO_JLONG_MATH)
			sjme_softLong_rem(&result.v.j,
				&a.v.j, &b.v.j);
#else
			result.v.j.full = a.v.j.full % b.v.j.full;
#endif
			break;

		default:
			return sjme_error_vmError(inFrame,
				SJME_ERROR_INVALID_INSTRUCTION);
	}

	/* Push the result. */
	result.t = SJME_JAVA_TYPE_ID_LONG;
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &result)))
		return sjme_error_vmError(inFrame, error);

skip_except:
	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(MathNegateDouble)
SJME_NVM_BYTECODE_SLOW(MathNegateDouble)
{
	SJME_NVM_BYTECODE_ENTRY;

	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(MathNegateFloat)
SJME_NVM_BYTECODE_SLOW(MathNegateFloat)
{
	SJME_NVM_BYTECODE_ENTRY;

	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(MathNegateInt)
SJME_NVM_BYTECODE_SLOW(MathNegateInt)
{
	sjme_jvalueTyped value;
	sjme_nvm_frame_gcCommit commit;
	SJME_NVM_BYTECODE_ENTRY;

	/* Read in value to negate. */
	memset(&value, 0, sizeof(value));
	memset(&commit, 0, sizeof(commit));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_INTEGER, &commit, &value)))
		return sjme_error_vmError(inFrame, error);

	/* Negate it. */
	value.v.i = -value.v.i;

	/* Push it back to the stack. */
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &value)))
		return sjme_error_vmError(inFrame, error);

	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(MathNegateLong)
SJME_NVM_BYTECODE_SLOW(MathNegateLong)
{
	sjme_jvalueTyped value;
	sjme_nvm_frame_gcCommit commit;
	SJME_NVM_BYTECODE_ENTRY;

	/* Read in value to negate. */
	memset(&value, 0, sizeof(value));
	memset(&commit, 0, sizeof(commit));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_JAVA_TYPE_ID_LONG, &commit, &value)))
		return sjme_error_vmError(inFrame, error);

	/* Negate it. */
	value.v.j.full = -value.v.j.full;

	/* Push it back to the stack. */
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &value)))
		return sjme_error_vmError(inFrame, error);

	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()
