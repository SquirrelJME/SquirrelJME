/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

/**
 * Instances of objects.
 * 
 * @file
 * @since 2024/09/08
 */

#ifndef SJME_C_INSTANCE_H
#define SJME_C_INSTANCE_H

#include "sjme/nvm/nvm.h"
#include "sjme/nvm/classyVm.h"

/* Anti-C++. */
#ifdef __cplusplus
	#ifndef SJME_CXX_IS_EXTERNED
		#define SJME_CXX_IS_EXTERNED
		#define SJME_CXX_SQUIRRELJME_INSTANCE_H
extern "C"
{
	#endif /* #ifdef SJME_CXX_IS_EXTERNED */
#endif /* #ifdef __cplusplus */

/*--------------------------------------------------------------------------*/

/**
 * Handles a call to a proxy method.
 *
 * @param inFrame The frame this is being called under.
 * @param commit The GC commit, if applicable.
 * @param proxyInstance The instance of the proxy class.
 * @param proxyMethod The proxied method which is being called.
 * @param argR Return value for the proxy call.
 * @param argC The number of passed arguments.
 * @param argV The arguments passed to the method.
 * @return Any resultant error, if any.
 * @since 2026/09/19
 */
typedef sjme_errorCode (*sjme_nvm_instance_proxyHandlerFunc)(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNullable sjme_nvm_frame_gcCommit* commit,
	sjme_attrInNotNull sjme_jobject proxyInstance,
	sjme_attrInNotNull sjme_jmethodID proxyMethod,
	sjme_attrInNotNull sjme_jvalueTyped* argR,
	sjme_attrInNotNull sjme_jint argC,
	sjme_attrInNotNull sjme_jvalueTyped* argV);

struct sjme_jobjectBase
{
	/** Common base for all objects. */
	sjme_nvm_commonBase common;
	
	/** The identity hashcode. */
	sjme_jint identityHash;
	
	/** The allocation size of this object. */
	sjme_jint allocSize;
	
	/** The current class that this is. */
	sjme_nonCyclic(sjme_jclass) isClass;

	/** The monitor of monitor counts. */
	sjme_atomic(sjme_jint) monitorCount;
	
	/**
	 * The owning thread of the monitor, note that this is always recorded
	 * regardless of the threading model as there is the Java
	 * method @code Thread.holdsLock() @endcode . As such, even during
	 * cooperative threading, different thread ownership is handled here.
	 */
	sjme_phantom(sjme_nvm_thread) monitorOwner;

	/** The task which owns this object. */
	sjme_phantom(sjme_nvm_task) phantomTask;
};

struct sjme_jthrowableBase
{
	/** Object base. */
	sjme_jobjectBase object;
	
	/** Stack trace array. */
	sjme_atomic(sjme_jarray) stackTrace;
};

struct sjme_jbracketJarPackageBase
{
	/** Object base. */
	sjme_jobjectBase object;

	/** The library this refers to. */
	sjme_nvm_rom_library library;
	
	/** The cached path string. */
	sjme_atomic(sjme_jobject) name;
};
	
struct sjme_jbracketPipeBase
{
	/** Base object. */
	sjme_jobjectBase object;

	/** Is output stream? */
	sjme_jboolean isOutput;
	
	/** The wrapped stream. */
	union
	{
		/** Base closeable. */
		sjme_closeable closeable;
		
		/** Input stream. */
		sjme_stream_input in;

		/** Output stream. */
		sjme_stream_output out;
	} stream;
};

struct sjme_jbracketScritchUiBase
{
	/** Object base. */
	sjme_jobjectBase object;

	/** The ScritchUI type. */
	sjme_scritchui_uiType type;

	/** The @link sjme_scritchui_uiCommon @endlink instance. */
	sjme_atomic(sjme_pointer) ref;
};

struct sjme_jbracketTraceBase
{
	/** Object base. */
	sjme_jobjectBase object;

	/** The pointer to the frame. */
	sjme_nvm_frame frame;

	/** The ID of the frame, used to identify if it has changed. */
	sjme_jint id;

	/**
	 * The index from the base of the stack, the bottom of the stack will
	 * have index zero.
	 */
	sjme_jint baseIndex;

	/** The captured frame data. */
	struct
	{
		/** The class this came from. */
		sjme_jclass inClass;

		/** The code this is in. */
		sjme_nvm_class_codeInfo inCode;

		/** The last executed PC address. */
		sjme_jint lastPc;

		/** The last instruction vector. */
		sjme_byteCode lastIv;
		
		/** The instruction address. */
		sjme_intPointer address;
		
		/** The source line of code. */
		sjme_jint sourceLine;
	} capture;
};

/**
 * Stores the classes that this class @c implements or @c extends .
 * 
 * @since 2024/11/09
 */
typedef struct sjme_nvm_isClassesBase sjme_nvm_isClassesBase;

/**
 * Stores the classes that this class @c implements or @c extends .
 * 
 * @since 2024/11/09
 */
typedef sjme_nvm_isClassesBase* sjme_nvm_isClasses;

struct sjme_nvm_isClassesBase
{
	/** Common base for all objects. */
	sjme_nvm_commonBase common;
	
	/** The classes that this class @c implements / @c extends . */
	sjme_list(sjme_phantom(sjme_jclass))* classes;
};

/**
 * The class initialization stage.
 *
 * @since 2025/03/22
 */
typedef enum sjme_nvm_instance_classInit
{
	/** This is an int based enum. */
	sjme_enumInt(sjme_nvm_instance_classInit),
	
	/** Initialize/load not happening. */
	SJME_VM_CLASS_INIT_LOAD_NEVER = 0,

	/** Initialize/load is currently happening. */
	SJME_VM_CLASS_INIT_LOAD_CURRENT = 1,

	/** Initialize/load is now done. */
	SJME_VM_CLASS_INIT_LOAD_DONE = 2,
} sjme_nvm_instance_classInit;

/**
 * Class fields.
 *
 * @since 2025/06/21
 */
typedef struct sjme_nvm_jclass_fields
{
	/** Base index for fields. */
	sjme_jshort base[SJME_NUM_EXTENDED_JAVA_TYPE_IDS];
	
	/** Count for a given field. */
	sjme_jshort count[SJME_NUM_EXTENDED_JAVA_TYPE_IDS];

	/** Field offsets into the object, for each field type. */
	sjme_intPointer offset[SJME_NUM_EXTENDED_JAVA_TYPE_IDS];
	
	/** Field bindings for this class. */
	sjme_list(sjme_jfieldID)* binds;

	/** The allocation size of this class. */
	sjme_jint allocSize;

	/** The allocation base of this class, generally where fields start. */
	sjme_jint allocSelfBase;
} sjme_nvm_jclass_fields;

/**
 * Class methods.
 *
 * @since 2025/06/21
 */
typedef struct sjme_nvm_jclass_methods
{
	/** Base index for methods. */
	sjme_jushort base;
	
	/** The number of methods. */
	sjme_jushort count;
	
	/** Method bindings for this class. */
	sjme_list(sjme_jmethodID)* binds;
} sjme_nvm_jclass_methods;

struct sjme_jclassBase
{
	/** All classes are objects. */
	sjme_jobjectBase object;
	
	/** The field name of this class. */
	sjme_charSeq fieldName;
	
	/** The hash of the field name. */
	sjme_jint fieldHash;
	
	/** Error emitted when loading/initializing. */
	sjme_atomic(sjme_jint) error; 
	
	/** Has the backing class data been loaded? */
	sjme_atomic(sjme_jint) isLoaded;
	
	/** Is this class initialized? */
	sjme_atomic(sjme_jint) isInitialized;
	
	/** The parsed class file information. */
	sjme_atomic(sjme_nvm_class_info) info;
	
	/** The super class of this class. */
	sjme_atomic(sjme_jclass) superClass;
	
	/** Interface classes for this class. */
	sjme_list(sjme_jclass)* interfaceClasses;

	/** Fields. */
	sjme_nvm_jclass_fields fields[SJME_NVM_CLASS_NUM_INSTANCE_TYPE];

	/** Methods. */
	sjme_nvm_jclass_methods methods[SJME_NVM_CLASS_NUM_INSTANCE_TYPE];
	
	/** Interface method binds. */
	sjme_list(sjme_jinterfaceID)* interfaceBinds;
	
	/** The classes this implements or extends. */
	sjme_nvm_isClasses isClasses;

	/** The Java type ID of this class. */
	sjme_javaTypeId typeId;

	/** The array type ID of this class. */
	sjme_basicTypeId arrayTypeId;

	/** The component type of this class, if it is an array. */
	sjme_atomic(sjme_jclass) componentType;

	/** The phantom array type of this class. */
	sjme_phantom(sjme_jclass) phantomArrayType;

	/** Static field data chunk. */
	sjme_pointer staticChunk;
	
	/** The length of the static chunk. */
	sjme_jint staticChunkLen;

	/** The number of dimensions for this array type. */
	sjme_atomic(sjme_jint) numDimensions;

	/** Special class flags. */
	sjme_jint special;

	/** The proxy handler, if this is a proxy class. */
	sjme_nvm_instance_proxyHandlerFunc proxyHandler;
};

struct sjme_jstringBase
{
	/** All strings are objects. */
	sjme_jobjectBase object;

	/** The string pool this refers to, if this happens to be one. */
	sjme_phantom(sjme_nvm_stringPool_string) poolString;

	/** The sequence of characters which make up the string. */
	sjme_phantom(sjme_charSeq) seq;

	/** Intern based information. */
	struct
	{
		/** The hash of this string. */
		sjme_jint hashCode;

		/** The length of this string. */
		sjme_jint length;
	} intern;
};

struct sjme_jarrayBase
{
	/** Base object. */
	sjme_jobjectBase object;
	
	/** The original array length, for consistency. */
	sjme_atomic(sjme_jint) length;
	
	/** The elements in the array, along with the type and length. */
	sjme_alignPointer sjme_nvm_valueSet e;
};

struct sjme_jweakBase
{
	/** Base object. */
	sjme_jobjectBase object;

	/** Has this been initialized? */
	sjme_atomic(sjme_jint) beenInit;

	/** The object this points to. */
	sjme_atomic(sjme_jobject) pointer;

	/** The ID of the pointer. */
	sjme_atomic(sjme_jint) pointerId;

	/** The reference queue. */
	sjme_atomic(sjme_jobject) queue;
};

/**
 * Returns the size for @link sjme_nvm_valueSet @endlink for the given number of
 * values.
 * 
 * @param extendedType The Java type to use.
 * @param n The number of values.
 * @return The size of the structure.
 */
sjme_jint sjme_nvm_fieldValueSize(
	sjme_attrInValue sjme_extendedTypeId extendedType,
	sjme_attrInPositiveNonZero sjme_jint n);

/**
 * Calculates the identity hash for the given pointer.
 * 
 * @param inTask The context task.
 * @param pointer The pointer to calculate for.
 * @return The resultant identity hash.
 * @since 2025/07/18
 */
sjme_jint sjme_nvm_instance_calcIdentityHash(
	sjme_attrInNotNull sjme_nvm_task inTask,
	sjme_attrInValue void* pointer);
	
/**
 * Counts the given object down.
 * 
 * @param object The object to count down.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_OBJECT ...?
 * @throws SJME_ERROR_NULL_STACK_POINTER ...?
 * @since 2025/07/19
 */
sjme_errorCode sjme_nvm_instance_countDownR(
	sjme_attrInNotNull sjme_jobject object
	SJME_DEBUG_ONLY_COMMA SJME_DEBUG_DECL_FILE_LINE_FUNC_OPTIONAL);
	
/**
 * Counts the given object down.
 * 
 * @param object The object to count down.
 * @return Any resultant error, if any.
 * @since 2025/07/19
 */
#define sjme_nvm_instance_countDown(object) \
	(sjme_nvm_instance_countDownR((object) \
	SJME_DEBUG_ONLY_COMMA SJME_DEBUG_FILE_LINE_FUNC_OPTIONAL))

/**
 * Counts the given object up.
 * 
 * @param object The object to count up.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_OBJECT ...?
 * @throws SJME_ERROR_NULL_STACK_POINTER ...?
 * @since 2025/07/10
 */
sjme_errorCode sjme_nvm_instance_countUpR(
	sjme_attrInNotNull sjme_jobject object
	SJME_DEBUG_ONLY_COMMA SJME_DEBUG_DECL_FILE_LINE_FUNC_OPTIONAL);
	
/**
 * Counts the given object up.
 * 
 * @param object The object to count up.
 * @return Any resultant error, if any.
 * @since 2025/07/10
 */
#define sjme_nvm_instance_countUp(object) \
	(sjme_nvm_instance_countUpR((object) \
	SJME_DEBUG_ONLY_COMMA SJME_DEBUG_FILE_LINE_FUNC_OPTIONAL))

/**
 * Calls the default constructor with the given arguments, this will load the
 * first argument object automatically so it is not needed.
 * 
 * @param contextThread The thread this is being called within.
 * @param outFrame The resultant frame that was entered for the constructor.
 * @param inObject The object to call the default constructor for.
 * @param inDesc The descriptor of the constructor to call.
 * @param argC The argument count.
 * @param argV The argument values.
 * @return Any resultant error, if any.
 * @snce 2025/09/06
 */
sjme_errorCode sjme_nvm_instance_defaultInit(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrOutNullable sjme_nvm_frame* outFrame,
	sjme_attrInNotNull sjme_jobject inObject,
	sjme_attrInNotNull sjme_lpcstr inDesc,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNullable sjme_jvalueTyped* argV);
	
/**
 * The default accessor for normal instance fields.
 * 
 * @param instance The instance to access.
 * @param field The field to access.
 * @param volatileStore Volatile storage, used for scratch space.
 * @return The pointer to the field data directly.
 * @since 2026/10/31
 */
sjme_nvm_value* sjme_nvm_instance_fieldAccessorNI(
	sjme_attrInNotNull sjme_jobject instance,
	sjme_attrInNotNull sjme_jfieldID field,
	sjme_attrInOutNotNull sjme_nvm_valueVolatile* volatileStore);
	
/**
 * The default accessor for normal static fields.
 * 
 * @param instance The instance to access.
 * @param field The field to access.
 * @param volatileStore Volatile storage, used for scratch space.
 * @return The pointer to the field data directly.
 * @since 2026/10/31
 */
sjme_nvm_value* sjme_nvm_instance_fieldAccessorNS(
	sjme_attrInNotNull sjme_jobject instance,
	sjme_attrInNotNull sjme_jfieldID field,
	sjme_attrInOutNotNull sjme_nvm_valueVolatile* volatileStore);
	
/**
 * The default accessor for volatile instance fields.
 * 
 * @param instance The instance to access.
 * @param field The field to access.
 * @param volatileStore Volatile storage, used for scratch space.
 * @return The pointer to the field data directly.
 * @since 2026/10/31
 */
sjme_nvm_value* sjme_nvm_instance_fieldAccessorVI(
	sjme_attrInNotNull sjme_jobject instance,
	sjme_attrInNotNull sjme_jfieldID field,
	sjme_attrInOutNotNull sjme_nvm_valueVolatile* volatileStore);
	
/**
 * The default accessor for volatile static fields.
 * 
 * @param instance The instance to access.
 * @param field The field to access.
 * @param volatileStore Volatile storage, used for scratch space.
 * @return The pointer to the field data directly.
 * @since 2026/10/31
 */
sjme_nvm_value* sjme_nvm_instance_fieldAccessorVS(
	sjme_attrInNotNull sjme_jobject instance,
	sjme_attrInNotNull sjme_jfieldID field,
	sjme_attrInOutNotNull sjme_nvm_valueVolatile* volatileStore);

/**
 * Initializes the field chunk.
 * 
 * @param chunk The chunk to initialize.
 * @param placements The placements to use.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_ILLEGAL_STATE ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/06/21
 */
sjme_errorCode sjme_nvm_instance_initFieldsChunk(
	sjme_attrInNotNull sjme_pointer chunk,
	sjme_attrInNotNull sjme_nvm_jclass_fields* placements);

/**
 * Reads or writes a field based on a stack based value.
 * 
 * @param contextThread The context thread.
 * @param commit The GC commit.
 * @param fieldId The field ID.
 * @param instance The instance to access.
 * @param stackType The stack type.
 * @param isPut If a put operation, @c fieldId is set to @c stackType ,
 * otherwise @c stackType is written with the field value.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_FIELD_NOT_DIRECT If the field is not directly accessible.
 * @throws SJME_ERROR_INVALID_FIELD_TYPE If the field type is not valid.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @throws SJME_ERROR_NULL_STACK_POINTER If the instance is null.
 * @throws SJME_ERROR_OBJECT_MISMATCHED If memory corruption occurred or the
 * object has been garbage collected.
 * @since 2025/06/26
 */
sjme_errorCode sjme_nvm_instance_fieldAccessStack(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInNullable sjme_nvm_frame_gcCommit* commit,
	sjme_attrInNotNull sjme_jfieldID fieldId,
	sjme_attrInNotNull sjme_jobject instance,
	sjme_attrInNotNull sjme_jvalueTyped* stackType,
	sjme_attrInValue sjme_jboolean isPut);
	
/**
 * Enters the object's monitor.
 * 
 * @param contextThread The context thread.
 * @param instance The object instance.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_MONITOR_FORCE_PREEMPT If this instance was locked
 * however the monitor could not be obtained, this will happen in cooperatively
 * threaded modes.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2025/06/22
 */
sjme_errorCode sjme_nvm_instance_monitorEnter(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInNotNull sjme_jobject instance);
	
/**
 * Determines if a monitor is enterable by the current thread, without
 * actually entering it.
 * 
 * This is similar to @code sjme_nvm_instance_monitorIsOwner() @endcode except
 * that if noone owns the monitor, success is returned.
 * 
 * @param contextThread The context thread.
 * @param instance The object instance.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NOT_LOCK_OWNER If the monitor cannot be entered because
 * another thread owns it.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2026/12/06
 */
sjme_errorCode sjme_nvm_instance_monitorEnterable(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInNotNull sjme_jobject instance);

/**
 * Exits the object's monitor.
 * 
 * @param contextThread The context thread.
 * @param instance The object instance.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NOT_LOCK_OWNER If the context thread does not own the
 * lock.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2025/06/22
 */
sjme_errorCode sjme_nvm_instance_monitorExit(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInNotNull sjme_jobject instance);
	
/**
 * Checks if the context thread is the owner of the monitor.
 * 
 * This is similar to @code sjme_nvm_instance_monitorEnterable() @endcode
 * except that if noone owns the monitor, failure is returned.
 * 
 * @param contextThread The thread this is calling from, generally the thread
 * will be checking itself if it owns the monitor however it may be any
 * thread.
 * @param instance The object instance.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NOT_LOCK_OWNER If the context thread does not own the
 * lock.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2026/11/30
 */
sjme_errorCode sjme_nvm_instance_monitorIsOwner(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInNotNull sjme_jobject instance);
	
/**
 * Allocates a new array object.
 * 
 * @param contextThread The thread the allocation is being performed in.
 * @param outObject The resultant type.
 * @param componentType The component type of the array.
 * @param arrayLength The length of the array to allocate.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT If the array type is void.
 * @throws SJME_ERROR_NEGATIVE_ARRAY_SIZE If the array length is negative.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @throws SJME_ERROR_TOO_LARGE If the array is too large.
 * @since 2025/03/17
 */
sjme_errorCode sjme_nvm_instance_objectArrayNewR(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrOutNotNull sjme_jarray* outObject,
	sjme_attrInNotNull sjme_jclass componentType,
	sjme_attrInPositive sjme_jint arrayLength
	SJME_DEBUG_ONLY_COMMA SJME_DEBUG_DECL_FILE_LINE_FUNC_OPTIONAL);
	
/**
 * Allocates a new array object.
 * 
 * @param contextThread The thread the allocation is being performed in.
 * @param outObject The resultant type.
 * @param componentType The component type of the array.
 * @param arrayLength The length of the array to allocate.
 * @return Any resultant error, if any.
 * @since 2025/03/17
 */
#define sjme_nvm_instance_objectArrayNew(contextThread, outObject, \
		componentType, arrayLength) \
	(sjme_nvm_instance_objectArrayNewR((contextThread), (outObject), \
		(componentType), (arrayLength) SJME_DEBUG_ONLY_COMMA \
		SJME_DEBUG_FILE_LINE_FUNC_OPTIONAL))

