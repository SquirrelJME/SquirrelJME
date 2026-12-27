/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

#include "sjme/config.h"
#include "sjme/nvm/loop.h"
#include "sjme/nvm/mle.h"
#include "sjme/nvm/mleShelves.h"

#pragma region(mleInfo)
	#define SJME_NVM_MLE_SHELF AtomicShelf
#pragma endregion(mleInfo)

#pragma region(gcLock)
SJME_NVM_MLE_FUNCTION_DECL(gcLock)
{
	/* NanoCoat does not have a GC, everything is reference counted. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = INT32_C(0x53716B21);
	return SJME_ERROR_NONE;
}
#pragma endregion(gcLock)

#pragma region(gcUnlock)
SJME_NVM_MLE_FUNCTION_DECL(gcUnlock)
{
	/* NanoCoat does not have a GC, everything is reference counted. */
	return SJME_ERROR_NONE;
}
#pragma endregion(gcUnlock)

#pragma region(spinLock)
SJME_NVM_MLE_FUNCTION_DECL(spinLock)
{
	sjme_errorCode error;
	sjme_nvm inState;
	sjme_jint cycle;
	
	/* Recover state. */
	inState = SJME_F_S(inFrame);
	if (inState == NULL)
		return SJME_ERROR_ILLEGAL_STATE;
	
	/* Do nothing if the cycle count is negative. */
	cycle = argV[0].v.i;
	if (cycle < 0)
		return SJME_ERROR_NONE;
	
	/* For multithreaded and cooperative mode where there is no tic limit */
	/* set, just perform a natural loop yield. */
	/* Or if we have not reached the actual cycle limit yet. */
	if (inState->threadModel == SJME_NVM_MLE_THREAD_MULTI ||
		inState->globals.ticLimit <= 0 ||
		cycle < inState->globals.ticLimit)
	{
		/* Only yield */
		sjme_nvm_loop_yield(inState);
		
		/* Success! */
		return SJME_ERROR_NONE;
	}
	
	/* Otherwise, unschedule this thread. */
	if (sjme_error_is(error = sjme_nvm_task_taskScheduleOut(inState,
		SJME_F_T(inFrame), NULL, 0, 0)))
		return sjme_error_vmError(inFrame, error);
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(spinLock)

#pragma region(tick)
SJME_NVM_MLE_FUNCTION_DECL(tick)
{
	sjme_nvm_task inTask;
	
	/* Recover the task. */
	inTask = SJME_F_K(inFrame);
	if (inTask == NULL)
		return SJME_ERROR_ILLEGAL_STATE;
	
	/* Return the task global tick counter. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = sjme_atomic_ga(sjme_jint, 
		&inTask->globals.atomicTick, 1) + 1;
	return SJME_ERROR_NONE;
}
#pragma endregion(tick)

SJME_NVM_MLE_SHELF_DECLARE(AtomicShelf) =
{
	SJME_NVM_MLE_DEFINE(gcLock,
		SJME_MD(SJME_MD_I, 
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_I, 
			SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(gcUnlock,
		SJME_MD(SJME_MD_V, 
			SJME_MD_I),
		SJME_MP(SJME_MP_V, 
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(spinLock,
		SJME_MD(SJME_MD_V, 
			SJME_MD_I),
		SJME_MP(SJME_MP_V, 
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(tick,
		SJME_MD(SJME_MD_I, 
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_I, 
			SJME_MDMP___NO_ARGS__)),
	
	SJME_NVM_MLE_STOP()
};
