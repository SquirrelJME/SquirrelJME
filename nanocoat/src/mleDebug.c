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
#include "sjme/nvm/mle.h"
#include "sjme/nvm/mleShelves.h"

#pragma region(mleInfo)
	#define SJME_NVM_MLE_SHELF DebugShelf
#pragma endregion(mleInfo)

#pragma region(breakpoint)
SJME_NVM_MLE_FUNCTION_DECL(breakpoint)
{
#if defined(SJME_CONFIG_DEBUG)
	/* This is only done when debugging is enabled. */
	sjme_debug_abort(SJME_ERROR_BREAKPOINT);
#endif
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(breakpoint)

#pragma region(getThrowableTrace)
SJME_NVM_MLE_FUNCTION_DECL(getThrowableTrace)
{
	sjme_jthrowable throwable;
	sjme_jclass isClass;
	sjme_jarray result;
	
	/* Must be a basic object. */
	throwable = (sjme_jthrowable)argV[0].v.l;
	if (throwable == NULL ||
		!sjme_nvm_isAR(throwable, SJME_NVM_STRUCT_OBJECT_INSTANCE))
		return SJME_ERROR_MLE_CALL;

	/* Must be of the throwable special type. */
	isClass = sjme_atomic_g(sjme_jclass, &throwable->object.isClass);
	if (isClass == NULL ||
		!(SJME_NVM_ACC_IS(isClass->special, SPECIAL_THROWABLE_CLASS) ||
		SJME_NVM_ACC_IS(isClass->special, SPECIAL_THROWABLE_SUBCLASS)))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Initialize with nothing first. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = NULL;
	
	/* Get the throwable special, provided it is a valid array still. */
	result = sjme_atomic_g(sjme_jarray, &throwable->stackTrace);
	if (result != NULL &&
		sjme_nvm_isAR(result, SJME_NVM_STRUCT_ARRAY_INSTANCE))
		argR->v.l = (sjme_jobject)result;

	/* Success!. */
	return SJME_ERROR_NONE;
}
#pragma endregion(getThrowableTrace)

#pragma region(pointAddress)
SJME_NVM_MLE_FUNCTION_DECL(pointAddress)
{
	sjme_jbracketTrace trace;
	
	/* Must be a trace point. */
	trace = (sjme_jbracketTrace)argV[0].v.l;
	if (trace == NULL ||
		!sjme_nvm_isAR(trace, SJME_NVM_STRUCT_BRACKET_TRACE_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Directly get the requested value. */
	argR->t = SJME_JAVA_TYPE_ID_LONG;
	argR->v.j.full = trace->capture.address;
	return SJME_ERROR_NONE;
}
#pragma endregion(pointAddress)

#pragma region(pointClass)
SJME_NVM_MLE_FUNCTION_DECL(pointClass)
{
	sjme_errorCode error;
	sjme_jbracketTrace trace;
	sjme_nvm_class_info info;
	sjme_jclass inClass;
	sjme_jstring result;
	
	/* Must be a trace point. */
	trace = (sjme_jbracketTrace)argV[0].v.l;
	if (trace == NULL ||
		!sjme_nvm_isAR(trace, SJME_NVM_STRUCT_BRACKET_TRACE_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Get both the class and its info. */
	inClass = trace->capture.inClass;
	info = NULL;
	if (inClass != NULL)
		info = sjme_atomic_g(sjme_nvm_class_info, &inClass->info);
	
	/* Is there a valid class and info? */
	/* There can be a valid class but no valid info, in the case of */
	/* virtual classes such as proxies. */
	if (inClass == NULL || info == NULL ||
		!sjme_nvm_isAR(inClass, SJME_NVM_STRUCT_CLASS_INSTANCE) ||
		!sjme_nvm_isAR(info, SJME_NVM_STRUCT_CLASS_INFO))
	{
		/* Return nothing then. */
		argR->t = SJME_JAVA_TYPE_ID_OBJECT;
		argR->v.l = NULL;
		return SJME_ERROR_NONE;
	}

	/* Use the runtime string name. */
	result = NULL;
	if (sjme_error_is(error = sjme_nvm_task_threadStringValueOfP(
		SJME_F_T(inFrame), &result, info->runtimeName)) || 
		result == NULL)
		return sjme_error_vmError(inFrame, error);

	/* Return the (interned) string value. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)result;
	return SJME_ERROR_NONE;
}
#pragma endregion(pointClass)

#pragma region(pointFile)
SJME_NVM_MLE_FUNCTION_DECL(pointFile)
{
	sjme_errorCode error;
	sjme_jbracketTrace trace;
	sjme_nvm_class_info info;
	sjme_jclass inClass;
	sjme_jstring result;
	
	/* Must be a trace point. */
	trace = (sjme_jbracketTrace)argV[0].v.l;
	if (trace == NULL ||
		!sjme_nvm_isAR(trace, SJME_NVM_STRUCT_BRACKET_TRACE_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Get both the class and its info. */
	inClass = trace->capture.inClass;
	info = NULL;
	if (inClass != NULL)
		info = sjme_atomic_g(sjme_nvm_class_info, &inClass->info);
	
	/* Is there a valid class and info? */
	/* There can be a valid class but no valid info, in the case of */
	/* virtual classes such as proxies. */
	/* Also return nothing if there is no actual source file. */
	if (inClass == NULL || info == NULL ||
		!sjme_nvm_isAR(inClass, SJME_NVM_STRUCT_CLASS_INSTANCE) ||
		!sjme_nvm_isAR(info, SJME_NVM_STRUCT_CLASS_INFO) ||
		info->sourceFile == NULL)
	{
		/* Return nothing then. */
		argR->t = SJME_JAVA_TYPE_ID_OBJECT;
		argR->v.l = NULL;
		return SJME_ERROR_NONE;
	}

	/* Use the source file string. */
	result = NULL;
	if (sjme_error_is(error = sjme_nvm_task_threadStringValueOfP(
		SJME_F_T(inFrame), &result, info->sourceFile)) || 
		result == NULL)
		return sjme_error_vmError(inFrame, error);

	/* Return the (interned) string value. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)result;
	return SJME_ERROR_NONE;
}
#pragma endregion(pointFile)

#pragma region(pointJavaAddress)
SJME_NVM_MLE_FUNCTION_DECL(pointJavaAddress)
{
	sjme_jbracketTrace trace;
	
	/* Must be a trace point. */
	trace = (sjme_jbracketTrace)argV[0].v.l;
	if (trace == NULL ||
		!sjme_nvm_isAR(trace, SJME_NVM_STRUCT_BRACKET_TRACE_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Directly get the requested value. */
	argR->t = SJME_JAVA_TYPE_ID_LONG;
	argR->v.j.full = trace->capture.lastPc;
	return SJME_ERROR_NONE;
}
#pragma endregion(pointJavaAddress)

#pragma region(pointJavaOperation)
SJME_NVM_MLE_FUNCTION_DECL(pointJavaOperation)
{
	sjme_jbracketTrace trace;
	
	/* Must be a trace point. */
	trace = (sjme_jbracketTrace)argV[0].v.l;
	if (trace == NULL ||
		!sjme_nvm_isAR(trace, SJME_NVM_STRUCT_BRACKET_TRACE_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Directly get the requested value. */
	argR->t = SJME_JAVA_TYPE_ID_LONG;
	argR->v.j.full = trace->capture.lastIv;
	return SJME_ERROR_NONE;
}
#pragma endregion(pointJavaOperation)

#pragma region(pointJavaLine)
SJME_NVM_MLE_FUNCTION_DECL(pointJavaLine)
{
	sjme_jbracketTrace trace;
	
	/* Must be a trace point. */
	trace = (sjme_jbracketTrace)argV[0].v.l;
	if (trace == NULL ||
		!sjme_nvm_isAR(trace, SJME_NVM_STRUCT_BRACKET_TRACE_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Directly get the requested value. */
	argR->t = SJME_JAVA_TYPE_ID_LONG;
	argR->v.j.full = trace->capture.sourceLine;
	return SJME_ERROR_NONE;
}
#pragma endregion(pointJavaLine)

#pragma region(pointMethodName)
SJME_NVM_MLE_FUNCTION_DECL(pointMethodName)
{
	sjme_errorCode error;
	sjme_jbracketTrace trace;
	sjme_nvm_class_codeInfo codeInfo;
	sjme_nvm_class_methodInfo methodInfo;
	sjme_jstring result;
	
	/* Must be a trace point. */
	trace = (sjme_jbracketTrace)argV[0].v.l;
	if (trace == NULL ||
		!sjme_nvm_isAR(trace, SJME_NVM_STRUCT_BRACKET_TRACE_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Get both the code and its info. */
	codeInfo = trace->capture.inCode;
	methodInfo = NULL;
	if (codeInfo == NULL)
		methodInfo = sjme_atomic_g(sjme_nvm_class_methodInfo,
			&codeInfo->inMethod);
	
	/* If there is no code nor method info, then we have no idea where */
	/* we are. */
	if (codeInfo == NULL || methodInfo == NULL ||
		!sjme_nvm_isAR(codeInfo, SJME_NVM_STRUCT_CODE_INFO) ||
		!sjme_nvm_isAR(methodInfo, SJME_NVM_STRUCT_METHOD_INFO))
	{
		/* Return nothing then. */
		argR->t = SJME_JAVA_TYPE_ID_OBJECT;
		argR->v.l = NULL;
		return SJME_ERROR_NONE;
	}

	/* Use the method name. */
	result = NULL;
	if (sjme_error_is(error = sjme_nvm_task_threadStringValueOfP(
		SJME_F_T(inFrame), &result, methodInfo->name)) || 
		result == NULL)
		return sjme_error_vmError(inFrame, error);

	/* Return the (interned) string value. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)result;
	return SJME_ERROR_NONE;
}
#pragma endregion(pointMethodName)

#pragma region(pointMethodType)
SJME_NVM_MLE_FUNCTION_DECL(pointMethodType)
{
	sjme_errorCode error;
	sjme_jbracketTrace trace;
	sjme_nvm_class_codeInfo codeInfo;
	sjme_nvm_class_methodInfo methodInfo;
	sjme_jstring result;
	
	/* Must be a trace point. */
	trace = (sjme_jbracketTrace)argV[0].v.l;
	if (trace == NULL ||
		!sjme_nvm_isAR(trace, SJME_NVM_STRUCT_BRACKET_TRACE_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Get both the code and its info. */
	codeInfo = trace->capture.inCode;
	methodInfo = NULL;
	if (codeInfo == NULL)
		methodInfo = sjme_atomic_g(sjme_nvm_class_methodInfo,
			&codeInfo->inMethod);
	
	/* If there is no code nor method info, then we have no idea where */
	/* we are. */
	if (codeInfo == NULL || methodInfo == NULL ||
		!sjme_nvm_isAR(codeInfo, SJME_NVM_STRUCT_CODE_INFO) ||
		!sjme_nvm_isAR(methodInfo, SJME_NVM_STRUCT_METHOD_INFO))
	{
		/* Return nothing then. */
		argR->t = SJME_JAVA_TYPE_ID_OBJECT;
		argR->v.l = NULL;
		return SJME_ERROR_NONE;
	}

	/* Use the method type. */
	result = NULL;
	if (sjme_error_is(error = sjme_nvm_task_threadStringValueOfP(
		SJME_F_T(inFrame), &result, methodInfo->type)) || 
		result == NULL)
		return sjme_error_vmError(inFrame, error);

	/* Return the (interned) string value. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)result;
	return SJME_ERROR_NONE;
}
#pragma endregion(pointMethodType)

#pragma region(traceStack)
SJME_NVM_MLE_FUNCTION_DECL(traceStack)
{
	sjme_errorCode error;
	sjme_nvm_thread inThread;
	sjme_jint count, i, into, lastPc, atLine, checkLine;
	sjme_jarray result;
	sjme_nvm_frame atFrame;
	sjme_list(sjme_nvm_frame)* frames;
	sjme_jbracketTrace point;
	sjme_nvm_class_codeInfo codeInfo;
	sjme_byteCodeLine* lineNumbers;

	/* Which thread is being operated one? */
	inThread = SJME_F_T(inFrame);

	/* Allocate an array with the frame count. */
	count = inThread->numFrames;
	result = NULL;
	if (sjme_error_is(error = sjme_nvm_instance_objectArrayNew(inThread,
		&result, sjme_nvm_task_commonClassR(inThread,
			SJME_NVM_COMMON_TRACE_POINT), count)) || result == NULL)
		return sjme_error_vmError(inFrame, error);
	
	/* Create trace point objects mapped to frames. */
	frames = inThread->frames;
	for (i = count - 1, into = 0; i >= 0; i--, into++)
	{
		/* Which frame is here? */
		atFrame = frames->elements[i];
		if (atFrame == NULL)
			continue;

		/* Is there a phantom trace point here? */
		point = (sjme_jbracketTrace)sjme_atomic_pg(
			&atFrame->phantomTracePoint);
		if (point != NULL && sjme_nvm_isAR(point,
			SJME_NVM_STRUCT_BRACKET_TRACE_INSTANCE))
		{
			/* If the point's ID is valid for the frame, we do not need */
			/* to actually recreate it as it still points to the same frame. */
			if (point->frame == atFrame && point->id == atFrame->id)
			{
				/* Store into the array. */
				if (sjme_error_is(error = sjme_nvm_vmField_cisSetS(
					&result->e, into, NULL, SJME_VLS_JOBJECT(point))))
					goto fail_setPoint;
				
				/* No need to create. */
				continue;
			}

			/* Needs to be created. */
			point = NULL;
		}
		
		/* It needs to be created. */
		point = NULL;
		if (sjme_error_is(error = sjme_nvm_instance_objectNewBracket(inThread,
			SJME_NVM_STRUCT_BRACKET_TRACE_INSTANCE, -1,
			SJME_AS_JOBJECTP(&point))) || point == NULL)
			goto fail_allocBracket;

		/* Set ID of the trace and what it points to. */
		point->frame = atFrame;
		point->id = atFrame->id;
		point->baseIndex = i;
		
		/* Code information is useful. */
		codeInfo = atFrame->inCode;
		
		/* Last PC is used for obtaining lines later. */
		lastPc = atFrame->lastPc;

		/* Capture a copy of the frame information as it will go away. */
		point->capture.inClass = atFrame->inClass;
		point->capture.inCode = codeInfo;
		point->capture.lastPc = lastPc;
		point->capture.lastIv = atFrame->lastIv;
		
		/* Invalidate source related fields first. */
		point->capture.address = -1;
		point->capture.sourceLine = -1;
		
		/* If there is code information, we can get more details. */
		if (codeInfo != NULL)
		{
#if defined(SJME_CONFIG_DEBUG)
			/* Get the direct address of the code pointer. */
			/* Only for debug VMs, otherwise this could be used to glean */
			/* memory details. */
			if (codeInfo->rawCode != NULL)
				point->capture.address = (sjme_intPointer)sjme_po(
					codeInfo->rawCode, point->capture.lastPc);
#endif
			
			/* Resolve the source line, if possible. */
			/* Naturally, if the PC is out of range then ignore. */
			lineNumbers = codeInfo->lineNumbers;
			if (lineNumbers != NULL && lastPc >= 0 && 
				lastPc < codeInfo->rawCodeLen)
			{
				/* Getting the source line is a backwards scan from the PC */
				/* address, we just return the one we find first. */
				for (atLine = lastPc; atLine >= 0; atLine--)
				{
					/* Negative line numbers mean that there is no line */
					/* number assigned for this address. */
					checkLine = lineNumbers[atLine];
					if (checkLine < 0)
						continue;
					
					/* Otherwise, we just use this line and stop. */
					point->capture.sourceLine = checkLine;
					break;
				}
			}
		}
		
		/* Store into the array. */
		if (sjme_error_is(error = sjme_nvm_vmField_cisSetS(
			&result->e, into, NULL, SJME_VLS_JOBJECT(point))))
			goto fail_setPoint;
	}

	/* Return the trace point array. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = SJME_AS_JOBJECT(result);
	return SJME_ERROR_NONE;

fail_setPoint:
fail_allocBracket:
	/* Count down the array so it gets GCed. */
	if (result != NULL)
		sjme_closeable_close(SJME_AS_CLOSEABLE(result));
	
	return sjme_error_vmError(inFrame, error);
}
#pragma endregion(traceStack)

#pragma region(traceThrowable)
SJME_NVM_MLE_FUNCTION_DECL(traceThrowable)
{
	sjme_errorCode error;
	sjme_jthrowable throwable;
	sjme_jvalueTyped result;
	sjme_jclass isClass;

	/* Must be a basic object. */
	throwable = (sjme_jthrowable)argV[0].v.l;
	if (!sjme_nvm_isAR(throwable, SJME_NVM_STRUCT_OBJECT_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Must be of the throwable special type. */
	isClass = sjme_atomic_g(sjme_jclass, &throwable->object.isClass);
	if (isClass == NULL ||
		!(SJME_NVM_ACC_IS(isClass->special, SPECIAL_THROWABLE_CLASS) ||
		SJME_NVM_ACC_IS(isClass->special, SPECIAL_THROWABLE_SUBCLASS)))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);

	/* We can just call the other MLE function here. */
	memset(&result, 0, sizeof(result));
	if (sjme_error_is(error = SJME_NVM_MLE_FUNCTION_NAME(traceStack, none)(
		inFrame, &result, 0, NULL)))
		return sjme_error_default(error);

	/* Set the throwable stack trace. */
	sjme_atomic_s(sjme_jarray, &throwable->stackTrace,
		sjme_weakUpR(sjme_jarray, result.v.l));

	/* Set the return value. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = result.v.l;
	return SJME_ERROR_NONE;
}
#pragma endregion(traceThrowable)

#pragma region(verbose)
SJME_NVM_MLE_FUNCTION_DECL(verbose)
{
	/* Not supported. */
	/* Verbosity is mostly intended for SpringCoat, which NanoCoat is */
	/* checked against. There also are the debug macros at compile time. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = 0;
	return SJME_ERROR_NONE;
}
#pragma endregion(verbose)

#pragma region(verboseInternalThread)
SJME_NVM_MLE_FUNCTION_DECL(verboseInternalThread)
{
	/* Not supported. */
	/* Verbosity is mostly intended for SpringCoat, which NanoCoat is */
	/* checked against. There also are the debug macros at compile time. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = 0;
	return SJME_ERROR_NONE;
}
#pragma endregion(verboseInternalThread)

#pragma region(verboseStop)
SJME_NVM_MLE_FUNCTION_DECL(verboseStop)
{
	/* Not supported. */
	/* Verbosity is mostly intended for SpringCoat, which NanoCoat is */
	/* checked against. There also are the debug macros at compile time. */
	return SJME_ERROR_NONE;
}
#pragma endregion(verboseStop)

SJME_NVM_MLE_SHELF_DECLARE(DebugShelf) =
{
	SJME_NVM_MLE_DEFINE(breakpoint,
		SJME_MD(SJME_MD_V, SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_V, SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(getThrowableTrace,
		SJME_MD(SJME_MD_A(SJME_MD_BRACKET(TracePoint)), SJME_MD_THROWABLE),
		SJME_MP(SJME_MP_L, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(pointAddress,
		SJME_MD(SJME_MD_J, SJME_MD_BRACKET(TracePoint)),
		SJME_MP(SJME_MP_J, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(pointClass,
		SJME_MD(SJME_MD_STRING, SJME_MD_BRACKET(TracePoint)),
		SJME_MP(SJME_MP_L, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(pointFile,
		SJME_MD(SJME_MD_STRING, SJME_MD_BRACKET(TracePoint)),
		SJME_MP(SJME_MP_L, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(pointJavaAddress,
		SJME_MD(SJME_MD_I, SJME_MD_BRACKET(TracePoint)),
		SJME_MP(SJME_MP_I, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(pointJavaOperation,
		SJME_MD(SJME_MD_I, SJME_MD_BRACKET(TracePoint)),
		SJME_MP(SJME_MP_I, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(pointJavaLine,
		SJME_MD(SJME_MD_I, SJME_MD_BRACKET(TracePoint)),
		SJME_MP(SJME_MP_I, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(pointMethodName,
		SJME_MD(SJME_MD_STRING, SJME_MD_BRACKET(TracePoint)),
		SJME_MP(SJME_MP_L, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(pointMethodType,
		SJME_MD(SJME_MD_STRING, SJME_MD_BRACKET(TracePoint)),
		SJME_MP(SJME_MP_L, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(traceStack,
		SJME_MD(SJME_MD_A(SJME_MD_BRACKET(TracePoint)), SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L, SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(traceThrowable,
		SJME_MD(SJME_MD_A(SJME_MD_BRACKET(TracePoint)), SJME_MD_THROWABLE),
		SJME_MP(SJME_MP_L, SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(verbose,
		SJME_MD(SJME_MD_I, SJME_MD_I),
		SJME_MP(SJME_MP_I, SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(verboseInternalThread,
		SJME_MD(SJME_MD_I, SJME_MD_I),
		SJME_MP(SJME_MP_I, SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(verboseStop,
		SJME_MD(SJME_MD_V, SJME_MD_I),
		SJME_MP(SJME_MP_V, SJME_MP_I)),
	SJME_NVM_MLE_STOP()
};
