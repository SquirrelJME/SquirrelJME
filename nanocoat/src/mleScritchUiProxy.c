/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

#include "sjme/nvm/cleanup.h"
#include "sjme/nvm/instanceProxy.h"
#include "sjme/nvm/task.h"
#include "sjme/nvm/mle.h"
#include "sjme/nvm/mleShelves.h"
#include "sjme/nvm/instance.h"
#include "sjme/nvm/instanceInspect.h"
#include "sjme/nvm/loop.h"

#pragma region(mleInfo)
	#define SJME_NVM_MLE_SHELF ScritchUiProxy
#pragma endregion(mleInfo)

#pragma region(returnThis)

#define SJME_NVM_MLE_SCRITCH_UI_RETURN_THIS(name) \
	SJME_NVM_MLE_FUNCTION_DECL(name) \
	{ \
		/* Always map the same type, since this could do bad things. */ \
		argR->t = argV[0].t; \
		argR->v.l = argV[0].v.l; \
		return SJME_ERROR_NONE; \
	}

/** Define a self returning interface method. */
#define SJME_NVM_MLE_SCRITCH_UI_DEFINE_THIS(name, type) \
	SJME_NVM_MLE_DEFINE(name, \
		/* Note the descriptor type differs from the actual type as this */ \
		/* is an instance method and not static. */ \
		SJME_MD(type, \
			SJME_MDMP___NO_ARGS__), \
		SJME_MP(SJME_MP_L, \
			SJME_MP_L)) \

SJME_NVM_MLE_SCRITCH_UI_RETURN_THIS(choice)
SJME_NVM_MLE_SCRITCH_UI_RETURN_THIS(component)
SJME_NVM_MLE_SCRITCH_UI_RETURN_THIS(container)
SJME_NVM_MLE_SCRITCH_UI_RETURN_THIS(environment)
SJME_NVM_MLE_SCRITCH_UI_RETURN_THIS(eventLoop)
SJME_NVM_MLE_SCRITCH_UI_RETURN_THIS(label)
SJME_NVM_MLE_SCRITCH_UI_RETURN_THIS(list)
SJME_NVM_MLE_SCRITCH_UI_RETURN_THIS(menu)
SJME_NVM_MLE_SCRITCH_UI_RETURN_THIS(paintable)
SJME_NVM_MLE_SCRITCH_UI_RETURN_THIS(panel)
SJME_NVM_MLE_SCRITCH_UI_RETURN_THIS(screen)
SJME_NVM_MLE_SCRITCH_UI_RETURN_THIS(scrollPanel)
SJME_NVM_MLE_SCRITCH_UI_RETURN_THIS(view)
SJME_NVM_MLE_SCRITCH_UI_RETURN_THIS(window)

#pragma endregion(returnThis)
#pragma region(general)

#define sjme_nvm_mle_scritchUiObject(v) \
	((sjme_jobject)(((sjme_scritchui_uiCommon)inState->intern->checkCast( \
		SJME_SCRITCHUI_TYPE_ANY, (v)))->frontEnd.base.wrapper))

/** Self interface. */
#define sjme_nvm_mle_selfInterface (argV[0].v.l)

/** Recover the ScritchUI interface. */
#define sjme_nvm_mle_recoverInterface() \
	do { \
	scritchUi = sjme_atomic_g(sjme_pointer, \
		&SJME_F_S(inFrame)->globals.scritchUi); \
	if (scritchUi == NULL) \
		return sjme_error_mleCall(inFrame, SJME_ERROR_HEADLESS_DISPLAY); \
	} while(0)

static sjme_jboolean sjme_nvm_mle_scritchUiIsAR(
	sjme_attrInNotNull sjme_scritchui scritchUi,
	sjme_attrInNotNull sjme_jbracketScritchUi bracket,
	sjme_attrInValue sjme_scritchui_uiType uiType)
{
	sjme_scritchui_uiCommon ref;
	
	if (scritchUi == NULL || bracket == NULL)
		return SJME_JNI_FALSE;
	
	/* This is not even a ScritchUI bracket? */
	if (!sjme_nvm_isAR(bracket, SJME_NVM_STRUCT_BRACKET_SCRITCH_UI))
		return SJME_JNI_FALSE;
	
	/* Check subtype. */
	/* Also check if the bracket's indicated type is compatible as well, */
	/* in the event that changes (memory corruption?). */
	ref = sjme_atomic_g(sjme_pointer, &bracket->ref);
	if (scritchUi->intern->isAR(ref, uiType))
		if (scritchUi->intern->isCompatibleId(bracket->type, 
			uiType))
			return SJME_JNI_TRUE;
	
	/* Unmatched. */
	return SJME_JNI_FALSE;
}

