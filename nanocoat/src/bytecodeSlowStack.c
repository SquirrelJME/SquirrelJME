/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

#include "sjme/nvm/bytecode.h"
#include "sjme/nvm/bytecodeFast.h"
#include "sjme/nvm/bytecodeSlow.h"
#include "sjme/nvm/task.h"

#pragma region(Dup)
SJME_NVM_BYTECODE_SLOW(Dup)
{
	sjme_jvalueTyped top;
	sjme_nvm_frame_gcCommit commit;
	SJME_NVM_BYTECODE_ENTRY;

	/* What is at the top of the stack? */
	memset(&top, 0, sizeof(top));
	memset(&commit, 0, sizeof(commit));
	if (sjme_error_is(error = sjme_nvm_task_frameStackTop(inFrame,
		0, SJME_JNI_FALSE, &top, NULL)))
		return sjme_error_vmError(inFrame, error);

	/* Must not be a wide type. */
	if (top.t == SJME_JAVA_TYPE_ID_LONG ||
		top.t == SJME_JAVA_TYPE_ID_DOUBLE)
		return sjme_error_vmError(inFrame, SJME_ERROR_CLASS_CHANGED);

	/* Push a copy of it. */
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &top)))
		return sjme_error_vmError(inFrame, error);
	
	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	/* Success? */
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(DupX1)
SJME_NVM_BYTECODE_SLOW(DupX1)
{
	sjme_jvalueTyped a, b;
	sjme_nvm_frame_gcCommit commit;
	SJME_NVM_BYTECODE_ENTRY;
	
	/* Pop the top two items on the stack. */
	memset(&commit, 0, sizeof(commit));
	memset(&b, 0, sizeof(b));
	memset(&a, 0, sizeof(a));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_STACK_TYPE_NARROW, &commit, &b)))
		return sjme_error_vmError(inFrame, error);
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_STACK_TYPE_NARROW, &commit, &a)))
		return sjme_error_vmError(inFrame, error);

	/* Push them back, duplicate the first popped item. */
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &b)))
		return sjme_error_vmError(inFrame, error);
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &a)))
		return sjme_error_vmError(inFrame, error);
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &b)))
		return sjme_error_vmError(inFrame, error);

	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	/* Success? */
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(DupX2)
SJME_NVM_BYTECODE_SLOW(DupX2)
{
	sjme_jvalueTyped check;
	sjme_nvm_byteCode_func fastFunc;
	SJME_NVM_BYTECODE_ENTRY;

	/* Check the item below the top, this determines the variant. */
	memset(&check, 0, sizeof(check));
	if (sjme_error_is(error = sjme_nvm_task_frameStackTop(inFrame,
		2, SJME_JNI_FALSE, &check, NULL)))
		return sjme_error_vmError(inFrame, error);

	/* If a wide type, rewrite to wide variant of dupx1. */
	if (check.t == SJME_JAVA_TYPE_ID_LONG ||
		check.t == SJME_JAVA_TYPE_ID_DOUBLE)
	{
#if defined(SJME_EXPERIMENTAL_OPTIMIZE)
		if (!SJME_F_K(inFrame)->globals.noOptimize)
			relRawCode[0] = SJME_NVM_BYTECODE_FAST_DUP_X1_WIDE;
#endif
		fastFunc = SJME_NVM_BYTECODE_FAST_NAME(DupX1Wide);
	}

	/* Otherwise, rewrite to pop narrow. */
	else
	{
#if defined(SJME_EXPERIMENTAL_OPTIMIZE)
		if (!SJME_F_K(inFrame)->globals.noOptimize)
			relRawCode[0] = SJME_NVM_BYTECODE_FAST_DUP_X2_NARROW;
#endif
		fastFunc = SJME_NVM_BYTECODE_FAST_NAME(DupX2Narrow);
	}

	/* Forward to the new fast function. */
	return fastFunc(inFrame, id, relRawCode, pcNew);
}
#pragma endregion()

#pragma region(DupTwo)
SJME_NVM_BYTECODE_SLOW(DupTwo)
{
	sjme_jvalueTyped check;
	sjme_nvm_byteCode_func fastFunc;
	SJME_NVM_BYTECODE_ENTRY;

	/* Check the item below the top, this determines the variant. */
	memset(&check, 0, sizeof(check));
	if (sjme_error_is(error = sjme_nvm_task_frameStackTop(inFrame,
		1, SJME_JNI_FALSE, &check, NULL)))
		return sjme_error_vmError(inFrame, error);

	/* If a wide type, rewrite to wide variant of dup. */
	if (check.t == SJME_JAVA_TYPE_ID_LONG ||
		check.t == SJME_JAVA_TYPE_ID_DOUBLE)
	{
#if defined(SJME_EXPERIMENTAL_OPTIMIZE)
		if (!SJME_F_K(inFrame)->globals.noOptimize)
			relRawCode[0] = SJME_NVM_BYTECODE_FAST_DUP_WIDE;
#endif
		fastFunc = SJME_NVM_BYTECODE_FAST_NAME(DupWide);
	}

	/* Otherwise, rewrite to pop narrow. */
	else
	{
#if defined(SJME_EXPERIMENTAL_OPTIMIZE)
		if (!SJME_F_K(inFrame)->globals.noOptimize)
			relRawCode[0] = SJME_NVM_BYTECODE_FAST_DUP_TWO_NARROW;
#endif
		fastFunc = SJME_NVM_BYTECODE_FAST_NAME(DupTwoNarrow);
	}

	/* Forward to the new fast function. */
	return fastFunc(inFrame, id, relRawCode, pcNew);
}
#pragma endregion()

