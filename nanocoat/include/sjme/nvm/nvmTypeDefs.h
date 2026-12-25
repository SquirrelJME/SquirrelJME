/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

/**
 * Opaque NanoCoat typedefs which mostly just declare aliases.
 *
 * @file
 * @since 2025/10/26
 */

#ifndef SJME_C_SQUIRRELJME_NVMTYPEDEFS_H
#define SJME_C_SQUIRRELJME_NVMTYPEDEFS_H

#include "sjme/config.h"
#include "sjme/atomic.h"
#include "sjme/list.h"

/* Anti-C++. */
#ifdef __cplusplus
#ifndef SJME_CXX_IS_EXTERNED
#define SJME_CXX_IS_EXTERNED
#define SJME_CXX_SQUIRRELJME_NVMTYPEDEFS_H

extern "C"
{
#endif /* #ifdef SJME_CXX_IS_EXTERNED */
#endif /* #ifdef __cplusplus */

/*--------------------------------------------------------------------------*/

#pragma region(NvmTypeDefs)
	
/**
 * Program counter address.
 * 
 * @since 2023/07/25
 */
typedef sjme_jint sjme_pcAddr;

/**
 * Static linkage type.
 * 
 * @since 2023/07/25
 */
typedef sjme_jint sjme_staticLinkageType;

/** Single byte code storage type. */
typedef sjme_jubyte sjme_byteCode;
	
/** Single byte code line reference. */
typedef sjme_jshort sjme_byteCodeLine;

/**
 * Represents an identifier to an interface.
 * 
 * @since 2025/03/26
 */
typedef struct sjme_jinterfaceIDBase sjme_jinterfaceIDBase;

/**
 * Represents an identifier to an interface.
 * 
 * @since 2025/03/26
 */
typedef sjme_jinterfaceIDBase* sjme_jinterfaceID;

/**
 * Represents an identifier to a member.
 * 
 * @since 2025/02/26
 */
typedef struct sjme_jmemberIDBase sjme_jmemberIDBase;

/**
 * Represents an identifier to a member.
 * 
 * @since 2025/02/26
 */
typedef sjme_jmemberIDBase* sjme_jmemberID;

/**
 * Represents an identifier to a method.
 * 
 * @since 2024/10/19
 */
typedef struct sjme_jmethodIDBase sjme_jmethodIDBase;

/**
 * Represents an identifier to a method.
 * 
 * @since 2024/10/19
 */
typedef sjme_jmethodIDBase* sjme_jmethodID;

/**
 * Represents an identifier to a field.
 * 
 * @since 2025/02/26
 */
typedef struct sjme_jfieldIDBase sjme_jfieldIDBase;

/**
 * Represents an identifier to a field.
 * 
 * @since 2025/02/26
 */
typedef sjme_jfieldIDBase* sjme_jfieldID;
	
/**
 * Core method information structure.
 *
 * @since 2024/01/03
 */
typedef struct sjme_nvm_class_methodInfoBase sjme_nvm_class_methodInfoBase;

/**
 * Opaque method information structure.
 *
 * @since 2024/01/03
 */
typedef sjme_nvm_class_methodInfoBase* sjme_nvm_class_methodInfo;

/**
 * Common data structure between all NanoCoat types.
 * 
 * @since 2024/08/09
 */
typedef struct sjme_nvm_commonBase sjme_nvm_commonBase;

/**
 * Common data structure pointer.
 * 
 * @since 2024/08/10
 */
typedef sjme_nvm_commonBase* sjme_nvm_common;
	
/**
 * Represents the virtual machine state.
 * 
 * @since 2023/08/08
 */
typedef struct sjme_nvm_stateBase sjme_nvm_stateBase;

/**
 * Represents the virtual machine state.
 * 
 * @since 2023/07/28
 */
typedef sjme_nvm_stateBase* sjme_nvm;

/**
 * Frame of execution within a thread.
 * 
 * @since 2023/08/08
 */
typedef struct sjme_nvm_frameBase sjme_nvm_frameBase;

/**
 * Frame of execution within a thread.
 * 
 * @since 2023/07/25
 */
typedef sjme_nvm_frameBase* sjme_nvm_frame;

/**
 * Base structure for virtual machine threads.
 * 
 * @since 2024/08/08
 */
typedef struct sjme_nvm_threadBase sjme_nvm_threadBase;

/**
 * A thread within SquirrelJME.
 * 
 * @since 2024/08/08
 */
typedef sjme_nvm_threadBase* sjme_nvm_thread;

/**
 * Boot parameters for NanoCoat.
 *
 * This may be filled in with @link sjme_nvm_parseCommandLine() @endlink,
 * however it is not required.
 *
 * @since 2023/07/27
 */
typedef struct sjme_nvm_bootParam sjme_nvm_bootParam;

/**
 * The suite run target information which contains all the needed classpath
 * libraries and the entry point to launch.
 *
 * @since 2026/06/17
 */
typedef struct sjme_nvm_rom_suiteRunTarget sjme_nvm_rom_suiteRunTarget;

/**
 * Contains basic information that is enough for initial bootstrapping of
 * MEEP SWM related information.
 *
 * @since 2026/06/17
 */
typedef struct sjme_nvm_rom_swmManagerBase* sjme_nvm_rom_swmManager;

/**
 * Standard Suite structure.
 *
 * @since 2023/12/12
 */
typedef struct sjme_nvm_rom_suiteBase sjme_nvm_rom_suiteBase;

/**
 * Opaque suite structure type.
 *
 * @since 2023/12/22
 */
typedef sjme_nvm_rom_suiteBase* sjme_nvm_rom_suite;

/**
 * Structure for a single task.
 *
 * @since 2023/12/17
 */
typedef struct sjme_nvm_taskBase sjme_nvm_taskBase;
	
/**
 * Structure for a single task.
 *
 * @since 2023/12/17
 */
typedef sjme_nvm_taskBase* sjme_nvm_task;
	
/**
 * The configuration that stores the information needed for starting the task.
 *
 * @since 2023/12/17
 */
typedef struct sjme_nvm_task_taskNewConfig sjme_nvm_task_taskNewConfig;
	
/**
 * JDWP state structure.
 *
 * @since 2025/09/07
 */
typedef struct sjme_jdwpBase sjme_jdwpBase;

/**
 * JDWP state structure.
 *
 * @since 2025/09/07
 */
typedef sjme_jdwpBase* sjme_jdwp;

/**
 * Base structure for the class loader.
 * 
 * @since 2024/09/08
 */
typedef struct sjme_nvm_vmClass_loaderBase sjme_nvm_vmClass_loaderBase;

/**
 * Virtual machine equivalent to Java's @code{.java} ClassLoader @endcode .
 * 
 * @since 2024/09/08
 */
typedef sjme_nvm_vmClass_loaderBase* sjme_nvm_vmClass_loader;

/**
 * Specifies how the PC address should be adjusted.
 *
 * @since 2025/01/11
 */
typedef struct sjme_nvm_byteCode_pcNew sjme_nvm_byteCode_pcNew;

/**
 * Standard ROM library structure.
 *
 * @since 2023/12/12
 */
typedef struct sjme_nvm_rom_libraryBase sjme_nvm_rom_libraryBase;

/**
 * Standard ROM library structure.
 *
 * @since 2023/12/12
 */
typedef sjme_nvm_rom_libraryBase* sjme_nvm_rom_library;

/**
 * Core class information structure.
 *
 * @since 2024/01/01
 */
typedef struct sjme_nvm_class_infoCore sjme_nvm_class_infoCore;

/**
 * Opaque class information structure.
 *
 * @since 2024/01/01
 */
typedef struct sjme_nvm_class_infoBase sjme_nvm_class_infoBase;

/**
 * Opaque class information structure.
 *
 * @since 2024/01/01
 */
typedef sjme_nvm_class_infoBase* sjme_nvm_class_info;

/**
 * Opaque constant pool information.
 * 
 * @since 2024/09/13
 */
typedef struct sjme_nvm_class_poolInfoCore sjme_nvm_class_poolInfoCore;

/**
 * A @link SJME_NVM_CLASS_POOL_TYPE_CLASS @endlink which represents a class
 * or interface.
 *
 * @since 2024/01/04
 */
typedef struct sjme_nvm_class_poolEntryClass sjme_nvm_class_poolEntryClass;

/**
 * Opaque constant pool information.
 * 
 * @since 2024/09/13
 */
typedef struct sjme_nvm_class_poolInfoBase sjme_nvm_class_poolInfoBase;

/**
 * Opaque constant pool information.
 * 
 * @since 2024/09/13
 */
typedef sjme_nvm_class_poolInfoBase* sjme_nvm_class_poolInfo;

/**
 * Base field information structure.
 *
 * @since 2024/01/03
 */
typedef struct sjme_nvm_class_fieldInfoBase sjme_nvm_class_fieldInfoBase;

/**
 * Opaque field information structure.
 *
 * @since 2024/01/03
 */
typedef sjme_nvm_class_fieldInfoBase* sjme_nvm_class_fieldInfo;

/**
 * Method code information structure.
 *
 * @since 2024/01/03
 */
typedef struct sjme_nvm_class_codeInfoBase sjme_nvm_class_codeInfoBase;

/**
 * Opaque method code structure.
 *
 * @since 2024/01/03
 */
typedef sjme_nvm_class_codeInfoBase* sjme_nvm_class_codeInfo;

/**
 * A @link SJME_NVM_CLASS_POOL_TYPE_NAME_AND_TYPE @endlink which represents
 * a name and type of member without the class.
 *
 * @since 2024/01/04
 */
typedef struct sjme_nvm_class_poolEntryNameAndType
	sjme_nvm_class_poolEntryNameAndType;
	
/**
 * Exception handling information.
 *
 * @since 2024/01/03
 */
typedef struct sjme_nvm_class_exceptionHandler sjme_nvm_class_exceptionHandler;
	
/**
 * Garbage collection commit for stack popping and otherwise.
 *
 * @since 2025/07/20
 */
typedef struct sjme_nvm_frame_gcCommit sjme_nvm_frame_gcCommit;

/**
 * Represents a pool of strings.
 * 
 * @since 2024/09/14
 */
typedef struct sjme_nvm_stringPoolBase sjme_nvm_stringPoolBase;

/**
 * Represents a pool of strings.
 * 
 * @since 2024/09/14
 */
typedef sjme_nvm_stringPoolBase* sjme_nvm_stringPool;

/**
 * Represents a single pooled string.
 * 
 * @since 2024/09/14
 */
typedef struct sjme_nvm_stringPool_stringBase sjme_nvm_stringPool_stringBase;

/**
 * Represents a single pooled string.
 * 
 * @since 2024/09/14
 */
typedef sjme_nvm_stringPool_stringBase* sjme_nvm_stringPool_string;

/**
 * Simple annotation storage.
 * 
 * @since 2026/01/10
 */
typedef struct sjme_nvm_class_annotationBase sjme_nvm_class_annotationBase;

/**
 * Simple annotation storage.
 * 
 * @since 2026/01/10
 */
typedef sjme_nvm_class_annotationBase* sjme_nvm_class_annotation;
	
/**
 * Stores an annotation's value.
 * 
 * @since 2026/10/23
 */
typedef struct sjme_nvm_class_annotationValue sjme_nvm_class_annotationValue;
	
/**
 * Stores multiple field values for a given type.
 * 
 * @since 2024/10/27
 */
typedef struct sjme_nvm_valueSet sjme_nvm_valueSet;

/**
 * Stores the full set of windows for an entire thread, this is called the
 * register file.
 *
 * @since 2026/07/12
 */
typedef struct sjme_nvm_store_file sjme_nvm_store_file;

/**
 * A single window for a single frame within a thread, this is a partial
 * segment of a register file.
 *
 * @since 2026/07/12
 */
typedef struct sjme_nvm_store_window sjme_nvm_store_window;

/**
 * Register window information that is useful enough for use as a Java stack.
 *
 * @since 2026/07/13
 */
typedef struct sjme_nvm_store_windowJava sjme_nvm_store_windowJava;

/**
 * Used to store output slot information.
 *
 * @since 2026/09/01
 */
typedef struct sjme_nvm_store_slotInfo sjme_nvm_store_slotInfo;

#pragma endregion(NvmTypeDefs)
#pragma region(TypeOfSpecifiers)
	
/** sjme_nvm_class_methodInfo is a pointer. */
#define SJME_TYPEOF_IS_POINTER_sjme_nvm_class_methodInfo 1

/** NVM threads are pointers. */
#define SJME_TYPEOF_IS_POINTER_sjme_nvm_thread 1

/** NVM states are pointers. */
#define SJME_TYPEOF_IS_POINTER_sjme_nvm 1

/** NVM common types are pointers. */
#define SJME_TYPEOF_IS_POINTER_sjme_nvm_common 1

/** NVM tasks are pointers. */
#define SJME_TYPEOF_IS_POINTER_sjme_nvm_task 1

/** NVM frames are pointers. */
#define SJME_TYPEOF_IS_POINTER_sjme_nvm_frame 1

/** Class loaders are pointers. */
#define SJME_TYPEOF_IS_POINTER_sjme_nvm_vmClass_loader 1

/** The type ID of ROM libraries. */
#define SJME_TYPEOF_BASIC_sjme_nvm_rom_library SJME_BASIC_TYPE_ID_OBJECT

/** ROM libraries are pointers. */
#define SJME_TYPEOF_IS_POINTER_sjme_nvm_rom_library 1

/** The basic type of @link sjme_nvm_class_fieldInfo @endlink . */
#define SJME_TYPEOF_BASIC_sjme_nvm_class_fieldInfo \
	SJME_BASIC_TYPE_ID_OBJECT
	
/** Pool class entries are not pointers. */
#define SJME_TYPEOF_IS_POINTER_sjme_nvm_class_poolEntryClass 0
	
/** Pool name and type entries are not pointers. */
#define SJME_TYPEOF_IS_POINTER_sjme_nvm_class_info 1

/** The basic type of @link sjme_nvm_class_methodInfo @endlink . */
#define SJME_TYPEOF_BASIC_sjme_nvm_class_methodInfo \
	SJME_BASIC_TYPE_ID_OBJECT

/** The basic type of @link sjme_nvm_class_exceptionHandler @endlink . */
#define SJME_TYPEOF_BASIC_sjme_nvm_class_exceptionHandler \
	SJME_BASIC_TYPE_ID_OBJECT

/** Pool name and type entries are not pointers. */
#define SJME_TYPEOF_IS_POINTER_sjme_nvm_class_poolEntryNameAndType 0

/** sjme_nvm_threadScheduleMode is not a pointer. */
#define SJME_TYPEOF_IS_POINTER_sjme_nvm_threadScheduleMode 0

/** sjme_nvm_thread_startType is not a pointer. */
#define SJME_TYPEOF_IS_POINTER_sjme_nvm_thread_startType 0

/** sjme_nvm_thread_statusType is not a pointer. */
#define SJME_TYPEOF_IS_POINTER_sjme_nvm_thread_statusType 0

/** sjme_nvm_stringPool_string is a pointer. */
#define SJME_TYPEOF_IS_POINTER_sjme_nvm_stringPool_string 1
	
#pragma endregion(TypeOfSpecifiers)
#pragma region(AtomicsAndLists)
	
/** List of fields. */
SJME_LIST_DECLARE(sjme_jfieldID, 0);

/** List of tasks. */
SJME_LIST_DECLARE(sjme_nvm_task, 0);

/** List of threads. */
SJME_LIST_DECLARE(sjme_nvm_thread, 0);

/** List of ROM libraries. */
SJME_LIST_DECLARE(sjme_nvm_rom_library, 0);

/** Field list. */
SJME_LIST_DECLARE(sjme_nvm_class_fieldInfo, 0);

/** A list of @link sjme_nvm_class_annotation @endlink . */
SJME_LIST_DECLARE(sjme_nvm_class_annotation, 0);

/** List of method binds. */
SJME_LIST_DECLARE(sjme_jmethodID, 0);

/** List of interface binds. */
SJME_LIST_DECLARE(sjme_jinterfaceID, 0);

/** List of class information. */
SJME_LIST_DECLARE(sjme_nvm_class_info, 0);

/** Method list. */
SJME_LIST_DECLARE(sjme_nvm_class_methodInfo, 0);

#define sjme_atomic_type sjme_nvm_class_methodInfo
#include "sjme/atomicTemplate.h" /* NOLINT */

#define sjme_atomic_type sjme_nvm_thread
#include "sjme/atomicTemplate.h" /* NOLINT */

#define sjme_atomic_type sjme_nvm
#include "sjme/atomicTemplate.h" /* NOLINT */

#define sjme_atomic_type sjme_nvm_common
#include "sjme/atomicTemplate.h" /* NOLINT */

#define sjme_atomic_type sjme_nvm_task
#include "sjme/atomicTemplate.h" /* NOLINT */

#define sjme_atomic_type sjme_nvm_frame
#include "sjme/atomicTemplate.h" /* NOLINT */

#define sjme_atomic_type sjme_nvm_vmClass_loader
#include "sjme/atomicTemplate.h" /* NOLINT */

#define sjme_atomic_type sjme_nvm_rom_library
#include "sjme/atomicTemplate.h" /* NOLINT */

#define sjme_atomic_type sjme_nvm_class_info
#include "sjme/atomicTemplate.h" /* NOLINT */

#define sjme_atomic_type sjme_nvm_stringPool_string
#include "sjme/atomicTemplate.h" /* NOLINT */

#define sjme_atomic_type sjme_nvm_rom_swmManager
#include "sjme/atomicTemplate.h" /* NOLINT */

#define sjme_atomic_type sjme_nvm_class_poolEntryClass
#define sjme_atomic_refs 1
#include "sjme/atomicTemplate.h" /* NOLINT */

#define sjme_atomic_type sjme_nvm_class_poolEntryNameAndType
#define sjme_atomic_refs 1
#include "sjme/atomicTemplate.h" /* NOLINT */

/** List of phantom string pool strings. */
SJME_LIST_DECLARE(sjme_phantom(sjme_nvm_stringPool_string), 0);

/**
 * A list of classes.
 * 
 * @since 2024/10/22
 */
SJME_LIST_DECLARE(sjme_jclass, 0);
	
/**
 * A list of atomic references to classes.
 * 
 * @since 2025/10/12
 */
SJME_LIST_DECLARE(sjme_atomic(sjme_jclass), 0);
	
/**
 * A list of phantom references to classes.
 * 
 * @since 2025/10/12
 */
SJME_LIST_DECLARE(sjme_phantom(sjme_jclass), 0);
	
#pragma endregion(AtomicsAndLists)

/*--------------------------------------------------------------------------*/

/* Anti-C++. */
#ifdef __cplusplus
#ifdef SJME_CXX_SQUIRRELJME_NVMTYPEDEFS_H
}
#undef SJME_CXX_SQUIRRELJME_NVMTYPEDEFS_H
#undef SJME_CXX_IS_EXTERNED
#endif /* #ifdef SJME_CXX_SQUIRRELJME_NVMTYPEDEFS_H */
#endif /* #ifdef __cplusplus */

#endif /* SJME_C_SQUIRRELJME_NVMTYPEDEFS_H */
