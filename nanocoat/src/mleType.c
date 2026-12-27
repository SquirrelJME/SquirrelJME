/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

#include "sjme/config.h"
#include "sjme/nvm/mle.h"
#include "sjme/nvm/mleShelves.h"
#include "sjme/nvm/cleanup.h"

#pragma region(mleInfo)
	#define SJME_NVM_MLE_SHELF TypeShelf
#pragma endregion(mleInfo)

#pragma region(binaryName)
SJME_NVM_MLE_FUNCTION_DECL(binaryName)
{
	sjme_errorCode error;
	sjme_jclass inType;

	/* Must be an actual object type. */
	inType = (sjme_jclass)argV[0].v.l;
	if (!sjme_nvm_isAR(inType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return SJME_ERROR_MLE_CALL;

	/* Return the name string for the class. */
	argR->v.l = NULL;
	if (sjme_error_is(error = sjme_nvm_task_threadStringValueOfP(
		SJME_F_T(inFrame), SJME_AS_JSTRINGP(&argR->v.l),
		SJME_CL_I(inType)->name)) || argR->v.l == NULL)
		return sjme_error_vmError(inFrame, error);
	
	/* Return the given string. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	return SJME_ERROR_NONE;
}
#pragma endregion(binaryName)

#pragma region(binaryPackageName)
SJME_NVM_MLE_FUNCTION_DECL(binaryPackageName)
{
	sjme_errorCode error;
	sjme_jclass inType;

	/* Must be an actual object type. */
	inType = (sjme_jclass)argV[0].v.l;
	if (!sjme_nvm_isAR(inType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return SJME_ERROR_MLE_CALL;

	/* Return the name string for the class. */
	argR->v.l = NULL;
	if (sjme_error_is(error = sjme_nvm_task_threadStringValueOfP(
		SJME_F_T(inFrame), SJME_AS_JSTRINGP(&argR->v.l),
		SJME_CL_I(inType)->inPackage)) || argR->v.l == NULL)
		return sjme_error_vmError(inFrame, error);
	
	/* Return the given string. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	return SJME_ERROR_NONE;
}
#pragma endregion(binaryPackageName)

#pragma region(component)
SJME_NVM_MLE_FUNCTION_DECL(component)
{
	sjme_jclass inType;

	/* Must be an actual object type. */
	inType = (sjme_jclass)argV[0].v.l;
	if (!sjme_nvm_isAR(inType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return SJME_ERROR_MLE_CALL;
	
	/* Return the component type of the class. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = SJME_AS_JOBJECT(
		sjme_atomic_g(sjme_jclass, &inType->componentType));
	return SJME_ERROR_NONE;
}
#pragma endregion(component)

#pragma region(componentRoot)
SJME_NVM_MLE_FUNCTION_DECL(componentRoot)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(componentRoot)

#pragma region(dimensions)
SJME_NVM_MLE_FUNCTION_DECL(dimensions)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(dimensions)

#pragma region(enumValues)
SJME_NVM_MLE_FUNCTION_DECL(enumValues)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(enumValues)

#pragma region(equals)
SJME_NVM_MLE_FUNCTION_DECL(equals)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(equals)

#pragma region(findType)
SJME_NVM_MLE_FUNCTION_DECL(findType)
{
	sjme_errorCode error;
	sjme_jstring string;
	sjme_jclass foundClass;
	sjme_charSeq seq;

	/* Must be an actual string. */
	string = (sjme_jstring)argV[0].v.l;
	if (!sjme_nvm_isAR(string, SJME_NVM_STRUCT_STRING_INSTANCE))
		return SJME_ERROR_MLE_CALL;

	/* The sequence must be valid. */
	seq = sjme_atomic_g(sjme_charSeq, &string->seq);
	if (seq == NULL)
		return SJME_ERROR_MLE_CALL;

	/* Debug. */
#if defined(SJME_CONFIG_DEBUG)
	sjme_message("Looking for class %s...",
		sjme_charSeq_tempUtf(seq));
#endif

	/* Note that on class lookup this way, we always want to initialize */
	/* the target class as it will immediately be fully available. */
	/* Specifically an array type? */
	foundClass = NULL;
	if (sjme_charSeq_charAtIs(seq, 0, 
		'[') == SJME_ERROR_NONE)
	{
		/* Can just use the field type loader here. */
		if (sjme_error_is(error = sjme_nvm_vmClass_loaderLoadF(
			SJME_F_CL(inFrame), &foundClass,
			SJME_F_T(inFrame), seq, SJME_JNI_TRUE)) ||
			foundClass == NULL)
		{
			/* Another error other than class not found? */
			if (error != SJME_ERROR_NO_CLASS)
				return sjme_error_vmError(inFrame, error);
		}
	}

	/* Normal class otherwise. */
	else
	{
		/* Otherwise this will be a binary name. */
		if (sjme_error_is(error = sjme_nvm_vmClass_loaderLoad(
			SJME_F_CL(inFrame), &foundClass,
			SJME_F_T(inFrame), seq, SJME_JNI_TRUE)) ||
			foundClass == NULL)
		{
			/* Another error other than class not found? */
			if (error != SJME_ERROR_NO_CLASS)
				return sjme_error_vmError(inFrame, error);
		}
	}
	
	/* Success! */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = SJME_AS_JOBJECT(foundClass);
	return SJME_ERROR_NONE;
}
#pragma endregion(findType)

#pragma region(initClass)
SJME_NVM_MLE_FUNCTION_DECL(initClass)
{
	sjme_errorCode error;
	sjme_jclass inType;

	/* Must be an actual class type. */
	inType = (sjme_jclass)argV[0].v.l;
	if (!sjme_nvm_isAR(inType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return SJME_ERROR_MLE_CALL;

	/* Perform initialization on it. */
	if (sjme_error_is(error = sjme_nvm_vmClass_checkInit(inType,
		SJME_F_T(inFrame))))
		return sjme_error_mleCall(inFrame, error);

	/* Success! */
	argR->t = SJME_BASIC_TYPE_ID_VOID;
	return SJME_ERROR_NONE;
}
#pragma endregion(initClass)

#pragma region(inJar)
SJME_NVM_MLE_FUNCTION_DECL(inJar)
{
	sjme_errorCode error;
	sjme_jclass inType;
	sjme_nvm_rom_library library;

	/* Must be an actual class type. */
	inType = (sjme_jclass)argV[0].v.l;
	if (!sjme_nvm_isAR(inType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return SJME_ERROR_MLE_CALL;

	/* Is there no actual library here? */
	library = sjme_atomic_g(sjme_nvm_rom_library, &SJME_CL_I(inType)->library);
	if (library == NULL)
	{
		argR->t = SJME_JAVA_TYPE_ID_OBJECT;
		argR->v.l = NULL;
		return SJME_ERROR_NONE;
	}

	/* Lookup the pre-cached bracket for this library. */
	if (sjme_error_is(error = sjme_nvm_task_bracketJarPackage(
		SJME_F_T(inFrame), library, (sjme_jbracketJarPackage*)&argR->v.l)) ||
		argR->v.l == NULL)
		return sjme_error_vmError(inFrame, error);

	/* Success! */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	return SJME_ERROR_NONE;
}
#pragma endregion(inJar)

#pragma region(interfaces)
SJME_NVM_MLE_FUNCTION_DECL(interfaces)
{
	sjme_errorCode error;
	sjme_jclass inType;
	sjme_list(sjme_jclass)* interfaceClasses;
	sjme_jarray result;
	sjme_jint i, n;
	
	/* Must be an actual class type. */
	inType = (sjme_jclass)argV[0].v.l;
	if (!sjme_nvm_isAR(inType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return SJME_ERROR_MLE_CALL;

	/* Get the interface classes. */
	interfaceClasses = inType->interfaceClasses;
	n = (interfaceClasses == NULL ? 0 : interfaceClasses->length);

	/* Allocate resultant array. */
	result = NULL;
	if (sjme_error_is(error = sjme_nvm_instance_objectArrayNew(
		SJME_F_T(inFrame), &result,
		sjme_nvm_task_commonClassR(SJME_F_T(inFrame),
			SJME_NVM_COMMON_CLASS), n)) || result == NULL)
		return sjme_error_vmError(inFrame, error);

	/* Copy everything over. */
	if (interfaceClasses != NULL)
		for (i = 0; i < n; i++)
			if (sjme_error_is(error = sjme_nvm_vmField_cisSetS(
				&result->e, i, NULL, SJME_VLS_JOBJECT(
					interfaceClasses->elements[i]))))
				return sjme_error_vmError(inFrame, error);

	/* Success! */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = SJME_AS_JOBJECT(result);
	return SJME_ERROR_NONE;
}
#pragma endregion(interfaces)

#pragma region(isArray)
SJME_NVM_MLE_FUNCTION_DECL(isArray)
{
	sjme_jclass inType;
	sjme_nvm_class_info info;
	
	/* Must be an actual class type. */
	inType = (sjme_jclass)argV[0].v.l;
	if (!sjme_nvm_isAR(inType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return SJME_ERROR_MLE_CALL;
	
	/* Is there class info for this? */
	info = sjme_atomic_g(sjme_nvm_class_info, &inType->info);

	/* Does the info say this is an array? */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = ((info != NULL && info->isArray) ? 1 : 0);
	return SJME_ERROR_NONE;
}
#pragma endregion(isArray)

#pragma region(isAssignableFrom)
SJME_NVM_MLE_FUNCTION_DECL(isAssignableFrom)
{
	sjme_errorCode error;
	sjme_jclass canAssignTo, fromClass;
	
	/* Both arguments must be classes. */
	canAssignTo = (sjme_jclass)argV[0].v.l;
	fromClass = (sjme_jclass)argV[1].v.l;
	if (!sjme_nvm_isAR(canAssignTo, SJME_NVM_STRUCT_CLASS_INSTANCE) ||
		!sjme_nvm_isAR(fromClass, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return SJME_ERROR_MLE_CALL;
	
	/* Return whether this is assignable or not */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	if (sjme_error_is(error = sjme_nvm_vmClass_isAssignableFrom(
		SJME_F_T(inFrame), canAssignTo, fromClass)))
	{
		/* Some other error? */
		if (error != SJME_ERROR_CLASS_CAST)
			return sjme_error_vmError(inFrame, error);
		
		/* No. */
		argR->v.i = 0;
	}
	
	/* Yes. */
	else
		argR->v.i = 1;
	
	/* Success! */
	return SJME_ERROR_NONE;
}
#pragma endregion(isAssignableFrom)

#pragma region(isClassInit)
SJME_NVM_MLE_FUNCTION_DECL(isClassInit)
{
	sjme_jclass inType;
	
	/* Must be an actual class type. */
	inType = (sjme_jclass)argV[0].v.l;
	if (!sjme_nvm_isAR(inType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return SJME_ERROR_MLE_CALL;
	
	/* This is only true when loading is fully done. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = (sjme_atomic_g(sjme_jint,
		&inType->isInitialized) == SJME_VM_CLASS_INIT_LOAD_DONE ? 1 : 0);
	return SJME_ERROR_NONE;
}
#pragma endregion(isClassInit)

#pragma region(isEnum)
SJME_NVM_MLE_FUNCTION_DECL(isEnum)
{
	sjme_jclass inType;
	sjme_nvm_class_info info;
	
	/* Must be an actual class type. */
	inType = (sjme_jclass)argV[0].v.l;
	if (!sjme_nvm_isAR(inType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return SJME_ERROR_MLE_CALL;
	
	/* Is there class info for this? */
	info = sjme_atomic_g(sjme_nvm_class_info, &inType->info);

	/* This depends on the class flags. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = ((info != NULL &&
		SJME_NVM_ACC_IS(info->flags, ENUM)) ? 1 : 0);
	return SJME_ERROR_NONE;
}
#pragma endregion(isEnum)

#pragma region(isInterface)
SJME_NVM_MLE_FUNCTION_DECL(isInterface)
{
	sjme_jclass inType;
	sjme_nvm_class_info info;
	
	/* Must be an actual class type. */
	inType = (sjme_jclass)argV[0].v.l;
	if (!sjme_nvm_isAR(inType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return SJME_ERROR_MLE_CALL;
	
	/* Is there class info for this? */
	info = sjme_atomic_g(sjme_nvm_class_info, &inType->info);

	/* This depends on the class flags. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = ((info != NULL &&
		SJME_NVM_ACC_IS(info->flags, INTERFACE)) ? 1 : 0);
	return SJME_ERROR_NONE;
}
#pragma endregion(isInterface)

#pragma region(isPrimitive)
SJME_NVM_MLE_FUNCTION_DECL(isPrimitive)
{
	sjme_jclass inType;
	
	/* Must be an actual class type. */
	inType = (sjme_jclass)argV[0].v.l;
	if (!sjme_nvm_isAR(inType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return SJME_ERROR_MLE_CALL;
	
	/* Return whether this is primitive or not */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = (inType->typeId != SJME_JAVA_TYPE_ID_OBJECT);
	return SJME_ERROR_NONE;
}
#pragma endregion(isPrimitive)

#pragma region(objectType)
SJME_NVM_MLE_FUNCTION_DECL(objectType)
{
	sjme_jobject object;
	
	/* Must be a non-null object. */
	object = argV[0].v.l;
	if (object == NULL)
		return SJME_ERROR_MLE_CALL;
	
	/* This is rather simple, just getting the class of the object. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = SJME_AS_JOBJECT(sjme_atomic_g(sjme_jclass, &object->isClass));
	return SJME_ERROR_NONE;
}
#pragma endregion(objectType)

#pragma region(runtimeName)
SJME_NVM_MLE_FUNCTION_DECL(runtimeName)
{
	sjme_errorCode error;
	sjme_jclass inType;

	/* Must be an actual class type. */
	inType = (sjme_jclass)argV[0].v.l;
	if (!sjme_nvm_isAR(inType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return SJME_ERROR_MLE_CALL;

	/* Return the runtime string for the class. */
	argR->v.l = NULL;
	if (sjme_error_is(error = sjme_nvm_task_threadStringValueOfP(
		SJME_F_T(inFrame), SJME_AS_JSTRINGP(&argR->v.l),
		(SJME_CL_I(inType)->runtimeName != NULL ?
			SJME_CL_I(inType)->runtimeName : SJME_CL_I(inType)->name))) ||
		argR->v.l == NULL)
		return sjme_error_vmError(inFrame, error);
	
	/* Return the given string. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	return SJME_ERROR_NONE;
}
#pragma endregion(runtimeName)

#pragma region(superClass)
SJME_NVM_MLE_FUNCTION_DECL(superClass)
{
	sjme_jclass inType;
	
	/* Must be an actual class type. */
	inType = (sjme_jclass)argV[0].v.l;
	if (!sjme_nvm_isAR(inType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return SJME_ERROR_MLE_CALL;

	/* Return the direct super class. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = SJME_AS_JOBJECT(
		sjme_atomic_g(sjme_jclass, &inType->superClass));
	return SJME_ERROR_NONE;
}
#pragma endregion(superClass)

#pragma region(typeOfBoolean)
SJME_NVM_MLE_FUNCTION_DECL(typeOfBoolean)
{
	/* Direct get of class type. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)sjme_nvm_task_commonClassR(SJME_F_T(inFrame),
		SJME_NVM_COMMON_PRIMITIVE_BOOLEAN);
	return SJME_ERROR_NONE;
}
#pragma endregion(typeOfBoolean)

#pragma region(typeOfByte)
SJME_NVM_MLE_FUNCTION_DECL(typeOfByte)
{
	/* Direct get of class type. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)sjme_nvm_task_commonClassR(SJME_F_T(inFrame),
		SJME_NVM_COMMON_PRIMITIVE_BYTE);
	return SJME_ERROR_NONE;
}
#pragma endregion(typeOfByte)

#pragma region(typeOfCharacter)
SJME_NVM_MLE_FUNCTION_DECL(typeOfCharacter)
{
	/* Direct get of class type. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)sjme_nvm_task_commonClassR(SJME_F_T(inFrame),
		SJME_NVM_COMMON_PRIMITIVE_CHARACTER);
	return SJME_ERROR_NONE;
}
#pragma endregion(typeOfCharacter)

#pragma region(typeOfFloat)
SJME_NVM_MLE_FUNCTION_DECL(typeOfFloat)
{
	/* Direct get of class type. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)sjme_nvm_task_commonClassR(SJME_F_T(inFrame),
		SJME_NVM_COMMON_PRIMITIVE_FLOAT);
	return SJME_ERROR_NONE;
}
#pragma endregion(typeOfFloat)

#pragma region(typeOfDouble)
SJME_NVM_MLE_FUNCTION_DECL(typeOfDouble)
{
	/* Direct get of class type. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)sjme_nvm_task_commonClassR(SJME_F_T(inFrame),
		SJME_NVM_COMMON_PRIMITIVE_DOUBLE);
	return SJME_ERROR_NONE;
}
#pragma endregion(typeOfDouble)

#pragma region(typeOfInteger)
SJME_NVM_MLE_FUNCTION_DECL(typeOfInteger)
{
	/* Direct get of class type. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)sjme_nvm_task_commonClassR(SJME_F_T(inFrame),
		SJME_NVM_COMMON_PRIMITIVE_INTEGER);
	return SJME_ERROR_NONE;
}
#pragma endregion(typeOfInteger)

#pragma region(typeOfLong)
SJME_NVM_MLE_FUNCTION_DECL(typeOfLong)
{
	/* Direct get of class type. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)sjme_nvm_task_commonClassR(SJME_F_T(inFrame),
		SJME_NVM_COMMON_PRIMITIVE_LONG);
	return SJME_ERROR_NONE;
}
#pragma endregion(typeOfLong)

#pragma region(typeOfShort)
SJME_NVM_MLE_FUNCTION_DECL(typeOfShort)
{
	/* Direct get of class type. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = (sjme_jobject)sjme_nvm_task_commonClassR(SJME_F_T(inFrame),
		SJME_NVM_COMMON_PRIMITIVE_SHORT);
	return SJME_ERROR_NONE;
}
#pragma endregion(typeOfShort)

#pragma region(typeToClass)
SJME_NVM_MLE_FUNCTION_DECL(typeToClass)
{
	sjme_jobject inType;

	/* Must be an actual class type. */
	inType = argV[0].v.l;
	if (!sjme_nvm_isAR(inType, SJME_NVM_STRUCT_CLASS_INSTANCE))
		return SJME_ERROR_MLE_CALL;
	
	/* Note that types in NanoCoat are just pure classes, so they are 1:1. */
	argR->t = SJME_JAVA_TYPE_ID_OBJECT;
	argR->v.l = inType;
	return SJME_ERROR_NONE;
}
#pragma endregion(typeToClass)

SJME_NVM_MLE_SHELF_DECLARE(TypeShelf) =
{
	SJME_NVM_MLE_DEFINE(binaryName,
		SJME_MD(SJME_MD_STRING,
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(binaryPackageName,
		SJME_MD(SJME_MD_STRING,
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(component,
		SJME_MD(SJME_MD_CLASS,
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(componentRoot,
		SJME_MD(SJME_MD_CLASS,
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(dimensions,
		SJME_MD(SJME_MD_I,
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_I,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(enumValues,
		SJME_MD(SJME_MD_A(SJME_MD_L("java/lang/Enum")),
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(equals,
		SJME_MD(SJME_MD_Z,
			SJME_MD_CLASS
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(findType,
		SJME_MD(SJME_MD_CLASS,
			SJME_MD_STRING),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(initClass,
		SJME_MD(SJME_MD_V,
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_V,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(inJar,
		SJME_MD(SJME_MD_BRACKET(JarPackage),
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(interfaces,
		SJME_MD(SJME_MD_A(SJME_MD_CLASS),
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(isArray,
		SJME_MD(SJME_MD_Z,
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_I,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(isAssignableFrom,
		SJME_MD(SJME_MD_Z,
			SJME_MD_CLASS
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(isClassInit,
		SJME_MD(SJME_MD_Z,
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_I,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(isEnum,
		SJME_MD(SJME_MD_Z,
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_I,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(isInterface,
		SJME_MD(SJME_MD_Z,
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_I,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(isPrimitive,
		SJME_MD(SJME_MD_Z,
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_I,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(objectType,
		SJME_MD(SJME_MD_CLASS,
			SJME_MD_OBJECT),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(runtimeName,
		SJME_MD(SJME_MD_STRING,
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(superClass,
		SJME_MD(SJME_MD_CLASS,
			SJME_MD_CLASS),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(typeOfBoolean,
		SJME_MD(SJME_MD_CLASS,
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L,
			SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(typeOfByte,
		SJME_MD(SJME_MD_CLASS,
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L,
			SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(typeOfShort,
		SJME_MD(SJME_MD_CLASS,
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L,
			SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(typeOfCharacter,
		SJME_MD(SJME_MD_CLASS,
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L,
			SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(typeOfInteger,
		SJME_MD(SJME_MD_CLASS,
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L,
			SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(typeOfLong,
		SJME_MD(SJME_MD_CLASS,
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L,
			SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(typeOfFloat,
		SJME_MD(SJME_MD_CLASS,
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L,
			SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(typeOfDouble,
		SJME_MD(SJME_MD_CLASS,
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L,
			SJME_MDMP___NO_ARGS__)),
	
	SJME_NVM_MLE_STOP()
};