/**
 * Allocates a new array object.
 * 
 * @param contextThread The thread the allocation is being performed in.
 * @param outObject The resultant type.
 * @param componentType The component type of the array.
 * @param arrayLength The length of the array to allocate.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_NEGATIVE_ARRAY_SIZE ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/03/17
 */
sjme_errorCode sjme_nvm_instance_objectArrayNewTR(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrOutNotNull sjme_jarray* outObject,
	sjme_attrInRange(0, SJME_NUM_BASIC_TYPE_IDS)
	sjme_basicTypeId componentType,
	sjme_attrInPositive sjme_jint arrayLength
	SJME_DEBUG_ONLY_COMMA SJME_DEBUG_DECL_FILE_LINE_FUNC_OPTIONAL);

/**
 * Allocates a new array object.
 * 
 * @param contextThread The thread the allocation is being performed in.
 * @param outObject The resultant type.
 * @param componentType The component type of the array.
 * @param arrayLength The length of the array to allocate.
 * @return Any resultant error, if any.
 * @since 2025/03/17
 */
#define sjme_nvm_instance_objectArrayNewT(contextThread, outObject, \
		componentType, arrayLength) \
	(sjme_nvm_instance_objectArrayNewTR((contextThread), (outObject), \
		(componentType), (arrayLength) \
		SJME_DEBUG_ONLY_COMMA SJME_DEBUG_FILE_LINE_FUNC_OPTIONAL))
	
