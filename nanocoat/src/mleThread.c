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
#include "sjme/nvm/mle.h"
#include "sjme/nvm/mleShelves.h"

#pragma region(mleInfo)
	#define SJME_NVM_MLE_SHELF ThreadShelf
#pragma endregion(mleInfo)

static sjme_errorCode sjme_nvm_mleFunc_waitForUpdateCheck(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInValue sjme_intPointer condition,
	sjme_attrOutNotNull sjme_jvalueTyped* stackPush)
{
	sjme_errorCode error;
	
	if (inFrame == NULL || stackPush == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Was this actually interrupted? */
	if (sjme_error_is(error = sjme_nvm_task_threadInterruptCheck(
		SJME_F_T(inFrame), SJME_JNI_TRUE)))
	{
		if (error != SJME_ERROR_INTERRUPTED)
			return sjme_error_default(error);

		/* Return as interrupted! */
		stackPush->t = SJME_BASIC_TYPE_ID_INTEGER;
		stackPush->v.i = 1;
		
		/* Stop waiting! */
		return SJME_ERROR_NONE;
	}

	/* Did the frame count actually change? */
	if (condition != sjme_atomic_g(sjme_jint,
		&SJME_F_K(inFrame)->numThreads[SJME_NVM_THREAD_COUNT_ALL]))
	{
		/* Not interrupted. */
		stackPush->t = SJME_BASIC_TYPE_ID_INTEGER;
		stackPush->v.i = 0;
		
		/* Stop waiting! */
		return SJME_ERROR_NONE;
	}

	/* Still waiting for it to complete. */
	return SJME_ERROR_NOT_MATCHED;
}

#pragma region(aliveThreadCount)
SJME_NVM_MLE_FUNCTION_DECL(aliveThreadCount)
{
	sjme_jboolean includeMain, includeDaemon;
	sjme_jint count;
	sjme_nvm_task inTask;

	/* Including main and/or daemon threads? */
	includeMain = (argV[0].v.i != 0);
	includeDaemon = (argV[1].v.i != 0);

	/* Working with the frame's task. */
	inTask = SJME_F_K(inFrame);

	/* Get the base thread count. */
	count = sjme_atomic_g(sjme_jint, &inTask->numThreads[
		(includeDaemon ? SJME_NVM_THREAD_COUNT_ALL :
			SJME_NVM_THREAD_COUNT_NORMAL)]);

	/* If not including the main thread, reduce by the count which should */
	/* always be one. */
	if (!includeMain)
		count -= sjme_atomic_g(sjme_jint, 
			&inTask->numThreads[SJME_NVM_THREAD_COUNT_MAIN]);

	/* Return the count. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = count;
	return SJME_ERROR_NONE;
}
#pragma endregion(aliveThreadCount)

#pragma region(createVMThread)
SJME_NVM_MLE_FUNCTION_DECL(createVMThread)
{
	sjme_errorCode error;
	sjme_nvm_thread thread;
	sjme_jstring name;
	sjme_charSeq seq;
	sjme_nvm_stringPool_string poolString;
	sjme_cchar threadName[SJME_MAX_FILE_NAME];

	/* This cannot be null, but it must also be an actual thread instance. */
	thread = (sjme_nvm_thread)argV[0].v.l;
	if (thread == NULL ||
		!sjme_nvm_isAR(thread, SJME_NVM_STRUCT_THREAD_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);

	/* Optional thread name. */
	name = (sjme_jstring)argV[1].v.l;
	if (name != NULL && !sjme_nvm_isAR(name,
		SJME_NVM_STRUCT_STRING_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);

	/* Was a name specified? */
	memset(threadName, 0, sizeof(threadName));
	if (name != NULL)
	{
		/* Is the pool string valid? */
		seq = NULL;
		poolString = sjme_atomic_g(sjme_nvm_stringPool_string,
			&name->poolString);
		if (poolString != NULL)
			seq = poolString->seq;

		/* Try the normal sequence otherwise */
		if (seq == NULL)
			seq = sjme_atomic_g(sjme_charSeq, &name->seq);

		/* Try using this name if it is valid. */
		if (seq != NULL)
			snprintf(threadName, SJME_MAX_FILE_NAME - 1,
				"%s",
				sjme_charSeq_tempUtf(seq));
	}

	/* Make something up if the thread name is blank still. */
	if (threadName[0] == '\0')
		snprintf(threadName, SJME_MAX_FILE_NAME - 1,
			"Thread@%" PRIx32 "",
			(sjme_jint)thread->object.identityHash);
	threadName[SJME_MAX_FILE_NAME - 1] = '\0';

	/* Initialize the thread. */
	if (sjme_error_is(error = sjme_nvm_task_threadInit(SJME_F_K(inFrame),
		thread, threadName)))
		return sjme_error_mleCall(inFrame, error);

	/* Success! */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)thread;
	return SJME_ERROR_NONE;
}
#pragma endregion(createVMThread)

#pragma region(currentExitCode)
SJME_NVM_MLE_FUNCTION_DECL(currentExitCode)
{
	sjme_nvm_task inTask;
	
	/* Recover task. */
	inTask = SJME_F_K(inFrame);
	if (inTask == NULL)
		return SJME_ERROR_ILLEGAL_STATE;
	
	/* This is just a read of the exit code value. */
	argR->t = SJME_BASIC_TYPE_ID_INTEGER;
	argR->v.i = sjme_atomic_g(sjme_jint, &inTask->exitCode);
	return SJME_ERROR_NONE;
}
#pragma endregion(currentExitCode)

#pragma region(currentJavaThread)
SJME_NVM_MLE_FUNCTION_DECL(currentJavaThread)
{
	sjme_errorCode error;
	
	/* Native threads are VM threads. */
	/* currentJavaThread() and currentVMThread() are the same as in */
	/* NanoCoat threads are unified. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)SJME_F_T(inFrame);

	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(currentJavaThread)

#pragma region(currentVMThread)
SJME_NVM_MLE_FUNCTION_DECL(currentVMThread)
{
	sjme_errorCode error;
	
	/* Native threads are VM threads. */
	/* currentJavaThread() and currentVMThread() are the same as in */
	/* NanoCoat threads are unified. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)SJME_F_T(inFrame);

	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(currentVMThread)

#pragma region(equals)
SJME_NVM_MLE_FUNCTION_DECL(equals)
{
	sjme_nvm_thread a, b;
	
	/* These most must be threads. */
	a = (sjme_nvm_thread)argV[0].v.l;
	b = (sjme_nvm_thread)argV[1].v.l;
	if (a == NULL || b == NULL ||
		!sjme_nvm_isAR(a, SJME_NVM_STRUCT_THREAD_INSTANCE) ||
		!sjme_nvm_isAR(b, SJME_NVM_STRUCT_THREAD_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Are these exactly the same thread pointer? */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = (a == b ? 1 : 0);
	return SJME_ERROR_NONE;
}
#pragma endregion(equals)

#pragma region(javaThreadClearInterrupt)
SJME_NVM_MLE_FUNCTION_DECL(javaThreadClearInterrupt)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(javaThreadClearInterrupt)

#pragma region(javaThreadRunnable)
SJME_NVM_MLE_FUNCTION_DECL(javaThreadRunnable)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(javaThreadRunnable)

#pragma region(javaThreadSetDaemon)
SJME_NVM_MLE_FUNCTION_DECL(javaThreadSetDaemon)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(javaThreadSetDaemon)

#pragma region(mainClass)
SJME_NVM_MLE_FUNCTION_DECL(mainClass)
{
	sjme_errorCode error;
	sjme_nvm_task task;
	sjme_jclass mainClass;

	/* Recover task. */
	task = sjme_atomic_g(sjme_nvm_task, &inFrame->inTask);
	if (task == NULL)
		return SJME_ERROR_ILLEGAL_STATE;

	/* There is no main class? */
	if (task->globals.mainClassName == NULL)
	{
		argR->t = SJME_JAVA_TYPE_ID_OBJECT;
		argR->v.l = NULL;
		return SJME_ERROR_NONE;
	}

	/* Locate the main class, do not initialize. */
	mainClass = NULL;
	if (sjme_error_is(error = sjme_nvm_vmClass_loaderLoad(task->classLoader,
		&mainClass, SJME_F_T(inFrame),
		sjme_atomic_g(sjme_charSeq,
			&task->globals.mainClassName->seq),
			SJME_JNI_FALSE)) ||
			mainClass == NULL)
		return sjme_error_vmError(inFrame, error);

	/* Return whatever main class was found. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = SJME_AS_JOBJECT(mainClass);
	return SJME_ERROR_NONE;
}
#pragma endregion(mainClass)

#pragma region(model)
SJME_NVM_MLE_FUNCTION_DECL(model)
{
	sjme_nvm inState;
	
	/* Recover state. */
	inState = SJME_F_S(inFrame);
	if (inState == NULL)
		return SJME_ERROR_ILLEGAL_STATE;
	
	/* This is directly the thread model value. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = (sjme_jint)inState->threadModel;
	return SJME_ERROR_NONE;
}
#pragma endregion(model)

#pragma region(runProcessMain)
SJME_NVM_MLE_FUNCTION_DECL(runProcessMain)
{
	sjme_errorCode error;
	sjme_nvm_task task;
	sjme_jclass mainClass;
	sjme_jarray mainArgs;
	sjme_jmethodID mainMethod;
	sjme_nvm_frame ignoreFrame;
	sjme_jvalueTyped mainArgV[1];
	sjme_jint i, n;

	/* Recover task. */
	task = sjme_atomic_g(sjme_nvm_task, &inFrame->inTask);
	if (task == NULL)
		return SJME_ERROR_ILLEGAL_STATE;

	/* Locate the main class. */
	mainClass = NULL;
	if (sjme_error_is(error = sjme_nvm_vmClass_loaderLoad(task->classLoader,
		&mainClass, SJME_F_T(inFrame),
		sjme_atomic_g(sjme_charSeq, 
			&task->globals.mainClassName->seq), SJME_JNI_FALSE)) ||
		mainClass == NULL)
		return sjme_error_vmError(inFrame, error);

	/* The class needs to be initialized first. */
	if (sjme_atomic_g(sjme_jint, &mainClass->isInitialized) !=
		SJME_VM_CLASS_INIT_LOAD_DONE)
		return sjme_error_mleCall(inFrame,
			SJME_ERROR_CLASS_NOT_INITIALIZED);

	/* Locate the main method. */
	mainMethod = NULL;
	if (sjme_error_is(error = sjme_nvm_vmMethod_idByNameTypeU(
		mainClass, SJME_F_T(inFrame),
		SJME_NVM_CLASS_MEMBER_STATIC, SJME_JNI_TRUE,
		"main", "([Ljava/lang/String;)V", &mainMethod)) ||
		mainMethod == NULL)
		return sjme_error_vmError(inFrame, error);

	/* Allocate main arguments. */
	mainArgs = NULL;
	n = (task->globals.mainArgs == NULL ? 0 : task->globals.mainArgs->length);
	if (sjme_error_is(error = sjme_nvm_instance_objectArrayNew(
		SJME_F_T(inFrame), SJME_AS_JARRAYP(&mainArgs),
		sjme_nvm_task_commonClassR(SJME_F_T(inFrame),
			SJME_NVM_COMMON_STRING), n)))
		return sjme_error_vmError(inFrame, error);

	/* Fill in array arguments, directly. */
	for (i = 0; i < n; i++)
		if (sjme_error_is(error = sjme_nvm_vmField_cisSetS(
			&mainArgs->e, i, NULL,
			SJME_VLS_JOBJECT(task->globals.mainArgs->elements[i]))))
		return sjme_error_vmError(inFrame, error);
	
	/* Setup arguments. */
	memset(mainArgV, 0, sizeof(mainArgV));
	mainArgV[0].t = SJME_JAVA_TYPE_ID_OBJECT;
	mainArgV[0].v.l = SJME_AS_JOBJECT(mainArgs);
	
	/* Enter the frame. */
	ignoreFrame = NULL;
	return sjme_nvm_task_threadEnter(SJME_F_T(inFrame),
		&ignoreFrame, mainMethod, SJME_NVM_CALL_NON_VIRTUAL,
		1, mainArgV);
}
#pragma endregion(runProcessMain)

#pragma region(setCurrentExitCode)
SJME_NVM_MLE_FUNCTION_DECL(setCurrentExitCode)
{
	sjme_nvm_task inTask;
	
	/* Recover task. */
	inTask = SJME_F_K(inFrame);
	if (inTask == NULL)
		return SJME_ERROR_ILLEGAL_STATE;
	
	/* Just directly set the exit code, atomically naturally. */
	sjme_atomic_s(sjme_jint, &inTask->exitCode,
		argV[0].v.i);
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(setCurrentExitCode)

#pragma region(setTrace)
SJME_NVM_MLE_FUNCTION_DECL(setTrace)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(setTrace)

#pragma region(sleep)
SJME_NVM_MLE_FUNCTION_DECL(sleep)
{
	sjme_errorCode error;
	sjme_jint milli, nanos;
	sjme_nvm inState;
	
	/* Recover state. */
	inState = SJME_F_S(inFrame);
	if (inState == NULL)
		return SJME_ERROR_ILLEGAL_STATE;
	
	/* Get both millis and nanos. */
	milli = argV[0].v.i;
	nanos = argV[1].v.i;
	
	/* Out of range? */
	if (milli < 0 || nanos < 0 || nanos > INT32_C(999999))
		return sjme_error_mleCall(inFrame, SJME_ERROR_INVALID_ARGUMENT);
	
	/* For multithreaded, just call yield/sleep directly as there is no */
	/* actual scheduling system. */
	if (inState->threadModel == SJME_NVM_MLE_THREAD_MULTI)
	{
		/* Do we yield or sleep? */
		if (milli == 0 && nanos == 0)
			sjme_thread_yield();
		else
			sjme_thread_sleep(milli, nanos);
		
		/* Success! */
		return SJME_ERROR_NONE;
	}
	
	/* Otherwise, this thread is always unscheduled. */
	if (sjme_error_is(error = sjme_nvm_task_taskScheduleOut(inState,
		SJME_F_T(inFrame), NULL, milli, nanos)))
		return sjme_error_vmError(inFrame, error);
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(sleep)

#pragma region(toJavaThread)
SJME_NVM_MLE_FUNCTION_DECL(toJavaThread)
{
	sjme_nvm_thread thread;
	
	/* Must be a thread. */
	thread = (sjme_nvm_thread)argV[0].v.l;
	if (thread == NULL ||
		!sjme_nvm_isAR(thread, SJME_NVM_STRUCT_THREAD_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Native threads are VM threads. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)thread;
	return SJME_ERROR_NONE;
}
#pragma endregion(toJavaThread)

#pragma region(toVMThread)
SJME_NVM_MLE_FUNCTION_DECL(toVMThread)
{
	sjme_nvm_thread thread;
	
	/* Must be a thread. */
	thread = (sjme_nvm_thread)argV[0].v.l;
	if (!sjme_nvm_isAR(thread, SJME_NVM_STRUCT_THREAD_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Native threads are VM threads. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)thread;
	return SJME_ERROR_NONE;
}
#pragma endregion(toVMThread)

#pragma region(vmThreadId)
SJME_NVM_MLE_FUNCTION_DECL(vmThreadId)
{
	sjme_nvm_thread thread;
	
	/* Must be a VMThread. */
	thread = (sjme_nvm_thread)argV[0].v.l;
	if (thread == NULL || !sjme_nvm_isAR(thread,
		SJME_NVM_STRUCT_THREAD_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);

	/* Just get the thread ID. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = thread->threadId;
	return SJME_ERROR_NONE;
}
#pragma endregion(vmThreadId)

#pragma region(vmThreadInterrupt)
SJME_NVM_MLE_FUNCTION_DECL(vmThreadInterrupt)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(vmThreadInterrupt)

#pragma region(vmThreadIsAlive)
SJME_NVM_MLE_FUNCTION_DECL(vmThreadIsAlive)
{
	sjme_nvm_thread thread;
	sjme_nvm_thread_startType startType;
	
	/* Must be a VMThread. */
	thread = (sjme_nvm_thread)argV[0].v.l;
	if (thread == NULL || !sjme_nvm_isAR(thread,
		SJME_NVM_STRUCT_THREAD_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Depends on the start type. */
	startType = sjme_atomic_g(sjme_nvm_thread_startType,
		&thread->start);

	/* Finished and finishing threads are considered not alive, finishing */
	/* because they are in the process of being forcibly unrolled. */
	/* Note that threads in the never started state are considered alive. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = (startType == SJME_NVM_THREAD_START_FINISHING ||
		startType == SJME_NVM_THREAD_START_FINISHED ? 0 : 1);
	return SJME_ERROR_NONE;
}
#pragma endregion(vmThreadIsAlive)

#pragma region(vmThreadIsMain)
SJME_NVM_MLE_FUNCTION_DECL(vmThreadIsMain)
{
	sjme_nvm_thread thread;
	
	/* Must be a VMThread. */
	thread = (sjme_nvm_thread)argV[0].v.l;
	if (thread == NULL || !sjme_nvm_isAR(thread,
		SJME_NVM_STRUCT_THREAD_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);

	/* Is a simple flag get. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = !!thread->isMain;
	return SJME_ERROR_NONE;
}
#pragma endregion(vmThreadIsMain)

#pragma region(vmThreadIsStarted)
SJME_NVM_MLE_FUNCTION_DECL(vmThreadIsStarted)
{
	sjme_nvm_thread thread;
	sjme_nvm_thread_startType startType;
	
	/* Must be a VMThread. */
	thread = (sjme_nvm_thread)argV[0].v.l;
	if (thread == NULL || !sjme_nvm_isAR(thread,
		SJME_NVM_STRUCT_THREAD_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Depends on the start type. */
	startType = sjme_atomic_g(sjme_nvm_thread_startType,
		&thread->start);

	/* Only if this is not the never type, was this ever started. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = (startType > SJME_NVM_THREAD_START_NEVER ? 1 : 0);
	return SJME_ERROR_NONE;
}
#pragma endregion(vmThreadIsStarted)

#pragma region(vmThreadSetPriority)
SJME_NVM_MLE_FUNCTION_DECL(vmThreadSetPriority)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(vmThreadSetPriority)

#pragma region(vmThreadStart)
SJME_NVM_MLE_FUNCTION_DECL(vmThreadStart)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(vmThreadStart)

#pragma region(vmThreadTask)
SJME_NVM_MLE_FUNCTION_DECL(vmThreadTask)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(vmThreadTask)

#pragma region(waitForUpdate)
SJME_NVM_MLE_FUNCTION_DECL(waitForUpdate)
{
	sjme_errorCode error;
	sjme_nvm inState;
	sjme_jboolean interrupted, forget;
	sjme_jint ms;

	/* How long to rest for? */
	ms = argV[0].v.i;
	if (ms < 0)
		return SJME_ERROR_MLE_CALL;

	/* Forget that we executed this method? */
	forget = SJME_JNI_FALSE;
	
	/* Wait for an update on multithreaded systems. */
	inState = SJME_F_S(inFrame);
	if (inState->threadModel == SJME_NVM_MLE_THREAD_MULTI)
	{
		sjme_todo("Impl?");
		return sjme_error_notImplemented(0);
	}

	/* Single threaded thread operation. */
	else
	{
		/* Check interrupt pre-sleep. */
		if (sjme_error_is(error = sjme_nvm_task_threadInterruptCheck(
			SJME_F_T(inFrame), SJME_JNI_TRUE)))
		{
			/* Some other error? */
			if (error != SJME_ERROR_INTERRUPTED)
				return sjme_error_default(error);

			/* This was actually interrupted. */
			argR->t = SJME_JAVA_TYPE_ID_INTEGER;
			argR->v.i = 1;
			return SJME_ERROR_NONE;
		}
		
		/* Schedule out this thread. */
		if (sjme_error_is(error =
			sjme_nvm_task_taskScheduleOut(inState, SJME_F_T(inFrame),
				NULL, ms, 0)))
			return sjme_error_default(error);

		/* Because we just scheduled out this, this call cannot complete. */
		forget = SJME_JNI_TRUE;
	}

	/* Not finishing this call? We need to wait for the count to change */
	if (forget)
	{
		/* Wait for an update to occur. */
		if (sjme_error_is(error = sjme_nvm_task_frameWaitFor(inFrame,
			sjme_nvm_mleFunc_waitForUpdateCheck, ms,
			sjme_atomic_g(sjme_jint,
				&SJME_F_K(inFrame)->numThreads[SJME_NVM_THREAD_COUNT_ALL]))))
		{
			/* Some other errors? */
			if (error != SJME_ERROR_NOT_MATCHED)
				return sjme_error_default(error);
			
			/* No change. */
			argR->t = SJME_JAVA_TYPE_ID_INTEGER;
			argR->v.i = 0;
			return SJME_ERROR_NONE;
		}

		/* We must not push the value to the stack, it is done in the */
		/* condition. */
		return SJME_ERROR_CANCEL_MLE_CALL;
	}
	
	/* Not interrupted, and finished. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = 0;
	return SJME_ERROR_NONE;
}
#pragma endregion(waitForUpdate)

SJME_NVM_MLE_SHELF_DECLARE(ThreadShelf) =
{
	SJME_NVM_MLE_DEFINE(aliveThreadCount,
		SJME_MD(SJME_MD_I, SJME_MD_Z SJME_MD_Z),
		SJME_MP(SJME_MP_I, SJME_MP_I SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(createVMThread,
		SJME_MD(SJME_MD_BRACKET(VMThread), SJME_MD_THREAD SJME_MD_STRING),
		SJME_MP(SJME_MP_L, SJME_MP_L SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(currentExitCode,
		SJME_MD(SJME_MD_I, SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_I, SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(currentJavaThread,
		SJME_MD(SJME_MD_THREAD, SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L, SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(currentVMThread,
		SJME_MD(SJME_MD_BRACKET(VMThread), SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L, SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(equals,
		SJME_MD(SJME_MD_Z, SJME_MD_BRACKET(VMThread) SJME_MD_BRACKET(VMThread)),
		SJME_MP(SJME_MP_I, SJME_MP_L SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(javaThreadClearInterrupt,
		SJME_MD(SJME_MD_Z, SJME_MD_THREAD),
		SJME_MP(SJME_MP_I, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(javaThreadRunnable,
		SJME_MD(SJME_MD_RUNNABLE, SJME_MD_THREAD),
		SJME_MP(SJME_MP_L, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(javaThreadSetDaemon,
		SJME_MD(SJME_MD_V, SJME_MD_THREAD),
		SJME_MP(SJME_MP_V, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(mainClass,
		SJME_MD(SJME_MD_CLASS, SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L, SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(model,
		SJME_MD(SJME_MD_I, SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_I, SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(runProcessMain,
		SJME_MD(SJME_MD_V, SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_V, SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(setCurrentExitCode,
		SJME_MD(SJME_MD_V, SJME_MD_I),
		SJME_MP(SJME_MP_V, SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(setTrace,
		SJME_MD(SJME_MD_V, SJME_MD_STRING SJME_MD_A(SJME_MD_BRACKET(TracePoint))),
		SJME_MP(SJME_MP_V, SJME_MP_L SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(sleep,
		SJME_MD(SJME_MD_V, SJME_MD_I SJME_MD_I),
		SJME_MP(SJME_MP_V, SJME_MP_I SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(toJavaThread,
		SJME_MD(SJME_MD_THREAD, SJME_MD_BRACKET(VMThread)),
		SJME_MP(SJME_MP_L, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(toVMThread,
		SJME_MD(SJME_MD_BRACKET(VMThread), SJME_MD_THREAD),
		SJME_MP(SJME_MP_L, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(vmThreadId,
		SJME_MD(SJME_MD_I, SJME_MD_BRACKET(VMThread)),
		SJME_MP(SJME_MP_I, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(vmThreadInterrupt,
		SJME_MD(SJME_MD_V, SJME_MD_BRACKET(VMThread)),
		SJME_MP(SJME_MP_V, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(vmThreadIsAlive,
		SJME_MD(SJME_MD_Z, SJME_MD_BRACKET(VMThread)),
		SJME_MP(SJME_MP_I, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(vmThreadIsMain,
		SJME_MD(SJME_MD_Z, SJME_MD_BRACKET(VMThread)),
		SJME_MP(SJME_MP_I, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(vmThreadIsStarted,
		SJME_MD(SJME_MD_Z, SJME_MD_BRACKET(VMThread)),
		SJME_MP(SJME_MP_I, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(vmThreadSetPriority,
		SJME_MD(SJME_MD_V, SJME_MD_BRACKET(VMThread) SJME_MD_I),
		SJME_MP(SJME_MP_V, SJME_MP_L SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(vmThreadStart,
		SJME_MD(SJME_MD_Z, SJME_MD_BRACKET(VMThread)),
		SJME_MP(SJME_MP_I, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(vmThreadTask,
		SJME_MD(SJME_MD_BRACKET(Task), SJME_MD_BRACKET(VMThread)),
		SJME_MP(SJME_MP_L, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(waitForUpdate,
		SJME_MD(SJME_MD_Z, SJME_MD_I),
		SJME_MP(SJME_MP_I, SJME_MP_I)),
	
	SJME_NVM_MLE_STOP()
};
