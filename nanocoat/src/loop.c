/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

#include "sjme/nvm/bytecode.h"
#include "sjme/nvm/task.h"
#include "sjme/nvm/nvm.h"
#include "sjme/nvm/loop.h"
#include "sjme/nvm/jdwp.h"
#include "sjme/debug.h"
#include "sjme/nvm/boot.h"
#include "sjme/nvm/cleanup.h"

typedef struct sjme_nvm_loopTickState
{
	/** The current frame index. */
	sjme_jint frameIndex;
	
	/** The remaining ticks. */
	sjme_jint remaining;
	
	/** The toss level. */
	sjme_jint tossedLevel;
	
	/** The current frame. */
	sjme_nvm_frame currentFrame;
	
	/** The current code. */
	sjme_nvm_class_codeInfo currentCode;
	
	/** The raw byte code to execute. */
	sjme_byteCode* rawCode;
	
	/** The pointer to the byte code. */
	sjme_byteCode* ev;
	
	/** The instructor vector to execute. */
	sjme_byteCode iv;
	
	/** The PC change information. */
	sjme_nvm_byteCode_pcNew pcNew;
	
	/** The default PC change to take, if not explicitely set. */
	sjme_nvm_byteCode_pcNew pcDefault;
	
	/** The instruction lookup table used. */
	const sjme_nvm_byteCode_func (*lut)[SJME_NVM_NUM_JAVA_BYTECODES];
	
	/** The instruction function. */
	sjme_nvm_byteCode_func lutFunc;
	
	/** The object that has been tossed. */
	sjme_jobject tossed;
	
	/** Has an exception been handled? */
	sjme_jboolean handled;
	
	/** Is this a callback thread? */
	sjme_jboolean isCallback;
	
	/** Is this an explicit thread? */
	sjme_jboolean isExplicit;
	
	/** The pushed exception and/or return value. */
	sjme_jvalueTyped push;
	
	/** The task this is in. */
	sjme_nvm_task inTask;
	
	/** The state this is in. */
	sjme_nvm inState;
	
	/** The debug state. */
	sjme_jdwp jdwp;
	
	/** The frame commit. */
	sjme_nvm_frame_gcCommit commit;
	
	/** The thread status. */
	sjme_nvm_thread_statusType status;
	
	/** Force sleep to occur? */
	sjme_jboolean forceSleep;
	
	/** Force exception check or pop. */
	sjme_jboolean forceCheckPop;
} sjme_nvm_loopTickState;

static sjme_inline void sjme_nvm_loopTryYield(
	sjme_attrInNotNull sjme_nvm inState)
{
	sjme_jint busyTime, yieldTime;
	sjme_nvm_threadSchedule* schedule;
	
	if (inState == NULL || inState->schedule == NULL)
		return;
	
	/* Having the schedule is nice. */
	schedule = inState->schedule;

	/* Busy loop? Just return and re-run? */
	busyTime = ++schedule->busyTimer;
	if (busyTime < schedule->busyMax)
		return;
	
	/* Yield instead of a longer sleep delay? */
	yieldTime = ++schedule->yieldTimer; 
	if (yieldTime < schedule->yieldMax)
		sjme_nvm_loop_yield(inState);

	/* Sleep instead of yield. */
	else
		sjme_thread_sleep(schedule->nothingMillis,
			schedule->nothingNanos);
}

static sjme_thread_result sjme_attrThreadCall sjme_nvm_loop_tickCrash(
	sjme_thread_parameter rawThread)
{
	sjme_nvm_thread inThread;

	/* Recover thread. */
	inThread = SJME_THREAD_PARAM_POINTER(rawThread);
	if (inThread == NULL)
		return SJME_THREAD_RESULT(SJME_ERROR_NONE);
	
	/* Crash occurred! */
	sjme_emitB("**********************************************************");
	sjme_emitB("SquirrelJME VM Crash: %p", rawThread);

	/* Print stack trace. */
	sjme_nvm_task_stackTraceThread(inThread);
	
	/* Trailer. */
	sjme_emitB("**********************************************************");
	
	/* No error generally. */
	return SJME_THREAD_RESULT(SJME_ERROR_NONE);
}