/**
 * Allocates a new object.
 * 
 * @param contextThread The context thread for the allocation, if a class
 * initialization is required.
 * @param allocSize The allocation size.
 * @param inType The NVM structure type.
 * @param outObject The resultant object.
 * @param inClass The class type to use for the object.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/02/23
 */
sjme_errorCode sjme_nvm_instance_objectNewR(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInNegativeOnePositive sjme_jint allocSize,
	sjme_attrInRange(0, SJME_NVM_NUM_STRUCT) sjme_nvm_structType inType,
	sjme_attrOutNotNull sjme_jobject* outObject,
	sjme_attrInNotNull sjme_jclass inClass
	SJME_DEBUG_ONLY_COMMA SJME_DEBUG_DECL_FILE_LINE_FUNC_OPTIONAL);
	
/**
 * Allocates a new object.
 * 
 * @param contextThread The context thread for the allocation, if a class
 * initialization is required.
 * @param allocSize The allocation size.
 * @param inType The NVM structure type.
 * @param outObject The resultant object.
 * @param inClass The class type to use for the object.
 * @return Any resultant error, if any.
 * @since 2025/02/23
 */
#define sjme_nvm_instance_objectNew(contextThread, allocSize, \
		inType, outObject, inClass) \
	(sjme_nvm_instance_objectNewR((contextThread), (allocSize), \
		(inType), (outObject), (inClass) SJME_DEBUG_ONLY_COMMA \
		SJME_DEBUG_FILE_LINE_FUNC_OPTIONAL))