static sjme_errorCode sjme_nvm_mle_scritchUiExplicit(
	sjme_attrInNotNull sjme_scritchui scritchUi,
	sjme_attrInNotNull sjme_scritchui_listener_void* listener,
	sjme_attrInValue sjme_nvm_task_commonClassId commonClass,
	sjme_attrInNotNull sjme_lpcstr inMethodName,
	sjme_attrInNotNull sjme_lpcstr inMethodType,
	sjme_attrInNullable sjme_jvalueTyped* argR,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNotNull sjme_jvalueTyped* argV)
{
	sjme_nvm_thread uiThread;
	sjme_jobject javaCallback;
	sjme_nvm nvmState;
	sjme_nvm_task nvmTask;
	
	if (scritchUi == NULL || listener == NULL || argV == NULL ||
		inMethodName == NULL || inMethodType == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	if (argC <= 0)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Recover the Java callback. */
	javaCallback = listener->frontEnd.base.wrapper;
	if (!sjme_nvm_isAR(javaCallback, 
		SJME_NVM_STRUCT_ANY_OBJECT_INSTANCE))
		return SJME_ERROR_OBJECT_GONE;
	
	/* Recover the phantom VM state and task. */
	nvmState = sjme_atomic_g(sjme_nvm, &javaCallback->common.phantomState);
	nvmTask = sjme_atomic_g(sjme_nvm_task, &javaCallback->phantomTask);
	if (!sjme_nvm_isAR(nvmState, SJME_NVM_STRUCT_STATE) ||
		!sjme_nvm_isAR(nvmTask, SJME_NVM_STRUCT_TASK))
		return SJME_ERROR_OBJECT_GONE;
	
	/* Recover the callback thread. */
	uiThread = sjme_atomic_g(sjme_nvm_thread,
		&nvmTask->globals.scritchUiThread);
	if (!sjme_nvm_isAR(uiThread, SJME_NVM_STRUCT_THREAD_INSTANCE))
		return SJME_ERROR_OBJECT_GONE;
	
	/* First argument needs to be the native Java callback. */
	argV[0].t = SJME_JAVA_TYPE_ID_OBJECT;
	argV[0].v.l = javaCallback;
		
	/* Forward call. */
	return sjme_nvm_task_explicitEnterCC(uiThread,
		commonClass, SJME_NVM_CLASS_MEMBER_INSTANCE, 
		inMethodName, inMethodType, 
		argR, argC, argV);
}

static sjme_errorCode sjme_nvm_mle_scritchUiNew(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_scritchui scritchUi,
	sjme_attrInNotNull sjme_scritchui_uiCommon uiCommon,
	sjme_attrInValue sjme_scritchui_uiType subType,
	sjme_attrOutNotNull sjme_jbracketScritchUi* outBracket)
{
	sjme_errorCode error;
	sjme_jbracketScritchUi result;

	if (inFrame == NULL || scritchUi == NULL || uiCommon == NULL ||
		outBracket == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	if (subType <= SJME_SCRITCHUI_TYPE_RESERVED ||
		subType >= SJME_SCRITCHUI_NUM_UI_TYPES)
		return SJME_ERROR_INVALID_ARGUMENT;

	/* Initialize the new bracket. */
	result = NULL;
	if (sjme_error_is(error = sjme_nvm_instance_objectNewBracket(
		SJME_F_T(inFrame), SJME_NVM_STRUCT_BRACKET_SCRITCH_UI,
		subType, SJME_AS_JOBJECTP(&result))) || result == NULL)
		return sjme_error_default(error);

	/* Fill in the bracket details. */
	result->type = subType;
	sjme_atomic_s(sjme_pointer, &result->ref,
		sjme_weakUpR(sjme_jbracketScritchUi, uiCommon));
	
	/* The ScritchUI object refers to this bracket now as well. */
	uiCommon->frontEnd.base.data = SJME_F_S(inFrame);
	uiCommon->frontEnd.base.wrapper = sjme_weakUp(result);

	/* Success! */
	*outBracket = result;
	return SJME_ERROR_NONE;
}

static sjme_errorCode sjme_nvm_mle_scritchUiSetListener(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_scritchui scritchUi,
	sjme_attrInNotNull sjme_scritchui_uiComponent inComponent,
	sjme_attrInNotNull sjme_jobject javaListener,
	sjme_attrInNotNull sjme_scritchui_voidSetVoidListenerFunc setterFunc,
	sjme_attrInNotNull sjme_scritchui_voidListenerFunc callbackFunc,
	sjme_attrInValue sjme_nvm_task_commonClassId commonClassId)
{
	sjme_errorCode error;
	sjme_frontEndBindable frontEnd;
	sjme_jclass desireClass, implClass;
	
	if (inFrame == NULL || scritchUi == NULL || inComponent == NULL ||
		javaListener == NULL || setterFunc == NULL || callbackFunc == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* The listener needs to be an actual object. */
	if (!sjme_nvm_isAR(javaListener, 
			SJME_NVM_STRUCT_ANY_OBJECT_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Get listener class. */
	desireClass = sjme_nvm_task_commonClassR(SJME_F_T(inFrame),
		commonClassId);
	implClass = sjme_atomic_g(sjme_jclass, &javaListener->isClass);
	
	/* Not the correct listener class type? */
	if (sjme_error_is(error = sjme_nvm_vmClass_isAssignableFrom(
		SJME_F_T(inFrame),
		desireClass, implClass)))
	{
		if (error != SJME_ERROR_CLASS_CAST)
			return sjme_error_default(error);
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	}

	/* Setup frontend. */
	memset(&frontEnd, 0, sizeof(frontEnd));
	frontEnd.base.wrapper = sjme_weakUp(javaListener);

	/* Forward set call. */
	if (sjme_error_is(error = setterFunc(
		scritchUi, inComponent, callbackFunc, &frontEnd)))
		return sjme_error_mleCall(inFrame, error);
	
	/* Success! */
	return SJME_ERROR_NONE;
}

#pragma endregion(general)
#pragma region(choice)

#pragma region(choiceDelete)
SJME_NVM_MLE_FUNCTION_DECL(choiceDelete)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(choiceDelete)

#pragma region(choiceDeleteAll)
SJME_NVM_MLE_FUNCTION_DECL(choiceDeleteAll)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(choiceDeleteAll)

#pragma region(choiceGetSelectedIndex)
SJME_NVM_MLE_FUNCTION_DECL(choiceGetSelectedIndex)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(choiceGetSelectedIndex)

#pragma region(choiceInsert)
SJME_NVM_MLE_FUNCTION_DECL(choiceInsert)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(choiceInsert)

#pragma region(choiceLength)
SJME_NVM_MLE_FUNCTION_DECL(choiceLength)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(choiceLength)

#pragma region(choiceSetEnabled)
SJME_NVM_MLE_FUNCTION_DECL(choiceSetEnabled)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(choiceSetEnabled)

#pragma region(choiceSetImage)
SJME_NVM_MLE_FUNCTION_DECL(choiceSetImage)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(choiceSetImage)

#pragma region(choiceSetSelected)
SJME_NVM_MLE_FUNCTION_DECL(choiceSetSelected)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(choiceSetSelected)

#pragma region(choiceSetString)
SJME_NVM_MLE_FUNCTION_DECL(choiceSetString)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(choiceSetString)

#pragma endregion(choice)
#pragma region(component)

#pragma region(componentGetParent)
SJME_NVM_MLE_FUNCTION_DECL(componentGetParent)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(componentGetParent)

#pragma region(componentGetHeight)
SJME_NVM_MLE_FUNCTION_DECL(componentGetHeight)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(componentGetHeight)

#pragma region(componentRevalidate)
SJME_NVM_MLE_FUNCTION_DECL(componentRevalidate)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(componentRevalidate)

#pragma region(componentSetActivateListener)
SJME_NVM_MLE_FUNCTION_DECL(componentSetActivateListener)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(componentSetActivateListener)

#pragma region(componentSetSizeListener)
SJME_NVM_MLE_FUNCTION_DECL(componentSetSizeListener)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(componentSetSizeListener)

#pragma region(componentSetValueUpdateListener)
SJME_NVM_MLE_FUNCTION_DECL(componentSetValueUpdateListener)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(componentSetValueUpdateListener)

#pragma region(componentSetVisibleListener)
SJME_NVM_MLE_FUNCTION_DECL(componentSetVisibleListener)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(componentSetVisibleListener)

#pragma region(componentWidth)
SJME_NVM_MLE_FUNCTION_DECL(componentWidth)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(componentWidth)

#pragma endregion(component)
#pragma region(container)

#pragma region(containerAdd)
SJME_NVM_MLE_FUNCTION_DECL(containerAdd)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_jbracketScritchUi containerBracket, componentBracket;
	sjme_scritchui_uiComponent container, component;

	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();
	
	/* Check arguments. */
	containerBracket = (sjme_jbracketScritchUi)argV[1].v.l;
	componentBracket = (sjme_jbracketScritchUi)argV[2].v.l;
	if (!sjme_nvm_mle_scritchUiIsAR(scritchUi, containerBracket,
			SJME_SCRITCHUI_TYPE_CONTAINER) ||
		!sjme_nvm_mle_scritchUiIsAR(scritchUi, componentBracket,
			SJME_SCRITCHUI_TYPE_COMPONENT))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Recover actual items. */
	container = (sjme_scritchui_uiComponent)sjme_atomic_g(sjme_pointer,
		&containerBracket->ref);
	component = (sjme_scritchui_uiComponent)sjme_atomic_g(sjme_pointer,
		&componentBracket->ref);
	
	/* Forward call. */
	if (sjme_error_is(error = scritchUi->api->containerAdd(scritchUi,
		container, component)))
		return sjme_error_mleCall(inFrame, error);
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(containerAdd)

#pragma region(containerGetFrame)
SJME_NVM_MLE_FUNCTION_DECL(containerGetFrame)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_jbracketScritchUi containerBracket;
	sjme_scritchui_uiComponent container;
	sjme_jarray contentSize, frameBound, contentBound;
	sjme_scritchui_dim outContentSize;
	sjme_scritchui_rect outFrameBound, outContentBound;

	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();
	
	/* Check arguments. */
	containerBracket = (sjme_jbracketScritchUi)argV[1].v.l;
	contentSize = (sjme_jarray)argV[2].v.l;
	frameBound = (sjme_jarray)argV[3].v.l;
	contentBound = (sjme_jarray)argV[4].v.l;
	if (!sjme_nvm_mle_scritchUiIsAR(scritchUi, containerBracket,
			SJME_SCRITCHUI_TYPE_CONTAINER))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Any of these may be null. */
	/* contentSize is size 2 minimum. */
	if (contentSize != NULL)
		if (sjme_error_is(error = sjme_nvm_instance_arrayCheckI(contentSize, 
			SJME_JAVA_TYPE_ID_INTEGER, 0, 2)))
			return sjme_error_mleCall(inFrame, error);
	
	/* frameBound and contentBound are size 4 minimum. */
	if (frameBound != NULL)
		if (sjme_error_is(error = sjme_nvm_instance_arrayCheckI(frameBound, 
			SJME_JAVA_TYPE_ID_INTEGER, 0, 4)))
			return sjme_error_mleCall(inFrame, error);
	if (contentBound != NULL)
		if (sjme_error_is(error = sjme_nvm_instance_arrayCheckI(contentBound, 
			SJME_JAVA_TYPE_ID_INTEGER, 0, 4)))
			return sjme_error_mleCall(inFrame, error);
	
	/* Recover actual items. */
	container = (sjme_scritchui_uiComponent)sjme_atomic_g(sjme_pointer,
		&containerBracket->ref);
	
	/* Forward call. */
	/* Grab all the bounds, even if we do not care to actually get them. */
	memset(&outContentSize, 0, sizeof(outContentSize));
	memset(&outFrameBound, 0, sizeof(outFrameBound));
	memset(&outContentBound, 0, sizeof(outContentBound));
	if (sjme_error_is(error = scritchUi->api->containerGetFrame(scritchUi,
		container, &outContentSize, 
		&outFrameBound, &outContentBound)))
		return sjme_error_mleCall(inFrame, error);
	
	/* Content size? */
	if (contentSize != NULL)
	{
		contentSize->e.values.i[0] = outContentSize.width;
		contentSize->e.values.i[1] = outContentSize.height;
	}
	
	/* Frame bound? */
	if (frameBound != NULL)
	{
		frameBound->e.values.i[0] = outFrameBound.s.x;
		frameBound->e.values.i[1] = outFrameBound.s.y;
		frameBound->e.values.i[2] = outFrameBound.d.width;
		frameBound->e.values.i[3] = outFrameBound.d.height;
	}
	
	/* Content bound? */
	if (contentBound != NULL)
	{
		contentBound->e.values.i[0] = outContentBound.s.x;
		contentBound->e.values.i[1] = outContentBound.s.y;
		contentBound->e.values.i[2] = outContentBound.d.width;
		contentBound->e.values.i[3] = outContentBound.d.height;
	}
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(containerGetFrame)

#pragma region(containerRemoveAll)
SJME_NVM_MLE_FUNCTION_DECL(containerRemoveAll)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_jbracketScritchUi containerBracket;
	sjme_scritchui_uiComponent container;

	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();
	
	/* Check arguments. */
	containerBracket = (sjme_jbracketScritchUi)argV[1].v.l;
	if (!sjme_nvm_mle_scritchUiIsAR(scritchUi, containerBracket,
			SJME_SCRITCHUI_TYPE_CONTAINER))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Recover actual items. */
	container = (sjme_scritchui_uiComponent)sjme_atomic_g(sjme_pointer,
		&containerBracket->ref);
	
	/* Forward call. */
	if (sjme_error_is(error = scritchUi->api->containerRemoveAll(scritchUi,
		container)))
		return sjme_error_mleCall(inFrame, error);
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(containerRemoveAll)

#pragma region(containerSetBounds)
SJME_NVM_MLE_FUNCTION_DECL(containerSetBounds)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_jbracketScritchUi containerBracket, componentBracket;
	sjme_scritchui_uiComponent container, component;
	sjme_jint x, y, width, height;

	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();
	
	/* Check arguments. */
	containerBracket = (sjme_jbracketScritchUi)argV[1].v.l;
	componentBracket = (sjme_jbracketScritchUi)argV[2].v.l;
	x = argV[3].v.i;
	y = argV[4].v.i;
	width = argV[5].v.i;
	height = argV[6].v.i;
	if (!sjme_nvm_mle_scritchUiIsAR(scritchUi, containerBracket,
			SJME_SCRITCHUI_TYPE_CONTAINER) ||
		!sjme_nvm_mle_scritchUiIsAR(scritchUi, componentBracket,
			SJME_SCRITCHUI_TYPE_COMPONENT))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Recover actual items. */
	container = (sjme_scritchui_uiComponent)sjme_atomic_g(sjme_pointer,
		&containerBracket->ref);
	component = (sjme_scritchui_uiComponent)sjme_atomic_g(sjme_pointer,
		&componentBracket->ref);
	
	/* Forward call. */
	if (sjme_error_is(error = scritchUi->api->containerSetBounds(scritchUi,
		container, component, x, y, width, height)))
		return sjme_error_mleCall(inFrame, error);
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(containerSetBounds)

#pragma endregion(container)
#pragma region(environment)

#pragma region(builtinFonts)
SJME_NVM_MLE_FUNCTION_DECL(builtinFonts)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(builtinFonts)

#pragma region(fontByFace)
SJME_NVM_MLE_FUNCTION_DECL(fontByFace)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(fontByFace)

#pragma region(fontDerive)
SJME_NVM_MLE_FUNCTION_DECL(fontDerive)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(fontDerive)

#pragma region(isInhibitingSleep)
SJME_NVM_MLE_FUNCTION_DECL(isInhibitingSleep)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(isInhibitingSleep)

#pragma region(lookAndFeel)
SJME_NVM_MLE_FUNCTION_DECL(lookAndFeel)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(lookAndFeel)

#pragma region(screens)
SJME_NVM_MLE_FUNCTION_DECL(screens)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(screens)

#pragma region(setInhibitSleep)
SJME_NVM_MLE_FUNCTION_DECL(setInhibitSleep)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(setInhibitSleep)

#pragma region(windowManagerType)
SJME_NVM_MLE_FUNCTION_DECL(windowManagerType)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(windowManagerType)

#pragma endregion(environment)
#pragma region(label)

#pragma region(labelSetString)
SJME_NVM_MLE_FUNCTION_DECL(labelSetString)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_jbracketScritchUi labelBracket;
	sjme_scritchui_uiCommon label;
	sjme_jstring string;
	sjme_charSeq seq;

	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();
	
	/* Check arguments. */
	labelBracket = (sjme_jbracketScritchUi)argV[1].v.l;
	string = (sjme_jstring)argV[2].v.l;
	if (!sjme_nvm_mle_scritchUiIsAR(scritchUi, labelBracket,
			SJME_SCRITCHUI_TYPE_LABEL))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* The passed string may be null. */
	if (string != NULL &&
		!sjme_nvm_isAR(string, SJME_NVM_STRUCT_STRING_INSTANCE))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Recover actual items. */
	label = (sjme_scritchui_uiCommon)sjme_atomic_g(sjme_pointer,
		&labelBracket->ref);
	
	/* Has the sequence ever been initialized? */
	seq = NULL;
	if (string != NULL)
	{
		seq = sjme_atomic_g(sjme_charSeq, &string->seq);
		if (seq == NULL)
			return SJME_ERROR_MLE_CALL;
	}

	/* Forward call. */
	if (sjme_error_is(error = scritchUi->api->labelSetString(scritchUi,
		label, (string == NULL ? NULL : sjme_charSeq_tempUtf(seq)))))
		return sjme_error_mleCall(inFrame, error);
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(labelSetString)

#pragma endregion(label)
#pragma region(laf)

#pragma region(lafFont)
SJME_NVM_MLE_FUNCTION_DECL(lafFont)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(lafFont)

#pragma region(lafElementColor)
SJME_NVM_MLE_FUNCTION_DECL(lafElementColor)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(lafElementColor)

#pragma region(lafFocusBorderStyle)
SJME_NVM_MLE_FUNCTION_DECL(lafFocusBorderStyle)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(lafFocusBorderStyle)

#pragma region(lafImageSize)
SJME_NVM_MLE_FUNCTION_DECL(lafImageSize)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(lafImageSize)

#pragma region(lafPlatformFlags)
SJME_NVM_MLE_FUNCTION_DECL(lafPlatformFlags)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(lafPlatformFlags)

#pragma endregion(laf)
#pragma region(list)

#pragma region(listNew)
SJME_NVM_MLE_FUNCTION_DECL(listNew)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_scritchui_uiList ui;
	sjme_jbracketScritchUi bracket;
	sjme_scritchui_choiceType choiceType;

	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();
	
	choiceType = argV[1].v.i;
	if (choiceType < 0 || choiceType >= SJME_SCRITCHUI_NUM_CHOICE_TYPES)
		return sjme_error_mleCall(inFrame, SJME_ERROR_INVALID_ARGUMENT);

	/* Create new panel. */
	ui = NULL;
	if (sjme_error_is(error = scritchUi->api->listNew(scritchUi,
		&ui, choiceType)) || ui == NULL)
	{
		error = sjme_error_mleCall(inFrame, error);
		goto fail_scritchNew;
	}

	/* Create wrapper object. */
	bracket = NULL;
	if (sjme_error_is(sjme_nvm_mle_scritchUiNew(inFrame, scritchUi,
		SJME_SUI_CAST_COMMON(ui), SJME_SCRITCHUI_TYPE_LIST,
		&bracket)))
	{
		error = sjme_error_mleCall(inFrame, error);
		goto fail_bracketNew;
	}

	/* Return the created object. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)bracket;
	return SJME_ERROR_NONE;

fail_bracketNew:
	if (bracket != NULL)
		sjme_closeable_close(SJME_AS_CLOSEABLE(bracket));
fail_scritchNew:
	if (ui != NULL)
		sjme_closeable_close(SJME_AS_CLOSEABLE(ui));
	return sjme_error_default(error);
}
#pragma endregion(listNew)

#pragma endregion(list)
#pragma region(loop)

static sjme_thread_result sjme_attrThreadCall
	sjme_nvm_mle_scritchUiLoopExecute(
	sjme_attrInNotNull sjme_thread_parameter anything)
{
	sjme_errorCode error;
	sjme_jobject runnable;
	sjme_nvm nvmState;
	sjme_nvm_task nvmTask;
	sjme_nvm_thread uiThread;
	sjme_jvalueTyped argV[2];

	runnable = (sjme_jobject)anything;
	if (runnable == NULL)
		return SJME_THREAD_RESULT(SJME_ERROR_NULL_ARGUMENTS);

	/* Recover phantom state and task. */
	nvmState = sjme_atomic_g(sjme_nvm, &runnable->common.phantomState);
	nvmTask = sjme_atomic_g(sjme_nvm_task, &runnable->phantomTask);
	if (!sjme_nvm_isAR(nvmState, SJME_NVM_STRUCT_STATE) ||
		!sjme_nvm_isAR(nvmTask, SJME_NVM_STRUCT_TASK))
	{
		error = SJME_ERROR_ILLEGAL_STATE;
		goto fail_recover;
	}

	/* Recover the callback thread. */
	uiThread = sjme_atomic_g(sjme_nvm_thread,
		&nvmTask->globals.scritchUiThread);
	if (!sjme_nvm_isAR(uiThread, SJME_NVM_STRUCT_THREAD_INSTANCE))
	{
		error = SJME_ERROR_OBJECT_GONE;
		goto fail_recover;
	}

	/* Setup arguments. */
	memset(&argV, 0, sizeof(argV));
	argV[0].t = SJME_JAVA_TYPE_ID_OBJECT;
	argV[0].v.l = runnable;
	
	/* Explicit enter and execute. */
	if (sjme_error_is(error = sjme_nvm_task_explicitEnterCC(
		uiThread,
		SJME_NVM_COMMON_RUNNABLE,
		SJME_NVM_CLASS_MEMBER_INSTANCE,
		"run", "()V",
		NULL, 1, argV)))
		goto fail_explicit;
	
	/* This was counted up before being passed here, so cleanup. */
	if (runnable != NULL)
		sjme_nvm_instance_countDown(runnable);

	/* Success! */
	return SJME_THREAD_RESULT(SJME_ERROR_NONE);
	
fail_explicit:
fail_recover:
	/* This was counted up before being passed here, so cleanup. */
	if (runnable != NULL)
		sjme_nvm_instance_countDown(runnable);

	return SJME_THREAD_RESULT(sjme_error_default(error));
}

static sjme_errorCode sjme_nvm_mle_scritchUiLoopExecuteDispatch(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_jvalueTyped* argV,
	sjme_attrInNotNull sjme_scritchui scritchUi,
	sjme_attrInNotNull sjme_scritchui_loopExecuteFunc execFunc)
{
	sjme_errorCode error;
	sjme_jobject runnable;
	
	if (inFrame == NULL || argV == NULL || scritchUi == NULL ||
		execFunc == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

	runnable = argV[1].v.l;
	if (sjme_nvm_mle_selfInterface == NULL || runnable == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Not a runnable? */
	if (sjme_error_is(error = sjme_nvm_vmClass_isAssignableFrom(
		SJME_F_T(inFrame),
		sjme_nvm_task_commonClassR(SJME_F_T(inFrame),
			SJME_NVM_COMMON_RUNNABLE),
		sjme_atomic_g(sjme_jclass, &runnable->isClass))))
	{
		if (error != SJME_ERROR_CLASS_CAST)
			return sjme_error_default(error);
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	}

	/* Send it forward for execution, it does need to be counted so */
	/* it does not get GCed between callbacks. */
	if (sjme_error_is(error = execFunc(
		scritchUi, sjme_nvm_mle_scritchUiLoopExecute,
		sjme_weakUpR(sjme_jobject, runnable))))
		return sjme_error_mleCall(inFrame, error);

	/* Success! */
	return SJME_ERROR_NONE;
}

#pragma region(inLoop)
SJME_NVM_MLE_FUNCTION_DECL(inLoop)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(inLoop)

#pragma region(iterate)
SJME_NVM_MLE_FUNCTION_DECL(iterate)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(iterate)

#pragma region(loopExecute)
SJME_NVM_MLE_FUNCTION_DECL(loopExecute)
{
	sjme_scritchui scritchUi;
	
	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();
	
	/* Forward to general dispatch. */
	return sjme_nvm_mle_scritchUiLoopExecuteDispatch(inFrame, argV,
		scritchUi, scritchUi->api->loopExecute);
}
#pragma endregion(loopExecute)

#pragma region(loopExecuteLater)
SJME_NVM_MLE_FUNCTION_DECL(loopExecuteLater)
{
	sjme_scritchui scritchUi;
	
	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();
	
	/* Forward to general dispatch. */
	return sjme_nvm_mle_scritchUiLoopExecuteDispatch(inFrame, argV,
		scritchUi, scritchUi->api->loopExecuteLater);
}
#pragma endregion(loopExecuteLater)

#pragma region(loopExecuteWait)
SJME_NVM_MLE_FUNCTION_DECL(loopExecuteWait)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(loopExecuteWait)

#pragma endregion(loop)
#pragma region(menu)

#pragma region(menuBarNew)
SJME_NVM_MLE_FUNCTION_DECL(menuBarNew)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_scritchui_uiMenuBar ui;
	sjme_jbracketScritchUi bracket;

	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();

	/* Create new panel. */
	ui = NULL;
	if (sjme_error_is(error = scritchUi->api->menuBarNew(scritchUi,
		&ui)) || ui == NULL)
	{
		error = sjme_error_mleCall(inFrame, error);
		goto fail_scritchNew;
	}

	/* Create wrapper object. */
	bracket = NULL;
	if (sjme_error_is(sjme_nvm_mle_scritchUiNew(inFrame, scritchUi,
		SJME_SUI_CAST_COMMON(ui), SJME_SCRITCHUI_TYPE_MENU_BAR,
		&bracket)))
	{
		error = sjme_error_mleCall(inFrame, error);
		goto fail_bracketNew;
	}

	/* Return the created object. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)bracket;
	return SJME_ERROR_NONE;

fail_bracketNew:
	if (bracket != NULL)
		sjme_closeable_close(SJME_AS_CLOSEABLE(bracket));
fail_scritchNew:
	if (ui != NULL)
		sjme_closeable_close(SJME_AS_CLOSEABLE(ui));
	return sjme_error_default(error);
}
#pragma endregion(menuBarNew)

#pragma region(menuInsert)
SJME_NVM_MLE_FUNCTION_DECL(menuInsert)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_jbracketScritchUi intoBracket;
	sjme_jbracketScritchUi itemBracket;
	sjme_scritchui_uiMenuKind into, item;
	sjme_jint at;
	
	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();
	
	/* Check arguments. */
	intoBracket = (sjme_jbracketScritchUi)argV[1].v.l;
	at = argV[2].v.i;
	itemBracket = (sjme_jbracketScritchUi)argV[3].v.l;
	if (!sjme_nvm_mle_scritchUiIsAR(scritchUi, intoBracket,
			SJME_SCRITCHUI_TYPE_MENU_HAS_CHILDREN) ||
		!sjme_nvm_mle_scritchUiIsAR(scritchUi, itemBracket,
			SJME_SCRITCHUI_TYPE_MENU_HAS_PARENT))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Recover actual items. */
	into = (sjme_scritchui_uiMenuKind)sjme_atomic_g(sjme_pointer, 
		&intoBracket->ref);
	item = (sjme_scritchui_uiMenuKind)sjme_atomic_g(sjme_pointer,
		&itemBracket->ref);
	
	/* Forward call. */
	if (sjme_error_is(error = scritchUi->api->menuInsert(scritchUi,
		into, at, item)))
		return sjme_error_mleCall(inFrame, error);
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(menuInsert)

#pragma region(menuItemNew)
SJME_NVM_MLE_FUNCTION_DECL(menuItemNew)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_scritchui_uiMenuItem ui;
	sjme_jbracketScritchUi bracket;

	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();

	/* Create new panel. */
	ui = NULL;
	if (sjme_error_is(error = scritchUi->api->menuItemNew(scritchUi,
		&ui)) || ui == NULL)
	{
		error = sjme_error_mleCall(inFrame, error);
		goto fail_scritchNew;
	}

	/* Create wrapper object. */
	bracket = NULL;
	if (sjme_error_is(sjme_nvm_mle_scritchUiNew(inFrame, scritchUi,
		SJME_SUI_CAST_COMMON(ui), SJME_SCRITCHUI_TYPE_MENU_ITEM,
		&bracket)))
	{
		error = sjme_error_mleCall(inFrame, error);
		goto fail_bracketNew;
	}

	/* Return the created object. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)bracket;
	return SJME_ERROR_NONE;

fail_bracketNew:
	if (bracket != NULL)
		sjme_closeable_close(SJME_AS_CLOSEABLE(bracket));
fail_scritchNew:
	if (ui != NULL)
		sjme_closeable_close(SJME_AS_CLOSEABLE(ui));
	return sjme_error_default(error);
}
#pragma endregion(menuItemNew)

#pragma region(menuItemSetKey)
SJME_NVM_MLE_FUNCTION_DECL(menuItemSetKey)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_jbracketScritchUi itemBracket;
	sjme_scritchui_uiMenuItem item;
	sjme_jint key, modifier;
	
	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();
	
	/* Check arguments. */
	itemBracket = (sjme_jbracketScritchUi)argV[1].v.l;
	key = argV[2].v.i;
	modifier = argV[3].v.i;
	if (!sjme_nvm_mle_scritchUiIsAR(scritchUi, itemBracket,
			SJME_SCRITCHUI_TYPE_MENU_ITEM))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Recover actual items. */
	item = (sjme_scritchui_uiMenuItem)sjme_atomic_g(sjme_pointer,
		&itemBracket->ref);
	
	/* Forward call. */
	if (sjme_error_is(error = scritchUi->api->menuItemSetKey(scritchUi,
		item, key, modifier)))
		return sjme_error_mleCall(inFrame, error);
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(menuItemSetKey)

#pragma region(menuNew)
SJME_NVM_MLE_FUNCTION_DECL(menuNew)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_scritchui_uiMenu ui;
	sjme_jbracketScritchUi bracket;

	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();

	/* Create new panel. */
	ui = NULL;
	if (sjme_error_is(error = scritchUi->api->menuNew(scritchUi,
		&ui)) || ui == NULL)
	{
		error = sjme_error_mleCall(inFrame, error);
		goto fail_scritchNew;
	}

	/* Create wrapper object. */
	bracket = NULL;
	if (sjme_error_is(sjme_nvm_mle_scritchUiNew(inFrame, scritchUi,
		SJME_SUI_CAST_COMMON(ui), SJME_SCRITCHUI_TYPE_MENU,
		&bracket)))
	{
		error = sjme_error_mleCall(inFrame, error);
		goto fail_bracketNew;
	}

	/* Return the created object. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)bracket;
	return SJME_ERROR_NONE;

fail_bracketNew:
	if (bracket != NULL)
		sjme_closeable_close(SJME_AS_CLOSEABLE(bracket));
fail_scritchNew:
	if (ui != NULL)
		sjme_closeable_close(SJME_AS_CLOSEABLE(ui));
	return sjme_error_default(error);
}
#pragma endregion(menuNew)

#pragma region(menuRemoveAll)
SJME_NVM_MLE_FUNCTION_DECL(menuRemoveAll)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_jbracketScritchUi fromMenuBracket;
	sjme_scritchui_uiMenuKind fromMenu;

	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();
	
	/* Check arguments. */
	fromMenuBracket = (sjme_jbracketScritchUi)argV[1].v.l;
	if (!sjme_nvm_mle_scritchUiIsAR(scritchUi, fromMenuBracket,
			SJME_SCRITCHUI_TYPE_MENU_KIND))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Recover actual items. */
	fromMenu = (sjme_scritchui_uiMenuKind)sjme_atomic_g(sjme_pointer,
		&fromMenuBracket->ref);

	/* Forward call. */
	if (sjme_error_is(error = scritchUi->api->menuRemoveAll(scritchUi,
		fromMenu)))
		return sjme_error_mleCall(inFrame, error);
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(menuRemoveAll)

#pragma endregion(menu)
#pragma region(paintable)

#pragma region(componentRepaint)
SJME_NVM_MLE_FUNCTION_DECL(componentRepaint)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(componentRepaint)

#pragma region(componentSetPaintListener)
SJME_NVM_MLE_FUNCTION_DECL(componentSetPaintListener)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(componentSetPaintListener)

#pragma endregion(paintable)
#pragma region(panel)

#pragma region(panelNew)
SJME_NVM_MLE_FUNCTION_DECL(panelNew)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_scritchui_uiPanel ui;
	sjme_jbracketScritchUi bracket;

	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();

	/* Create new panel. */
	ui = NULL;
	if (sjme_error_is(error = scritchUi->api->panelNew(scritchUi,
		&ui)) || ui == NULL)
	{
		error = sjme_error_mleCall(inFrame, error);
		goto fail_scritchNew;
	}

	/* Create wrapper object. */
	bracket = NULL;
	if (sjme_error_is(sjme_nvm_mle_scritchUiNew(inFrame, scritchUi,
		SJME_SUI_CAST_COMMON(ui), SJME_SCRITCHUI_TYPE_PANEL,
		&bracket)))
	{
		error = sjme_error_mleCall(inFrame, error);
		goto fail_bracketNew;
	}

	/* Return the created object. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)bracket;
	return SJME_ERROR_NONE;

fail_bracketNew:
	if (bracket != NULL)
		sjme_closeable_close(SJME_AS_CLOSEABLE(bracket));
fail_scritchNew:
	if (ui != NULL)
		sjme_closeable_close(SJME_AS_CLOSEABLE(ui));
	return sjme_error_default(error);
}
#pragma endregion(panelNew)

#pragma endregion(panel)
#pragma region(screen)

#pragma region(screenDpi)
SJME_NVM_MLE_FUNCTION_DECL(screenDpi)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(screenDpi)

#pragma region(screenGetBounds)
SJME_NVM_MLE_FUNCTION_DECL(screenGetBounds)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(screenGetBounds)

#pragma region(screenIsBuiltIn)
SJME_NVM_MLE_FUNCTION_DECL(screenIsBuiltIn)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(screenIsBuiltIn)

#pragma region(screenIsPortrait)
SJME_NVM_MLE_FUNCTION_DECL(screenIsPortrait)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(screenIsPortrait)

#pragma region(screenId)
SJME_NVM_MLE_FUNCTION_DECL(screenId)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(screenId)

#pragma endregion(screen)
#pragma region(scrollPanel)

#pragma region(scrollPanelNew)
SJME_NVM_MLE_FUNCTION_DECL(scrollPanelNew)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_scritchui_uiScrollPanel ui;
	sjme_jbracketScritchUi bracket;

	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();

	/* Create new panel. */
	ui = NULL;
	if (sjme_error_is(error = scritchUi->api->scrollPanelNew(scritchUi,
		&ui)) || ui == NULL)
	{
		error = sjme_error_mleCall(inFrame, error);
		goto fail_scritchNew;
	}

	/* Create wrapper object. */
	bracket = NULL;
	if (sjme_error_is(sjme_nvm_mle_scritchUiNew(inFrame, scritchUi,
		SJME_SUI_CAST_COMMON(ui), SJME_SCRITCHUI_TYPE_SCROLL_PANEL,
		&bracket)))
	{
		error = sjme_error_mleCall(inFrame, error);
		goto fail_bracketNew;
	}

	/* Return the created object. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)bracket;
	return SJME_ERROR_NONE;

fail_bracketNew:
	if (bracket != NULL)
		sjme_closeable_close(SJME_AS_CLOSEABLE(bracket));
fail_scritchNew:
	if (ui != NULL)
		sjme_closeable_close(SJME_AS_CLOSEABLE(ui));
	return sjme_error_default(error);
}
#pragma endregion(scrollPanelNew)

#pragma endregion(scrollPanel)
#pragma region(view)

static sjme_errorCode sjme_nvm_mle_scritchUiSizeSuggestWrapper(
	sjme_attrInNotNull sjme_scritchui inState,
	sjme_attrInNotNull sjme_scritchui_uiComponent inView,
	sjme_attrInNullable sjme_scritchui_uiComponent subComponent,
	sjme_attrInNotNull const sjme_scritchui_dim* subDim)
{
#define NUM_ARGS 5
	sjme_errorCode error;
	sjme_jvalueTyped argV[NUM_ARGS];
	sjme_scritchui_uiView view;
	
	if (inState == NULL || inView == NULL || subDim == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Obtain view. */
	view = NULL;
	if (sjme_error_is(error = inState->intern->getView(inState,
		inView, &view)) || view == NULL)
		return sjme_error_default(error);
	
	/* Fill arguments. */
	memset(argV, 0, sizeof(argV));
	argV[1].t = SJME_JAVA_TYPE_ID_OBJECT;
	argV[1].v.l = sjme_nvm_mle_scritchUiObject(inView);
	argV[2].t = SJME_JAVA_TYPE_ID_OBJECT;
	argV[2].v.l = (subComponent == NULL ? NULL :
		sjme_nvm_mle_scritchUiObject(subComponent));
	argV[3].t = SJME_JAVA_TYPE_ID_INTEGER;
	argV[3].v.i = subDim->width;
	argV[4].t = SJME_JAVA_TYPE_ID_INTEGER;
	argV[4].v.i = subDim->height;
	
	/* Invoke the Java handler. */
	if (sjme_error_is(error = sjme_nvm_mle_scritchUiExplicit(
		inState, 
		(sjme_scritchui_listener_void*)&SJME_SCRITCHUI_LISTENER_USER(
			view, sizeSuggest),
		SJME_NVM_COMMON_SCRITCH_UI_TYPE_SIZE_SUGGEST_LISTENER,
		"sizeSuggest", 
		SJME_MD(SJME_MD_V,
			SJME_MD_SCRITCH_UI_BRACKET(View)
			SJME_MD_SCRITCH_UI_BRACKET(Component)
			SJME_MD_I
			SJME_MD_I),
		NULL, NUM_ARGS, argV)))
		return sjme_error_default(error);
		
	/* Success! */
	return SJME_ERROR_NONE;
#undef NUM_ARGS
}

static sjme_errorCode sjme_nvm_mle_scritchUiViewWrapper(
	sjme_attrInNotNull sjme_scritchui inState,
	sjme_attrInNotNull sjme_scritchui_uiComponent inComponent,
	sjme_attrInNotNull const sjme_scritchui_rect* inViewRect)
{
#define NUM_ARGS 6
	sjme_errorCode error;
	sjme_jvalueTyped argV[NUM_ARGS];
	sjme_scritchui_uiView view;
	
	if (inState == NULL || inComponent == NULL || inViewRect == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Obtain view. */
	view = NULL;
	if (sjme_error_is(error = inState->intern->getView(inState,
		inComponent, &view)) || view == NULL)
		return sjme_error_default(error);
	
	/* Fill arguments. */
	memset(argV, 0, sizeof(argV));
	argV[1].t = SJME_JAVA_TYPE_ID_OBJECT;
	argV[1].v.l = sjme_nvm_mle_scritchUiObject(inComponent);
	argV[2].t = SJME_JAVA_TYPE_ID_INTEGER;
	argV[2].v.i = inViewRect->s.x;
	argV[3].t = SJME_JAVA_TYPE_ID_INTEGER;
	argV[3].v.i = inViewRect->s.y;
	argV[4].t = SJME_JAVA_TYPE_ID_INTEGER;
	argV[4].v.i = inViewRect->d.width;
	argV[5].t = SJME_JAVA_TYPE_ID_INTEGER;
	argV[5].v.i = inViewRect->d.height;
	
	/* Invoke the Java handler. */
	if (sjme_error_is(error = sjme_nvm_mle_scritchUiExplicit(
		inState, 
		(sjme_scritchui_listener_void*)&SJME_SCRITCHUI_LISTENER_USER(
			view, view),
		SJME_NVM_COMMON_SCRITCH_UI_TYPE_VIEW_LISTENER,
		"viewRect", 
		SJME_MD(SJME_MD_V,
			SJME_MD_SCRITCH_UI_BRACKET(View)
			SJME_MD_I
			SJME_MD_I
			SJME_MD_I
			SJME_MD_I),
		NULL, NUM_ARGS, argV)))
		return sjme_error_default(error);
		
	/* Success! */
	return SJME_ERROR_NONE;
#undef NUM_ARGS
}

#pragma region(viewGetView)
SJME_NVM_MLE_FUNCTION_DECL(viewGetView)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_jbracketScritchUi viewBracket;
	sjme_scritchui_uiComponent view;
	sjme_jarray rect;
	sjme_scritchui_rect outRect;

	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);
	
	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();
	
	/* Check arguments. */
	viewBracket = (sjme_jbracketScritchUi)argV[1].v.l;
	rect = (sjme_jarray)argV[2].v.l;
	if (!sjme_nvm_mle_scritchUiIsAR(scritchUi, viewBracket,
			SJME_SCRITCHUI_TYPE_VIEW))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* The output array must be at least size 4. */
	if (sjme_error_is(error = sjme_nvm_instance_arrayCheckI(rect, 
		SJME_JAVA_TYPE_ID_INTEGER, 0, 4)))
		return sjme_error_mleCall(inFrame, error);
	
	/* Recover actual items. */
	view = (sjme_scritchui_uiComponent)sjme_atomic_g(sjme_pointer,
		&viewBracket->ref);
	
	/* Forward call. */
	/* Grab all the bounds, even if we do not care to actually get them. */
	memset(&outRect, 0, sizeof(outRect));
	if (sjme_error_is(error = scritchUi->api->viewGetView(scritchUi,
		view, &outRect)))
		return sjme_error_mleCall(inFrame, error);
	
	/* Copy values */
	rect->e.values.i[0] = outRect.s.x;
	rect->e.values.i[1] = outRect.s.y;
	rect->e.values.i[2] = outRect.d.width;
	rect->e.values.i[3] = outRect.d.height;
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(viewGetView)

#pragma region(viewSetArea)
SJME_NVM_MLE_FUNCTION_DECL(viewSetArea)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_jbracketScritchUi viewBracket;
	sjme_scritchui_uiComponent view;
	sjme_scritchui_dim area;

	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();
	
	/* Init. */
	memset(&area, 0, sizeof(area));
	
	/* Check arguments. */
	viewBracket = (sjme_jbracketScritchUi)argV[1].v.l;
	area.width = argV[2].v.i;
	area.height = argV[3].v.i;
	if (!sjme_nvm_mle_scritchUiIsAR(scritchUi, viewBracket,
			SJME_SCRITCHUI_TYPE_VIEW))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Recover actual items. */
	view = (sjme_scritchui_uiComponent)sjme_atomic_g(sjme_pointer,
		&viewBracket->ref);

	/* Forward call. */
	if (sjme_error_is(error = scritchUi->api->viewSetArea(scritchUi,
		view, &area)))
		return sjme_error_mleCall(inFrame, error);
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(viewSetArea)

#pragma region(viewSetView)
SJME_NVM_MLE_FUNCTION_DECL(viewSetView)
{
	sjme_errorCode error;
	sjme_scritchui scritchUi;
	sjme_jbracketScritchUi viewBracket;
	sjme_scritchui_uiComponent view;
	sjme_scritchui_point position;

	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);

	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();
	
	/* Init. */
	memset(&position, 0, sizeof(position));
	
	/* Check arguments. */
	viewBracket = (sjme_jbracketScritchUi)argV[1].v.l;
	position.x = argV[2].v.i;
	position.y = argV[3].v.i;
	if (!sjme_nvm_mle_scritchUiIsAR(scritchUi, viewBracket,
			SJME_SCRITCHUI_TYPE_VIEW))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Recover actual items. */
	view = (sjme_scritchui_uiComponent)sjme_atomic_g(sjme_pointer,
		&viewBracket->ref);

	/* Forward call. */
	if (sjme_error_is(error = scritchUi->api->viewSetView(scritchUi,
		view, &position)))
		return sjme_error_mleCall(inFrame, error);
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(viewSetView)

#pragma region(viewSetSizeSuggestListener)
SJME_NVM_MLE_FUNCTION_DECL(viewSetSizeSuggestListener)
{
	sjme_scritchui scritchUi;
	sjme_jbracketScritchUi viewBracket;
	sjme_scritchui_uiComponent view;
	sjme_jobject javaListener;
	
	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);
	
	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();
	
	/* Check arguments. */
	viewBracket = (sjme_jbracketScritchUi)argV[1].v.l;
	javaListener = argV[2].v.l;
	if (!sjme_nvm_mle_scritchUiIsAR(scritchUi, viewBracket,
			SJME_SCRITCHUI_TYPE_VIEW))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Recover actual items. */
	view = (sjme_scritchui_uiComponent)sjme_atomic_g(sjme_pointer,
		&viewBracket->ref);
	
	/* Forward listener call. */
	return sjme_nvm_mle_scritchUiSetListener(inFrame,
		scritchUi, view, javaListener,
		(sjme_scritchui_voidSetVoidListenerFunc)
			scritchUi->api->viewSetSizeSuggestListener,
		(sjme_scritchui_voidListenerFunc)
			sjme_nvm_mle_scritchUiSizeSuggestWrapper,
		SJME_NVM_COMMON_SCRITCH_UI_TYPE_SIZE_SUGGEST_LISTENER);
}
#pragma endregion(viewSetSizeSuggestListener)

#pragma region(viewSetViewListener)
SJME_NVM_MLE_FUNCTION_DECL(viewSetViewListener)
{
	sjme_scritchui scritchUi;
	sjme_jbracketScritchUi viewBracket;
	sjme_scritchui_uiComponent view;
	sjme_jobject javaListener;
	
	if (sjme_nvm_mle_selfInterface == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_NULL_ARGUMENTS);
	
	/* Recover ScritchUI instance. */
	sjme_nvm_mle_recoverInterface();
	
	/* Check arguments. */
	viewBracket = (sjme_jbracketScritchUi)argV[1].v.l;
	javaListener = argV[2].v.l;
	if (!sjme_nvm_mle_scritchUiIsAR(scritchUi, viewBracket,
			SJME_SCRITCHUI_TYPE_VIEW))
		return sjme_error_mleCall(inFrame, SJME_ERROR_CLASS_CAST);
	
	/* Recover actual items. */
	view = (sjme_scritchui_uiComponent)sjme_atomic_g(sjme_pointer,
		&viewBracket->ref);
	
	/* Forward listener call. */
	return sjme_nvm_mle_scritchUiSetListener(inFrame,
		scritchUi, view, javaListener,
		(sjme_scritchui_voidSetVoidListenerFunc)
			scritchUi->api->viewSetViewListener,
		(sjme_scritchui_voidListenerFunc)
			sjme_nvm_mle_scritchUiViewWrapper,
		SJME_NVM_COMMON_SCRITCH_UI_TYPE_VIEW_LISTENER);
}
#pragma endregion(viewSetViewListener)

#pragma endregion(view)
#pragma region(window)

#pragma region(windowCallAttention)
SJME_NVM_MLE_FUNCTION_DECL(windowCallAttention)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(windowCallAttention)

#pragma region(windowContentMinimumSize)
SJME_NVM_MLE_FUNCTION_DECL(windowContentMinimumSize)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(windowContentMinimumSize)

#pragma region(windowHasFocus)
SJME_NVM_MLE_FUNCTION_DECL(windowHasFocus)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(windowHasFocus)

#pragma region(windowIsVisible)
SJME_NVM_MLE_FUNCTION_DECL(windowIsVisible)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(windowIsVisible)

#pragma region(windowInputTypes)
SJME_NVM_MLE_FUNCTION_DECL(windowInputTypes)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(windowInputTypes)

#pragma region(windowNew)
SJME_NVM_MLE_FUNCTION_DECL(windowNew)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(windowNew)

#pragma region(windowSetCloseListener)
SJME_NVM_MLE_FUNCTION_DECL(windowSetCloseListener)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(windowSetCloseListener)

#pragma region(windowSetFlags)
SJME_NVM_MLE_FUNCTION_DECL(windowSetFlags)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(windowSetFlags)

#pragma region(windowSetMenuBar)
SJME_NVM_MLE_FUNCTION_DECL(windowSetMenuBar)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(windowSetMenuBar)

#pragma region(windowSetMenuItemActivateListener)
SJME_NVM_MLE_FUNCTION_DECL(windowSetMenuItemActivateListener)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(windowSetMenuItemActivateListener)

#pragma region(windowSetState)
SJME_NVM_MLE_FUNCTION_DECL(windowSetState)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(windowSetState)

#pragma region(windowSetVisible)
SJME_NVM_MLE_FUNCTION_DECL(windowSetVisible)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(windowSetVisible)

#pragma endregion(window)
#pragma region(proxyHandler)

/** The base argument type. */
#define SJME_MP_BASE_ARG SJME_MP_L

SJME_NVM_MLE_SHELF_DECLARE(ScritchUiProxy) =
{
	/* Self returning interfaces. */
	SJME_NVM_MLE_SCRITCH_UI_DEFINE_THIS(choice,
		SJME_MD_SCRITCH_UI_INTERFACE(Choice)),
	SJME_NVM_MLE_SCRITCH_UI_DEFINE_THIS(component,
		SJME_MD_SCRITCH_UI_INTERFACE(Component)),
	SJME_NVM_MLE_SCRITCH_UI_DEFINE_THIS(container,
		SJME_MD_SCRITCH_UI_INTERFACE(Container)),
	SJME_NVM_MLE_SCRITCH_UI_DEFINE_THIS(environment,
		SJME_MD_SCRITCH_UI_INTERFACE(Environment)),
	SJME_NVM_MLE_SCRITCH_UI_DEFINE_THIS(eventLoop,
		SJME_MD_SCRITCH_UI_INTERFACE(EventLoop)),
	SJME_NVM_MLE_SCRITCH_UI_DEFINE_THIS(label,
		SJME_MD_SCRITCH_UI_INTERFACE(Label)),
	SJME_NVM_MLE_SCRITCH_UI_DEFINE_THIS(list,
		SJME_MD_SCRITCH_UI_INTERFACE(List)),
	SJME_NVM_MLE_SCRITCH_UI_DEFINE_THIS(menu,
		SJME_MD_SCRITCH_UI_INTERFACE(Menu)),
	SJME_NVM_MLE_SCRITCH_UI_DEFINE_THIS(paintable,
		SJME_MD_SCRITCH_UI_INTERFACE(Paintable)),
	SJME_NVM_MLE_SCRITCH_UI_DEFINE_THIS(panel,
		SJME_MD_SCRITCH_UI_INTERFACE(Panel)),
	SJME_NVM_MLE_SCRITCH_UI_DEFINE_THIS(screen,
		SJME_MD_SCRITCH_UI_INTERFACE(Screen)),
	SJME_NVM_MLE_SCRITCH_UI_DEFINE_THIS(scrollPanel,
		SJME_MD_SCRITCH_UI_INTERFACE(ScrollPanel)),
	SJME_NVM_MLE_SCRITCH_UI_DEFINE_THIS(view,
		SJME_MD_SCRITCH_UI_INTERFACE(View)),
	SJME_NVM_MLE_SCRITCH_UI_DEFINE_THIS(window,
		SJME_MD_SCRITCH_UI_INTERFACE(Window)),
	
	/* Container interface. */
	SJME_NVM_MLE_DEFINE(containerAdd,
		SJME_MD(SJME_MD_V,
			SJME_MD_SCRITCH_UI_BRACKET(Container)
			SJME_MD_SCRITCH_UI_BRACKET(Component)),
		SJME_MP(SJME_MP_V,
			SJME_MP_BASE_ARG 
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(containerGetFrame,
		SJME_MD(SJME_MD_V,
			SJME_MD_SCRITCH_UI_BRACKET(Container)
			SJME_MD_A(SJME_MD_I)
			SJME_MD_A(SJME_MD_I)
			SJME_MD_A(SJME_MD_I)),
		SJME_MP(SJME_MP_V,
			SJME_MP_BASE_ARG 
			SJME_MP_L
			SJME_MP_L
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(containerRemoveAll,
		SJME_MD(SJME_MD_V,
			SJME_MD_SCRITCH_UI_BRACKET(Container)),
		SJME_MP(SJME_MP_V,
			SJME_MP_BASE_ARG 
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(containerSetBounds,
		SJME_MD(SJME_MD_V,
			SJME_MD_SCRITCH_UI_BRACKET(Container)
			SJME_MD_SCRITCH_UI_BRACKET(Component)
			SJME_MD_I
			SJME_MD_I
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MP_V,
			SJME_MP_BASE_ARG 
			SJME_MP_L
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I
			SJME_MP_I
			SJME_MP_I)),
	
	/* Label interface. */
	SJME_NVM_MLE_DEFINE(labelSetString,
		SJME_MD(SJME_MD_V,
			SJME_MD_SCRITCH_UI_BRACKET(Label)
			SJME_MD_STRING),
		SJME_MP(SJME_MP_V,
			SJME_MP_BASE_ARG 
			SJME_MP_L
			SJME_MP_L)),
	
	/* List interface. */
	SJME_NVM_MLE_DEFINE(listNew,
		SJME_MD(SJME_MD_SCRITCH_UI_BRACKET(List),
			SJME_MD_I),
		SJME_MP(SJME_MP_L,
			SJME_MP_BASE_ARG 
			SJME_MP_I)),

	/* Event interface. */
	SJME_NVM_MLE_DEFINE(loopExecute,
		SJME_MD(SJME_MD_V,
			SJME_MD_RUNNABLE),
		SJME_MP(SJME_MP_V,
			SJME_MP_BASE_ARG SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(loopExecuteLater,
		SJME_MD(SJME_MD_V,
			SJME_MD_RUNNABLE),
		SJME_MP(SJME_MP_V,
			SJME_MP_BASE_ARG 
			SJME_MP_L)),
	
	/* Menu interface. */
	SJME_NVM_MLE_DEFINE(menuBarNew,
		SJME_MD(SJME_MD_SCRITCH_UI_BRACKET(MenuBar),
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L,
			SJME_MP_BASE_ARG)),
	SJME_NVM_MLE_DEFINE(menuInsert,
		SJME_MD(SJME_MD_V,
			SJME_MD_SCRITCH_UI_BRACKET(MenuHasChildren)
			SJME_MD_I
			SJME_MD_SCRITCH_UI_BRACKET(MenuHasParent)),
		SJME_MP(SJME_MP_V,
			SJME_MP_BASE_ARG 
			SJME_MP_L
			SJME_MP_I 
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(menuItemNew,
		SJME_MD(SJME_MD_SCRITCH_UI_BRACKET(MenuItem),
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L,
			SJME_MP_BASE_ARG)),
	SJME_NVM_MLE_DEFINE(menuItemSetKey,
		SJME_MD(SJME_MD_V,
			SJME_MD_SCRITCH_UI_BRACKET(MenuItem)
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MP_V,
			SJME_MP_BASE_ARG
			SJME_MP_I
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(menuNew,
		SJME_MD(SJME_MD_SCRITCH_UI_BRACKET(Menu),
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L,
			SJME_MP_BASE_ARG)),
	SJME_NVM_MLE_DEFINE(menuRemoveAll,
		SJME_MD(SJME_MD_V,
			SJME_MD_SCRITCH_UI_BRACKET(MenuHasChildren)),
		SJME_MP(SJME_MD_V,
			SJME_MP_BASE_ARG
			SJME_MP_L)),

	/* Panel interface. */
	SJME_NVM_MLE_DEFINE(panelNew,
		SJME_MD(SJME_MD_SCRITCH_UI_BRACKET(Panel),
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L,
			SJME_MP_BASE_ARG)),
	
	/* Scroll panel interface. */
	SJME_NVM_MLE_DEFINE(scrollPanelNew,
		SJME_MD(SJME_MD_SCRITCH_UI_BRACKET(ScrollPanel),
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L,
			SJME_MP_BASE_ARG)),
	
	/* View interface. */
	SJME_NVM_MLE_DEFINE(viewGetView,
		SJME_MD(SJME_MD_V,
			SJME_MD_SCRITCH_UI_BRACKET(View)
			SJME_MD_A(SJME_MD_I)),
		SJME_MP(SJME_MD_V,
			SJME_MP_BASE_ARG
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(viewSetArea,
		SJME_MD(SJME_MD_V,
			SJME_MD_SCRITCH_UI_BRACKET(View)
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MD_V,
			SJME_MP_BASE_ARG
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(viewSetSizeSuggestListener,
		SJME_MD(SJME_MD_V,
			SJME_MD_SCRITCH_UI_BRACKET(View)
			SJME_MD_SCRITCH_UI_LISTENER(SizeSuggest)),
		SJME_MP(SJME_MD_V,
			SJME_MP_BASE_ARG
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(viewSetView,
		SJME_MD(SJME_MD_V,
			SJME_MD_SCRITCH_UI_BRACKET(View)
			SJME_MD_I
			SJME_MD_I
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MD_V,
			SJME_MP_BASE_ARG
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I
			SJME_MP_I
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(viewSetViewListener,
		SJME_MD(SJME_MD_V,
			SJME_MD_SCRITCH_UI_BRACKET(View)
			SJME_MD_SCRITCH_UI_LISTENER(View)),
		SJME_MP(SJME_MD_V,
			SJME_MP_BASE_ARG
			SJME_MP_L
			SJME_MP_L)),

	SJME_NVM_MLE_STOP()
};

sjme_errorCode sjme_nvm_mle_scritchUiProxyHandler(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNullable sjme_nvm_frame_gcCommit* commit,
	sjme_attrInNotNull sjme_jobject proxyInstance,
	sjme_attrInNotNull sjme_jmethodID proxyMethod,
	sjme_attrInNotNull sjme_jvalueTyped* argR,
	sjme_attrInNotNull sjme_jint argC,
	sjme_attrInNotNull sjme_jvalueTyped* argV)
{
	sjme_errorCode error;

	if (inFrame == NULL || proxyInstance == NULL || proxyMethod == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;

#if defined(SJME_CONFIG_DEBUG)
	/* Debug. */
	sjme_message("ScritchUI MLE: %s.%s",
		sjme_charSeq_tempUtf(proxyMethod->member.name->seq),
		sjme_charSeq_tempUtf(proxyMethod->member.type->seq));
#endif

	/* If ScritchUI is not initialized, then this always fails. */
	if (sjme_atomic_g(sjme_pointer,
		&SJME_F_S(inFrame)->globals.scritchUi) == NULL)
		return sjme_error_mleCall(inFrame, SJME_ERROR_HEADLESS_DISPLAY);

	/* Forward to minor shelf handling, this already exists and thus we do */
	/* not need to duplicate this functionality. */
	if (sjme_error_is(error = sjme_mle_mleCallShelfM(inFrame,
		&SJME_NVM_MLE_SHELF_NAME(ScritchUiProxy)[0],
		proxyMethod->member.name->seq,
		proxyMethod->member.type->seq,
		argR, argC, argV)))
		return sjme_error_vmError(inFrame, error);

	/* Success! */
	return SJME_ERROR_NONE;
}

#pragma endregion(proxyHandler)