static sjme_errorCode sjme_nvm_loop_tickCheckSync(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInNotNull sjme_nvm_loopTickState* lts)
{
	sjme_errorCode error;
	
	if (inThread == NULL || lts == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Need to enter the monitor? */
	if (!SJME_NVM_FLAG_IS(lts->currentFrame->flags,
		FRAME_STATE_SYNC_ENTER))
	{
		/* Enter synchronization happened, so do not have it happen again. */
		/* Note that if we fail to grab the monitor, then the thread will */
		/* start waiting on that monitor. */
		lts->currentFrame->flags |= SJME_NVM_FRAME_STATE_SYNC_ENTER;
		
		/* Note that if this force preempts, then this will return that. */
		if (sjme_error_is(error = sjme_nvm_instance_monitorEnter(
			inThread, lts->currentFrame->instance)))
			return sjme_error_default(error);
	}
	
	/* Do nothing otherwise. */
	return SJME_ERROR_NONE;
}

static sjme_errorCode sjme_nvm_loop_tickNonFrame(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInNotNull sjme_nvm_loopTickState* lts,
	sjme_attrOutNullable sjme_jboolean* isTerminated)
{
	sjme_errorCode error;
	
	if (inThread == NULL || lts == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Is there a debugger attached? If so we should poll it. */
	/* Never for callback threads because those will just deadlock. */
	if (lts->jdwp != NULL && !lts->isCallback)
		if (sjme_error_is(error = sjme_jdwp_sessionPoll(lts->jdwp)))
			return sjme_error_default(error);
		
	/* If this task is terminating, unwind everything. */
	if (sjme_atomic_g(sjme_jint, &lts->inTask->terminate) !=
		SJME_NVM_TERMINATE_NOT)
	{
		/* Leave all thread frames. */
		while (inThread->numFrames > 0)
			if (sjme_error_is(error = sjme_nvm_task_threadLeave(inThread)))
				return sjme_error_default(error);

		/* All threads have been cleaned up? */
		if ((sjme_atomic_ga(sjme_jint, 
			&lts->inTask->numThreads[SJME_NVM_THREAD_COUNT_AWAIT_CLEANUP],
			-1) - 1) <= 0)
		{
			/* Mark task as terminated to the caller. */
			if (isTerminated)
				*isTerminated = SJME_JNI_TRUE;

			/* Flag task as cleaned up. */
			sjme_atomic_cs(sjme_jint, &lts->inTask->terminate,
				SJME_NVM_TERMINATE_CLEANUP,
				SJME_NVM_TERMINATE_COMPLETE);

			/* Reduce the running task count. */
			/* This might be the final thread so reduce this to zero. */
			if ((sjme_atomic_ga(sjme_jint, &lts->inState->numRunningTasks,
				-1) - 1) <= 0)
			{
				if (isTerminated)
					*isTerminated = SJME_JNI_TRUE;
			}
		}
		
		/* Do not execute actual byte code. */
		return SJME_ERROR_SKIP_DONE;
	}
	
	/* Success! */
	return SJME_ERROR_NONE;
}

static sjme_errorCode sjme_nvm_loop_tickForceSleep(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInNotNull sjme_nvm_loopTickState* lts)
{
	sjme_errorCode error;
	sjme_nvm_frame_conditionFunc conditionFunc;
	sjme_jobject monitorWait;
	
	if (inThread == NULL || lts == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Reset force sleep */
	lts->forceSleep = SJME_JNI_FALSE;
	
	/* Are we waiting on a monitor? */
	monitorWait = sjme_atomic_g(sjme_jobject, &inThread->schedule.monitorWait);
	if (monitorWait != NULL)
	{
		/* Try to enter the monitor, if this fails, then we preempt again. */
		if (sjme_error_is(error = sjme_nvm_instance_monitorEnter(
			inThread, monitorWait)))
			return sjme_error_default(error);
		
		/* We grabbed the monitor so clear it. */
		sjme_atomic_cs(sjme_jobject, &inThread->schedule.monitorWait,
			monitorWait, NULL);
		
		/* Count it down. */
		if (sjme_error_is(error = sjme_nvm_instance_countDown(monitorWait)))
			return sjme_error_default(error);
	}

	/* If the frame is waiting for a condition to be met, then */
	/* everything else must not be done until that is actually met. */
	/* This will force sleep until such is met. */
	conditionFunc = sjme_noLint(lts->currentFrame)->condition.function;
	if (conditionFunc != NULL)
		if (sjme_error_is(error = conditionFunc(lts->currentFrame,
			0, NULL)))
		{
			/* Some other error? Fail. */
			if (error != SJME_ERROR_NOT_MATCHED)
				return sjme_error_default(error);
			
			/* Force sleep. */
			lts->forceSleep = SJME_JNI_TRUE;
			
			/* Schedule out the thread, via yield. */
			if (sjme_error_is(error = sjme_nvm_task_taskScheduleOut(
				lts->inState, inThread, NULL, 0, 0)))
				return sjme_error_default(error);
		}
	
	/* Need to handle synchronized methods? */
	/* Note that if a condition failed, we do not check this yet. */
	if (!lts->forceSleep &&
		SJME_NVM_FLAG_IS(lts->currentFrame->flags, FRAME_STATE_NEED_SYNC))
		if (sjme_error_is(error = sjme_nvm_loop_tickCheckSync(
			inThread, lts)))
		{
			/* Some other error? Fail. */
			if (error != SJME_ERROR_MONITOR_FORCE_PREEMPT)
				return sjme_error_default(error);
			
			/* Force sleep. */
			lts->forceSleep = SJME_JNI_TRUE;
			
			/* Schedule out the thread, via monitor yield. */
			if (sjme_error_is(error = sjme_nvm_task_taskScheduleOut(
				lts->inState, inThread, lts->currentFrame->instance,
				0, 0)))
				return sjme_error_default(error);
		}
	
	/* Was sleep forced? */
	if (lts->forceSleep)
	{
		/* Forced sleep threads are penalized in their scheduling. */
		sjme_atomic_ga(sjme_jint, &inThread->schedule.bonus,
			-sjme_atomic_g(sjme_jint, &inThread->priority));
		
		return SJME_ERROR_MONITOR_FORCE_PREEMPT;
	}
	
	/* Otherwise, thread can run normally. */
	return SJME_ERROR_NONE;
}

sjme_errorCode sjme_nvm_loop_main(
	sjme_attrInNotNull sjme_nvm inState,
	sjme_attrOutNullable sjme_jint* exitCode)
{
	sjme_errorCode error;
	sjme_jboolean terminated;
	
	if (inState == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Iterate the virtual machine loop. */
	for (terminated = SJME_JNI_FALSE; !terminated;)
	{
		/* Tick the virtual machine. */
		/* Always uses the default tick rate. */
		if (sjme_error_is(error = sjme_nvm_loop_tick(inState, 
			INT32_MIN, NULL, &terminated, SJME_JNI_FALSE)))
		{
			/* Fail unless this was interrupted. */
			if (error == SJME_ERROR_INTERRUPTED)
				continue;
			goto fail_loop;
		}
		
		/* Try performing the loop yield? */
		sjme_nvm_loopTryYield(inState);
	}

	/* Success! */
	if (exitCode != NULL)
		*exitCode = sjme_atomic_g(sjme_jint, &inState->lastExitCode);
	return SJME_ERROR_NONE;
	
fail_loop:
	if (exitCode != NULL)
		*exitCode = sjme_atomic_g(sjme_jint, &inState->lastExitCode);
	return sjme_error_default(error);
}

sjme_errorCode sjme_nvm_loop_tickExplicit(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrOutNullable sjme_jvalueTyped* argRCopy)
{
	sjme_errorCode error;
	sjme_jboolean vmDead;
	sjme_jint minFrameLevel, ticLimit;
	sjme_nvm inState;

	if (inThread == NULL || inFrame == NULL)
		return SJME_ERROR_NONE;

	inState = SJME_T_S(inThread);
	if (inState == NULL)
		return SJME_ERROR_ILLEGAL_STATE;

	if (SJME_F_T(inFrame) != inThread)
		return SJME_ERROR_INVALID_ARGUMENT;

	/* Get the frame level now, because if the frame is GCed or popped then */
	/* we cannot read it while it runs. */
	minFrameLevel = inFrame->index;

	/* If this is not an explicit thread, it is possible we may be able to */
	/* do nested thread scheduling to handle this call cooperatively. */
	/* This is only done in these specific cases, otherwise the VM destroys */
	/* itself or enters some kind of deadlock. */
	/* This is generally used for callback threads from supporting libraries */
	/* that have additional threads that are outside the VM thread logic. */
	if ((inThread->flags & SJME_NVM_THREAD_IS_EXPLICIT) == 0)
	{
		/* The current thread model must be cooperative or pre-emptive. */
		/* Otherwise, this cannot be done for this thread. */
		if (inState->threadModel != SJME_NVM_MLE_THREAD_SINGLE_COOP &&
			inState->threadModel != SJME_NVM_MLE_THREAD_SINGLE_PREEMPT)
			return SJME_ERROR_INVALID_ARGUMENT;

		/* If this is not the current thread, then we are in some other */
		/* thread... only bad stuff will happen here. */
		if (!sjme_thread_equal(sjme_thread_currentR(),
			sjme_atomic_g(sjme_thread, &inThread->nativeThread)))
			return SJME_ERROR_INVALID_EXPLICIT_NEST;

		/* We cannot just keep running forever, otherwise this will just */
		/* never exit until some unspecified condition just happens. */
		/* Thus, there needs to be a tic limit. */
		/* If the configured tic limit is too low, clamp it to a minimum */
		/* as callback threads will heavily stall the virtual machine. */
		if (inState->globals.ticLimit > 0)
			ticLimit = sjme_max(SJME_CONFIG_NESTED_THREAD_TIC_LIMIT,
				inState->globals.ticLimit);
		else
			ticLimit = SJME_CONFIG_NESTED_THREAD_TIC_LIMIT_HIGH;

		/* We just keep running every thread and scheduling until the */
		/* thread we actually care about falls below the frame level. */
		vmDead = SJME_JNI_FALSE;
		while (inThread->numFrames >= minFrameLevel && !vmDead)
		{
			/* Run tics. */
			if (sjme_error_is(error = sjme_nvm_loop_tick(inState,
				ticLimit, NULL, &vmDead, 
				SJME_JNI_FALSE)))
				return sjme_error_default(error);

			/* Yield to let other threads run. */
			sjme_nvm_loop_yield(inState);
		}

		/* Always capture the return value at the end, if desired. */
		goto skip_captureReturn;
	}

	/* Run the thread explicitly. */
	vmDead = SJME_JNI_FALSE;
	while (!vmDead)
	{
		/* Tick this thread as much as possible. */
		if (sjme_error_is(error = sjme_nvm_loop_tickThread(inThread,
			INT32_MIN, minFrameLevel, NULL, &vmDead)))
		{
			/* Any other error. */
			if (error != SJME_ERROR_MINIMUM_FRAME_LEVEL)
				return sjme_error_default(error);
			
			/* Minimum frame level means we must stop, as this could */
			/* actually be a nested loop execution, in which case things */
			/* will go very wrong if we start executing a higher level. */
			break;
		}

		/* Yield to let other threads run. */
		sjme_nvm_loop_yield(inState);
	}

skip_captureReturn:
	/* Force thread to be in the sleeping state. */
	sjme_atomic_cs(sjme_nvm_thread_statusType, &inThread->status,
		SJME_NVM_THREAD_STATUS_RUNNING_EXPLICIT,
		SJME_NVM_THREAD_STATUS_SLEEPING);
	
	/* Capture the return value? */
	if (argRCopy != NULL)
		memmove(argRCopy, &inThread->returned, sizeof(*argRCopy));

	/* Success! */
	return SJME_ERROR_NONE;
}

sjme_errorCode sjme_nvm_loop_tick(
	sjme_attrInNotNull sjme_nvm inState,
	sjme_attrInValue sjme_attrInNegativeOnePositive sjme_jint maxTics,
	sjme_attrOutNullable sjme_jint* ticRemainder,
	sjme_attrOutNullable sjme_jboolean* isTerminated,
	sjme_attrInValue sjme_jboolean doYield)
{
	sjme_errorCode error;
	sjme_jint remaining;
	sjme_nvm_thread runThread;
	sjme_jboolean terminated, preemptCoop;
	
	if (inState == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	if (maxTics < -1 && maxTics != INT32_MIN)
		return SJME_ERROR_INVALID_ARGUMENT;
	
	/* This cannot be called in multithreaded mode as this will run */
	/* every thread through the schedular. */
	if (inState->threadModel == SJME_NVM_MLE_THREAD_MULTI)
		return SJME_ERROR_NOT_SINGLE_THREADED;

	/* Use the default tic limit? That is, do not run forever? */
	if ((maxTics == -1 || maxTics == INT32_MIN) &&
		inState->globals.ticLimit > 0)
		maxTics = inState->globals.ticLimit;

	/* Calculate initial remaining tics. */
	remaining = (maxTics < 0 ? -1 : maxTics);
	
	/* Is this pre-emptive coop mode? */
	preemptCoop = (inState->threadModel == SJME_NVM_MLE_THREAD_SINGLE_PREEMPT);

	/* Keep ticking until nothing left is to be done. */
	runThread = NULL;
	terminated = SJME_JNI_FALSE;
	while ((remaining == -1 || remaining > 0) && !terminated)
	{
		/* Always clear the thread in preemptive mode as we always want to */
		/* select a new thread to run. */
		if (preemptCoop)
			runThread = NULL;
		
		/* Otherwise, we are in single threaded mode and we really want to */
		/* run this thread as much as we possibly can. */
		else if (runThread != NULL)
		{
			/* If the thread is no longer scheduled, then it cannot run. */
			/* This is also the case if it gets GCed. */
			if (!sjme_nvm_isAR(runThread, 
					SJME_NVM_STRUCT_THREAD_INSTANCE) ||
				sjme_atomic_g(sjme_nvm_threadScheduleMode,
					&runThread->schedule.mode) != SJME_NVM_THREAD_SCHEDULED)
				runThread = NULL;
		}
		
		/* Grab next thread to run, if no thread is selected. */
		/* This will always be the case in preempt coop, whereas for single */
		/* coop this is only the case when unscheduled. */
		if (runThread == NULL)
		{
			if (sjme_error_is(error = sjme_nvm_task_taskScheduleNext(
				inState, &runThread, &terminated)))
				return sjme_error_vmError(inState, error);
		}

		/* Terminated? */
		if (terminated)
			break;

		/* Nothing to run? Give up CPU slice and re-run. */
		if (runThread == NULL)
		{
			/* Try performing the loop yield? */
			if (doYield)
				sjme_nvm_loopTryYield(inState);
			
			/* Run again. */
			continue;
		}
		
		/* Reset the timers, since we did run something. */
		inState->schedule->busyTimer = 0;
		inState->schedule->yieldTimer = 0;

		/* Otherwise execute the single thread. */
		if (sjme_error_is(error = sjme_nvm_loop_tickThread(
			runThread, remaining, -1,
			&remaining, &terminated)))
		{
			/* Forced monitor preemption is valid. */
			if (error != SJME_ERROR_MONITOR_FORCE_PREEMPT)
				return sjme_error_vmError(runThread, error);
		}
	}
	
	/* Terminated? */
	if (terminated && isTerminated != NULL)
		*isTerminated = SJME_JNI_TRUE;

	/* Success! */
	return SJME_ERROR_NONE;
}

sjme_errorCode sjme_nvm_loop_tickThread(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInValue sjme_attrInNegativeOnePositive sjme_jint maxTics,
	sjme_attrInValue sjme_attrInNegativeOnePositive sjme_jint minFrameLevel,
	sjme_attrOutNullable sjme_jint* ticRemainder,
	sjme_attrOutNullable sjme_jboolean* isTerminated)
{
	sjme_errorCode error, success;
	sjme_nvm_loopTickState lts;
	sjme_nvm inState;
	
	if (inThread == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	if ((maxTics < -1 && maxTics != INT32_MIN) || minFrameLevel < -1)
		return SJME_ERROR_INVALID_ARGUMENT;
	
	/* Recover state. */
	inState = SJME_T_S(inThread);
	
	/* Reset the tick state. */
	memset(&lts, 0, sizeof(lts));

	/* Set crash context thread. */
	sjme_debug_crashContext(sjme_nvm_loop_tickCrash, inThread);

	/* The remaining execution count is always at the max tic count. */
	lts.remaining = (maxTics == INT32_MIN ? -1 : maxTics);

	/* The error to emit on success, in the event there is another condition */
	/* such as the frame level being hit. */
	success = SJME_ERROR_NONE;

	/* Initialized to make the linter not noisy. */
	lts.currentFrame = NULL;
	lts.currentCode = NULL;
	lts.rawCode = NULL;
	lts.tossed = NULL;
	lts.tossedLevel = -1;
	
	/* Is this a callback thread? */
	lts.isCallback = ((sjme_atomic_g(sjme_nvm_thread_startType,
		&inThread->start) == SJME_NVM_THREAD_START_CALLBACK));
	lts.isExplicit = ((inThread->flags & SJME_NVM_THREAD_IS_EXPLICIT) == 0);
	
	/* Continuous code execution. */
	lts.inTask = SJME_T_K(inThread);
	lts.inState = SJME_T_S(inThread);
	lts.frameIndex = -2;
	lts.jdwp = lts.inState->jdwp;
	memset(&lts.pcNew, 0, sizeof(lts.pcNew));
	while (lts.remaining == -1 || lts.remaining > 0)
	{
		/* Execute non frame specific actions. */
		if (sjme_error_is(error = sjme_nvm_loop_tickNonFrame(inThread,
			&lts, isTerminated)))
		{
			/* Not skipping because done? */
			if (error != SJME_ERROR_SKIP_DONE)
				goto fail_any;
			
			/* Skip to being done. */
			goto skip_done;
		}
		
		/* Tick down. */
		if (lts.remaining > 0)
			lts.remaining--;
		
		/* Get current top-most frame, if it changed. */
		if (lts.frameIndex != (inThread->numFrames - 1))
		{
			/* Are there any actual frames left? */
			lts.frameIndex = (inThread->numFrames - 1);
			if (lts.frameIndex < 0 && minFrameLevel >= 0)
			{
				/* If we are expecting a minimum frame, once all the frames */
				/* are gone then the frame level is gone. */
				if (minFrameLevel >= 0)
				{
					success = SJME_ERROR_MINIMUM_FRAME_LEVEL;
					goto skip_done;
				}
				
				/* Otherwise, do a normal exit. */
				break;
			}
			
			lts.currentFrame = inThread->frames->elements[lts.frameIndex];
			lts.currentCode = lts.currentFrame->inCode;
			lts.rawCode = lts.currentCode->rawCode;
		}

		/* Thread is below the desired thread level? */
		if (minFrameLevel >= 0 && (lts.currentFrame == NULL ||
			lts.currentFrame->index < minFrameLevel))
		{
			/* Successful, but we still want the number of remaining tics */
			/* as that could be used for counting/throttling. */
			success = SJME_ERROR_MINIMUM_FRAME_LEVEL;
			goto skip_done;
		}
		
		/* Determine if the thread should be forcibly slept. */
		if (sjme_error_is(error = sjme_nvm_loop_tickForceSleep(inThread,
			&lts)))
		{
			/* Some other error? */
			if (error != SJME_ERROR_MONITOR_FORCE_PREEMPT)
				goto fail_any;
			
			/* We cannot execute here. */
			success = error;
			goto skip_done;
		}
		
		/* Thread is actually running, so set the running state. */
		if (lts.isExplicit)
			sjme_atomic_s(sjme_nvm_thread_statusType, &inThread->status,
				SJME_NVM_THREAD_STATUS_RUNNING_EXPLICIT);
		else
			sjme_atomic_s(sjme_nvm_thread_statusType, &inThread->status,
				SJME_NVM_THREAD_STATUS_RUNNING);
		
		/* The frame was marked as a check pop and we are entering it again, */
		/* so we have to handle the exception or pop the frame as athrow */
		/* will just fail again. */
		lts.forceCheckPop = SJME_JNI_FALSE;
		if (SJME_NVM_FLAG_IS(lts.currentFrame->flags,
			FRAME_STATE_FORCE_CHECK_OR_POP))
		{
			/* Force a check or pop. */
			lts.forceCheckPop = SJME_JNI_TRUE;
			
			/* Go directly to that. */
			goto skip_checkPop;
		}

		/* Read instruction vector. */
		lts.ev = &lts.rawCode[lts.currentFrame->pc];
		lts.iv = *lts.ev;

		/* Pre-determine default instruction offset. */
		lts.pcDefault.type = SJME_NVM_BYTECODE_PC_DEFAULT;
		lts.pcDefault.adjust = sjme_nvm_byteCode_lengths[lts.iv];
		lts.pcDefault.popFrame = SJME_JNI_FALSE;

		/* Default PC adjustment must be calculated? */
		if (lts.pcDefault.adjust < SJME_NVM_BYTECODE_LENGTH_NO_DEFAULT_5)
			if (sjme_error_is(error = sjme_nvm_byteCode_calcLength(
				lts.currentFrame, lts.iv, lts.ev, &lts.pcDefault)))
				goto fail_any;

		/* The instruction length cannot run past the end of the code. */
		if (sjme_noLint(lts.currentFrame)->pc + lts.pcDefault.adjust >
			lts.currentFrame->inCode->rawCodeLen)
		{
			error = SJME_ERROR_INVALID_INSTRUCTION;
			goto fail_any;
		}

		/* Which LUT table to use? */
		lts.lut = sjme_nvm_byteCodeLutTable(lts.iv);
		if (lts.lut == NULL)
		{
			error = SJME_ERROR_INVALID_INSTRUCTION;
			goto fail_any;
		}
		
		/* Increment the global instruction clock. */
		/* This is generally used to detect total stalls/deadlocks. */
#if defined(SJME_CONFIG_HAS_JLONG_ATOMIC)
		sjme_atomic_ga(sjme_jlongNative, 
			&inState->globals.instructionClock, 1);
#else
		/* -1 is the highest unsigned integer value, hence if we are the one */
		/* who incremented at this value then we know we are the one to */
		/* overflow the clock. */
		if (-1 == sjme_atomic_ga(sjme_jint,
			&inState->globals.instructionClock, 1))
			sjme_atomic_ga(sjme_jint, 
				&inState->globals.instructionClockHi, 1);
#endif

		/* The instruction should be valid for the LUT. */
		lts.lutFunc = (*lts.lut)[lts.iv];
		if (lts.lutFunc == NULL)
		{
			error = SJME_ERROR_INVALID_INSTRUCTION;
			goto fail_any;
		}
		
		/* Store last PC and IV, for trace purposes. */
		lts.currentFrame->lastPc = sjme_noLint(lts.currentFrame)->pc;
		lts.currentFrame->lastIv = lts.iv;

		/* Do not handle the instruction if there is an exception waiting. */
		/* But as long as we are still below the toss level. */
		lts.tossed = sjme_atomic_g(sjme_jobject, &inThread->tossed);
		lts.tossedLevel = sjme_atomic_g(sjme_jint, &inThread->tossedLevel);
		if (lts.tossed != NULL && (lts.tossedLevel < 0 ||
			inThread->numFrames < lts.tossedLevel))
			goto skip_thrown;

#if defined(SJME_CONFIG_DEBUG_BYTECODES)
		/* Debug. */
		sjme_messageB("%2d@%3d: %s (%s.%s %s)", 
			frameIndex, currentFrame->pc, sjme_nvm_byteCode_names[iv],
			sjme_charSeq_tempUtf(currentFrame->inClass->fieldName),
			sjme_charSeq_tempUtf(currentFrame->inMethod->member.name->seq),
			sjme_charSeq_tempUtf(currentFrame->inMethod->member.type->seq));
#endif

		/* Execute handler. */
		memmove(&lts.pcNew, &lts.pcDefault, sizeof(lts.pcNew));
		if (sjme_error_is(error = lts.lutFunc(lts.currentFrame, lts.iv, 
			lts.ev, &lts.pcNew)))
			goto fail_any;
		
		/* Has an exception been thrown by the instruction? */
		lts.tossed = sjme_atomic_g(sjme_jobject, &inThread->tossed);
		lts.tossedLevel = sjme_atomic_g(sjme_jint, &inThread->tossedLevel);
		
		/* If athrow failed, likely due to a null object, we need to force */
		/* the frame to check itself. */
		if (lts.pcNew.type == SJME_NVM_BYTECODE_PC_THROW_FAIL)
		{
			/* Set force pop. */
			lts.currentFrame->flags |= SJME_NVM_FRAME_STATE_FORCE_CHECK_OR_POP;
			
			/* Change to a recycle so that any constructor runs. */
			lts.pcNew.type = SJME_NVM_BYTECODE_PC_RECYCLE;
		}

		/* If recycling, we can skip handling exceptions here. */
		if (lts.pcNew.type == SJME_NVM_BYTECODE_PC_RECYCLE)
			continue;
		
skip_checkPop:
skip_thrown:
		/* Are we handling an exception, and we are running below any */
		/* implicit initialization frames? */
		/* This always happens if we are in a forced check or pop as */
		/* otherwise we will end up in a stuck athrow forever. */
		if ((lts.tossed != NULL && (lts.tossedLevel >= 0 &&
			inThread->numFrames <= lts.tossedLevel)) ||
			lts.forceCheckPop)
		{
			/* We are finished running the constructor, so set the toss */
			/* level to a very high amount so any sub-calls are not done */
			/* freely. */
			sjme_atomic_s(sjme_jint, &inThread->tossedLevel, INT32_MAX);
			
			/* Find exception handler to jump to. */
			lts.handled = SJME_JNI_FALSE;
			if (sjme_error_is(error = sjme_nvm_task_frameHandler(
				lts.currentFrame, lts.tossed, &lts.handled, &lts.pcNew)))
				goto fail_any;

			/* If handled, we need to prepare for the handler. */
			if (lts.handled)
			{
				/* No longer handle the exception. */
				if (!sjme_atomic_cs(sjme_jobject, &inThread->tossed,
					lts.tossed, NULL))
					goto fail_any;

				/* Clear the tossed level. */
				sjme_atomic_s(sjme_jint, &inThread->tossedLevel, -1);

				/* Clear the stack. */
				memset(&lts.commit, 0, sizeof(lts.commit));
				if (sjme_error_is(error = sjme_nvm_task_frameStackClear(
					lts.currentFrame, &lts.commit)))
					goto fail_any;

				/* Push the exception to the stack. */
				memset(&lts.push, 0, sizeof(lts.push));
				lts.push.t = SJME_JAVA_TYPE_ID_OBJECT;
				lts.push.v.l = lts.tossed;
				if (sjme_error_is(error = sjme_nvm_task_frameStackPush(
					lts.currentFrame, &lts.commit, &lts.push)))
					goto fail_any;

				/* Lower the count as it is now on the stack and will now be */
				/* gone from tossed. */
				if (sjme_error_is(error = sjme_nvm_instance_countDown(
					lts.tossed)))
					goto fail_any;
				
				/* Clear tossed. */
				lts.tossed = NULL;
				
				/* Commit GC. */
				if (sjme_error_is(error = sjme_nvm_task_frameCommit(
					lts.currentFrame, &lts.commit)))
					return sjme_error_vmError(lts.currentFrame, error);
			}

			/* If not handled, pop the frame so we put the exception onto */
			/* the caller's stack. */
			else
			{
				/* If there is an uncaught exception in a static initializer */
				/* then we need to set an actual linkage error here. */
				if (SJME_NVM_FRAME_STATE_IS(lts.currentFrame->flags, 
					INIT_STATIC))
				{
					/* Mark the class as bad. */
					sjme_atomic_cs(sjme_jint, 
						&lts.currentFrame->inClass->error,
						SJME_ERROR_NONE,
						sjme_error_default(SJME_ERROR_LINKAGE_ERROR));
					
					/* Emit the exception to the caller. */
					if (sjme_error_is(error = sjme_nvm_task_threadEmit(
						inThread,
						SJME_NVM_COMMON_EXCEPTION_LINKAGE_ERROR,
						SJME_AS_JTHROWABLE(lts.tossed),
						"Uncaught in <clinit>.")))
						goto fail_any;
				}
				
				/* Leave the frame. */
				lts.pcNew.popFrame = SJME_JNI_TRUE;
			}
		}
		
		/* If recycling, do not commit to actually making progress. This is */
		/* here in the event we entered a default constructor for an */
		/* implicit exception, and it has to initialize a class. */
		if (lts.pcNew.type == SJME_NVM_BYTECODE_PC_RECYCLE)
			continue;

		/* Popping the current frame? */
		if (lts.pcNew.popFrame)
		{
			/* Need to exit the monitor? */
			if (SJME_NVM_FLAG_IS(lts.currentFrame->flags,
				FRAME_STATE_NEED_SYNC))
			{
				/* Not exited yet? */
				if (!SJME_NVM_FLAG_IS(lts.currentFrame->flags,
					FRAME_STATE_SYNC_EXIT))
				{
					/* Exit the monitor. */
					if (sjme_error_is(error = sjme_nvm_instance_monitorExit(
						inThread, lts.currentFrame->instance)))
						goto fail_any;
					
					/* Set as exited. */
					lts.currentFrame->flags |= SJME_NVM_FRAME_STATE_SYNC_EXIT;
				}
			}
			
			
			/* Pop the stack frame. */
			if (sjme_error_is(error = sjme_nvm_task_threadLeave(inThread)))
				goto fail_any;

			/* On the next one the frame index will be invalid. */
			continue;
		}

		/* Set new PC address, in non-exception cases. */
		if (lts.pcNew.type == SJME_NVM_BYTECODE_PC_DEFAULT)
		{
			/* Default adjust can never go negative. */
			if (lts.pcNew.adjust <= 0)
			{
				error = SJME_ERROR_INVALID_PC_ADJUST;
				goto fail_any;
			}

			/* Adjustment is valid. */
			sjme_noLint(lts.currentFrame)->pc += lts.pcNew.adjust;
		}
		else if (lts.pcNew.type == SJME_NVM_BYTECODE_PC_RELATIVE)
			sjme_noLint(lts.currentFrame)->pc += lts.pcNew.adjust;
		else
			sjme_noLint(lts.currentFrame)->pc = lts.pcNew.adjust;
		
		/* PC address is not valid. */
		if (lts.currentFrame->pc < 0 ||
			lts.currentFrame->pc > sjme_noLint(lts.currentCode)->rawCodeLen)
		{
			error = SJME_ERROR_INVALID_CODE_ADDRESS;
			goto fail_any;
		}
	}
	
	/* Clear crash context. */
skip_done:
	sjme_debug_crashContext(NULL, NULL);
	
	/* Give remaining, if requested. */
	if (ticRemainder != NULL)
		*ticRemainder = lts.remaining;
	return success;
	
fail_any:
	/* Clear crash context. */
	sjme_debug_crashContext(NULL, NULL);

	/* Fail. */
	return sjme_error_vmError(inThread, sjme_error_default(error));
}

sjme_errorCode sjme_nvm_loop_yield(
	sjme_attrInNotNull sjme_nvm inState)
{
	if (inState == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* If not in low power mode, just yield. */
	if (inState == NULL || !inState->bootParamCopy->lowPower)
		sjme_thread_yield();
	
	/* Otherwise, explicitly sleep. */
	else
		sjme_thread_sleep(1, 0);
	
	/* Success! */
	return SJME_ERROR_NONE;
}