/**
 * Allocates a bracket based type.
 * 
 * @param contextThread The thread this is allocating within.
 * @param inType The structure type being allocated.
 * @param subType The subtype of the bracket, this is generally for libraries
 * such as ScritchAudio and ScritchUI which have more bracket diversity. If
 * a bracket does not have this distinction, this must be @code -1 @endcode.
 * @param outObject The resultant bracket object.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/06/28
 */
sjme_errorCode sjme_nvm_instance_objectNewBracketR(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInRange(0, SJME_NVM_NUM_STRUCT) sjme_nvm_structType inType,
	sjme_attrInNegativeOnePositive sjme_jint subType,
	sjme_attrOutNotNull sjme_jobject* outObject
	SJME_DEBUG_ONLY_COMMA SJME_DEBUG_DECL_FILE_LINE_FUNC_OPTIONAL);

/**
 * Allocates a bracket based type.
 * 
 * @param contextThread The thread this is allocating within.
 * @param inType The structure type being allocated.
 * @param subType The subtype of the bracket, this is generally for libraries
 * such as ScritchAudio and ScritchUI which have more bracket diversity. If
 * a bracket does not have this distinction, this must be @code -1 @endcode.
 * @param outObject The resultant bracket object.
 * @return Any resultant error, if any.
 * @since 2025/06/28
 */
