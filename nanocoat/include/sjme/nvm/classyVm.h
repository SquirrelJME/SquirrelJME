/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

/**
 * Classes as they appear to the runtime virtual machine.
 * 
 * @file
 * @since 2024/09/08
 */

#ifndef SJME_C_CLASSYVM_H
#define SJME_C_CLASSYVM_H

#include "sjme/nvm/classy.h"
#include "sjme/nvm/rom.h"
#include "sjme/nvm/nvm.h"
#include "sjme/nvm/classyVmFields.h"
#include "sjme/nvm/classyVmMethods.h"

/* Anti-C++. */
#ifdef __cplusplus
	#ifndef SJME_CXX_IS_EXTERNED
		#define SJME_CXX_IS_EXTERNED
		#define SJME_CXX_SQUIRRELJME_CLASSYVM_H
extern "C"
{
	#endif /* #ifdef SJME_CXX_IS_EXTERNED */
#endif /* #ifdef __cplusplus */

/*--------------------------------------------------------------------------*/
	
/** The class name length limit. */
#define SJME_NVM_CLASS_NAME_LIMIT 256

struct sjme_nvm_vmClass_loaderBase
{
	/** Common NanoCoat storage. */
	sjme_nvm_commonBase common;
	
	/** The state this loader is within. */
	sjme_phantom(sjme_nvm) inState;
	
	/** Read/write lock. */
	sjme_thread_rwLock rwLock;
	
	/** The class path to use. */
	sjme_list(sjme_nvm_rom_library)* classPath;
	
	/** Classes which have been loaded. */
	sjme_list(sjme_jclass)* classes;

	/** String pool for classes which do not come from suites or libraries. */
	sjme_nvm_stringPool nullStrings;
};

/**
 * Checks and initializes the class if needed.
 * 
 * @param inClass The class to be initialized.
 * @param contextThread The thread this is working under.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_CLASS_CHANGED ...?
 * @throws SJME_ERROR_INVALID_CLASS_LOADER ...?
 * @throws SJME_ERROR_NO_METHOD ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2024/10/24
 */
sjme_errorCode sjme_nvm_vmClass_checkInit(
	sjme_attrOutNotNull sjme_jclass inClass,
	sjme_attrInNotNull sjme_nvm_thread contextThread);

/**
 * Checks and loads the class if needed.
 * 
 * @param inClass The class to be loaded.
 * @param contextThread The thread this is working under.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_CLASS_LOADER ...?
 * @throws SJME_ERROR_INVALID_CLASS_TYPE ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2024/10/24
 */
sjme_errorCode sjme_nvm_vmClass_checkLoad(
	sjme_attrOutNotNull sjme_jclass inClass,
	sjme_attrInNotNull sjme_nvm_thread contextThread);

/**
 * Loads the specified class by the given binary name.
 * 
 * @param inLoader The loader to use. 
 * @param outClass The resultant class.
 * @param contextThread The thread where any constructors can be called if
 * needed.
 * @param className The class to load.
 * @param doInit Initialize this class?
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NOT_MATCHED ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2024/10/19
 */
sjme_errorCode sjme_nvm_vmClass_loaderLoad(
	sjme_attrInNotNull sjme_nvm_vmClass_loader inLoader,
	sjme_attrOutNotNull sjme_jclass* outClass,
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInNotNull sjme_charSeq className,
	sjme_attrInValue sjme_jboolean doInit);

/**
 * Checks if the given class can be assigned to this one, the check is
 * in the same order as @code instanceof Object @endcode that
 * is @code b.getClass().isAssignableFrom(a.getClass()) ==
 * (a instanceof b) @endcode
 * and  @code (Class<B>)a @endcode does not throw @c ClassCastException.
 *
 * This will hide errors if the classes are not valid. 
 *
 * @param contextThread The context thread.
 * @param canAssignTo Can @c fromClass be assigned to this class?
 * @param fromClass The class to check if this can be assigned to.
 * @return Any resultant error code, if any.
 * @throws SJME_ERROR_CLASS_CAST If @code fromClass @endcode cannot be
 * assigned to @code canAssignTo @endcode .
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2025/02/16
 */
sjme_errorCode sjme_nvm_vmClass_isAssignableFrom(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInNotNull sjme_jclass canAssignTo,
	sjme_attrInNotNull sjme_jclass fromClass);

/**
 * Returns the is-classes for the given class.
 *
 * @param contextThread The context thread.
 * @param inClass The current class.
 * @param outIsClasses The resultant is-classes.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_ILLEGAL_STATE ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/04/02
 */
sjme_errorCode sjme_nvm_vmClass_isClasses(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInNotNull sjme_jclass inClass,
	sjme_attrOutNotNull sjme_list(sjme_phantom(sjme_jclass))** outIsClasses);

/**
 * Is the other class a super class of the base class?
 * 
 * @param thisClass The base class.
 * @param otherClass The other class to check.
 * @return If the other class is a super class.
 * @since 2025/06/19
 */
sjme_jboolean sjme_nvm_vmClass_isSuperClass(
	sjme_attrInNotNull sjme_jclass thisClass,
	sjme_attrInNotNull sjme_jclass otherClass);
	
/**
 * Generates an array class type of the specified component type.
 * 
 * @param inLoader The loader to use. 
 * @param outClass The resultant class.
 * @param contextThread The thread where any constructors can be called if
 * needed.
 * @param componentType The component type of the array.
 * @param dims The number of dimensions of an array for the component type. 
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2024/10/19
 */
sjme_errorCode sjme_nvm_vmClass_loaderLoadArray(
	sjme_attrInNotNull sjme_nvm_vmClass_loader inLoader,
	sjme_attrOutNotNull sjme_jclass* outClass,
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInNotNull sjme_jclass componentType,
	sjme_attrInPositiveNonZero sjme_jint dims);

/**
 * Generates an array class type of the specified component type.
 * 
 * @param inLoader The loader to use. 
 * @param outClass The resultant class.
 * @param contextThread The thread where any constructors can be called if
 * needed.
 * @param componentType The component type of the array.
 * @param dims The number of dimensions of an array for the component type. 
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NEGATIVE_ARRAY_SIZE ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2024/10/19
 */
sjme_errorCode sjme_nvm_vmClass_loaderLoadArrayA(
	sjme_attrInNotNull sjme_nvm_vmClass_loader inLoader,
	sjme_attrOutNotNull sjme_jclass* outClass,
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInNotNull sjme_lpcstr componentType,
	sjme_attrInPositiveNonZero sjme_jint dims);

/**
 * Loads the specified class by the given field name.
 * 
 * @param inLoader The loader to use. 
 * @param outClass The resultant class.
 * @param contextThread The thread where any constructors can be called if
 * needed.
 * @param fieldName The field name to load. 
 * @param doInit Initialize this class?
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NOT_MATCHED ...?
 * @throws SJME_ERROR_NO_CLASS ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2024/10/22
 */
sjme_errorCode sjme_nvm_vmClass_loaderLoadF(
	sjme_attrInNotNull sjme_nvm_vmClass_loader inLoader,
	sjme_attrOutNotNull sjme_jclass* outClass,
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInNotNull sjme_charSeq fieldName,
	sjme_attrInValue sjme_jboolean doInit);

/**
 * Loads the specified class by the given field name.
 * 
 * @param inLoader The loader to use. 
 * @param outClass The resultant class.
 * @param contextThread The thread where any constructors can be called if
 * needed.
 * @param fieldName The field name to load. 
 * @param doInit Initialize this class?
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2024/10/22
 */
sjme_errorCode sjme_nvm_vmClass_loaderLoadFU(
	sjme_attrInNotNull sjme_nvm_vmClass_loader inLoader,
	sjme_attrOutNotNull sjme_jclass* outClass,
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInNotNull sjme_lpcstr fieldName,
	sjme_attrInValue sjme_jboolean doInit);

/**
 * Generates a primitive class type.
 * 
 * @param inLoader The loader to use. 
 * @param outClass The resultant class.
 * @param contextThread The thread where any constructors can be called if
 * needed.
 * @param basicType The type of primitive type to create for.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_INVALID_FIELD_TYPE ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2024/10/19
 */
sjme_errorCode sjme_nvm_vmClass_loaderLoadPrimitive(
	sjme_attrInNotNull sjme_nvm_vmClass_loader inLoader,
	sjme_attrOutNotNull sjme_jclass* outClass,
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInRange(0, SJME_NUM_BASIC_TYPE_IDS) sjme_basicTypeId basicType);

/**
 * Loads the specified class by the given binary name.
 * 
 * @param inLoader The loader to use. 
 * @param outClass The resultant class.
 * @param contextThread The thread where any constructors can be called if
 * needed.
 * @param className The class to load.
 * @param doInit Initialize this class?
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/10/04
 */
sjme_errorCode sjme_nvm_vmClass_loaderLoadU(
	sjme_attrInNotNull sjme_nvm_vmClass_loader inLoader,
	sjme_attrOutNotNull sjme_jclass* outClass,
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInNotNull sjme_lpcstr className,
	sjme_attrInValue sjme_jboolean doInit);

/**
 * Initializes a new class loader.
 * 
 * @param inState The input state.
 * @param outLoader The resultant class loader. 
 * @param classPath The classpath to use for the loader.
 * @return Any resultant error, if any.
 * @since 2024/10/19
 */
sjme_errorCode sjme_nvm_vmClass_loaderNew(
	sjme_attrInNotNull sjme_nvm inState,
	sjme_attrOutNotNull sjme_nvm_vmClass_loader* outLoader,
	sjme_attrInNotNull sjme_list(sjme_nvm_rom_library)* classPath);

/** Member flags. */
#define SJME_M_AF(of) \
	((of)->flags)

/** Member name. */
#define SJME_M_N(of) \
	((of)->member.name)

/** Member type. */
#define SJME_M_T(of) \
	((of)->member.type)
	
/** Get super class. */
#define SJME_C_SU(cl) \
	(sjme_atomic_g(sjme_jclass, &(cl)->superClass))
	
/*--------------------------------------------------------------------------*/

/* Anti-C++. */
#ifdef __cplusplus
	#ifdef SJME_CXX_SQUIRRELJME_CLASSYVM_H
}
		#undef SJME_CXX_SQUIRRELJME_CLASSYVM_H
		#undef SJME_CXX_IS_EXTERNED
	#endif /* #ifdef SJME_CXX_SQUIRRELJME_CLASSYVM_H */
#endif /* #ifdef __cplusplus */

#endif /* SQUIRRELJME_CLASSYVM_H */