#pragma region(DupTwoX1)
SJME_NVM_BYTECODE_SLOW(DupTwoX1)
{
	sjme_jvalueTyped check;
	sjme_nvm_byteCode_func fastFunc;
	SJME_NVM_BYTECODE_ENTRY;

	/* Check the item below the top, this determines the variant. */
	memset(&check, 0, sizeof(check));
	if (sjme_error_is(error = sjme_nvm_task_frameStackTop(inFrame,
		1, SJME_JNI_FALSE, &check, NULL)))
		return sjme_error_vmError(inFrame, error);

	/* If a wide type, rewrite to wide variant of dup. */
	if (check.t == SJME_JAVA_TYPE_ID_LONG ||
		check.t == SJME_JAVA_TYPE_ID_DOUBLE)
	{
#if defined(SJME_EXPERIMENTAL_OPTIMIZE)
		if (!SJME_F_K(inFrame)->globals.noOptimize)
			relRawCode[0] = SJME_NVM_BYTECODE_FAST_DUP_TWO_X1_WIDE;
#endif
		fastFunc = SJME_NVM_BYTECODE_FAST_NAME(DupTwoX1Wide);
	}

	/* Otherwise, rewrite to pop narrow. */
	else
	{
#if defined(SJME_EXPERIMENTAL_OPTIMIZE)
		if (!SJME_F_K(inFrame)->globals.noOptimize)
			relRawCode[0] = SJME_NVM_BYTECODE_FAST_DUP_TWO_X1_NARROW;
#endif
		fastFunc = SJME_NVM_BYTECODE_FAST_NAME(DupTwoX1Narrow);
	}

	/* Forward to the new fast function. */
	return fastFunc(inFrame, id, relRawCode, pcNew);
}
#pragma endregion()

#pragma region(DupTwoX2)
SJME_NVM_BYTECODE_SLOW(DupTwoX2)
{
	SJME_NVM_BYTECODE_ENTRY;

	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
	
	/* Success? */
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(Pop)
SJME_NVM_BYTECODE_SLOW(Pop)
{
	sjme_jvalueTyped top;
	sjme_nvm_frame_gcCommit commit;
	SJME_NVM_BYTECODE_ENTRY;
	
	/* Pop value and discard. */
	memset(&commit, 0, sizeof(commit));
	memset(&top, 0, sizeof(top));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_STACK_TYPE_NARROW, &commit, &top)))
		return sjme_error_vmError(inFrame, error);

	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	/* Success? */
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()

#pragma region(PopTwo)
SJME_NVM_BYTECODE_SLOW(PopTwo)
{
	sjme_jvalueTyped top;
	sjme_nvm_byteCode_func fastFunc;
	SJME_NVM_BYTECODE_ENTRY;

	/* What is the topmost item on the stack? */
	memset(&top, 0, sizeof(top));
	if (sjme_error_is(error = sjme_nvm_task_frameStackTop(inFrame,
		1, SJME_JNI_FALSE, &top, NULL)))
		return sjme_error_vmError(inFrame, error);

	/* If a wide type, rewrite to pop wide. */
	if (top.t == SJME_JAVA_TYPE_ID_LONG || top.t == SJME_JAVA_TYPE_ID_DOUBLE)
	{
#if defined(SJME_EXPERIMENTAL_OPTIMIZE)
		if (!SJME_F_K(inFrame)->globals.noOptimize)
			relRawCode[0] = SJME_NVM_BYTECODE_FAST_POP_WIDE;
#endif
		fastFunc = SJME_NVM_BYTECODE_FAST_NAME(PopWide);
	}

	/* Otherwise, rewrite to pop narrow. */
	else
	{
#if defined(SJME_EXPERIMENTAL_OPTIMIZE)
		if (!SJME_F_K(inFrame)->globals.noOptimize)
			relRawCode[0] = SJME_NVM_BYTECODE_FAST_POP_TWO_NARROW;
#endif
		fastFunc = SJME_NVM_BYTECODE_FAST_NAME(PopTwoNarrow);
	}

	/* Forward to the new fast function. */
	return fastFunc(inFrame, id, relRawCode, pcNew);
}
#pragma endregion()

#pragma region(Swap)
SJME_NVM_BYTECODE_SLOW(Swap)
{
	sjme_jvalueTyped a, b;
	sjme_nvm_frame_gcCommit commit;
	SJME_NVM_BYTECODE_ENTRY;
	
	/* Pop the top two items on the stack. */
	memset(&commit, 0, sizeof(commit));
	memset(&b, 0, sizeof(b));
	memset(&a, 0, sizeof(a));
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_STACK_TYPE_NARROW, &commit, &b)))
		return sjme_error_vmError(inFrame, error);
	if (sjme_error_is(error = sjme_nvm_task_frameStackPop(inFrame,
		SJME_STACK_TYPE_NARROW, &commit, &a)))
		return sjme_error_vmError(inFrame, error);

	/* Push them back, but in swapped order. */
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &b)))
		return sjme_error_vmError(inFrame, error);
	if (sjme_error_is(error = sjme_nvm_task_frameStackPush(inFrame,
		&commit, &a)))
		return sjme_error_vmError(inFrame, error);

	/* Commit GC. */
	if (sjme_error_is(error = sjme_nvm_task_frameCommit(inFrame, &commit)))
		return sjme_error_vmError(inFrame, error);
	
	/* Success? */
	SJME_NVM_BYTECODE_EXIT;
}
#pragma endregion()