#define sjme_nvm_instance_objectNewBracket(contextThread, inType, \
	subType, outObject) \
	(sjme_nvm_instance_objectNewBracketR((contextThread), (inType), \
		(subType), \
		(outObject) SJME_DEBUG_ONLY_COMMA SJME_DEBUG_FILE_LINE_FUNC_OPTIONAL))
	
/**
 * Allocates a new object.
 * 
 * @param contextThread The context thread for the allocation, if a class
 * initialization is required.
 * @param allocSize The allocation size.
 * @param inType The NVM structure type.
 * @param outObject The resultant object.
 * @param inClass The class type to use for the object.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/02/23
 */
sjme_errorCode sjme_nvm_instance_objectNewN(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInPositiveNonZero sjme_jint allocSize,
	sjme_attrInRange(0, SJME_NVM_NUM_STRUCT) sjme_nvm_structType inType,
	sjme_attrOutNotNull sjme_jobject* outObject,
	sjme_attrInNotNull sjme_charSeq inClass);
	
/**
 * Allocates a new object.
 * 
 * @param contextThread The context thread for the allocation, if a class
 * initialization is required.
 * @param allocSize The allocation size.
 * @param inType The NVM structure type.
 * @param outObject The resultant object.
 * @param inClass The class type to use for the object.
 * @return Any resultant error, if any.
 * @since 2025/03/09
 */
sjme_errorCode sjme_nvm_instance_objectNewNU(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInPositiveNonZero sjme_jint allocSize,
	sjme_attrInRange(0, SJME_NVM_NUM_STRUCT) sjme_nvm_structType inType,
	sjme_attrOutNotNull sjme_jobject* outObject,
	sjme_attrInNotNull sjme_lpcstr inClass);

/** The object class. */
#define SJME_O_C(obj) \
	(sjme_atomic_g(sjme_jclass, &((obj)->isClass)))

/** The array object class. */
#define SJME_AO_C(arr) \
	SJME_O_C(&arr->object)
	
/*--------------------------------------------------------------------------*/

/* Anti-C++. */
#ifdef __cplusplus
	#ifdef SJME_CXX_SQUIRRELJME_INSTANCE_H
}
		#undef SJME_CXX_SQUIRRELJME_INSTANCE_H
		#undef SJME_CXX_IS_EXTERNED
	#endif /* #ifdef SJME_CXX_SQUIRRELJME_INSTANCE_H */
#endif /* #ifdef __cplusplus */

#endif /* SQUIRRELJME_INSTANCE_H */
