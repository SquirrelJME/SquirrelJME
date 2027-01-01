/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

/**
 * Tasks support.
 * 
 * @file
 * @since 2023/07/29
 */

#ifndef SJME_C_TASK_H
#define SJME_C_TASK_H

#include "sjme/list.h"
#include "sjme/util.h"
#include "sjme/nvm/nvm.h"
#include "sjme/nvm/rom.h"
#include "sjme/nvm/classyVm.h"
#include "sjme/nvm/mleConst.h"
#include "sjme/nvm/mleBrackets.h"

/* Anti-C++. */
#ifdef __cplusplus
	#ifndef SJME_CXX_IS_EXTERNED
		#define SJME_CXX_IS_EXTERNED
		#define SJME_CXX_SQUIRRELJME_TASK_H
extern "C" {
	#endif /* #ifdef SJME_CXX_IS_EXTERNED */
#endif     /* #ifdef __cplusplus */

/*--------------------------------------------------------------------------*/

/**
 * The type of redirection to use for pipes.
 *
 * @since 2023/12/17
 */
typedef enum sjme_nvm_task_pipeRedirectType
{
	/** This is an int based enum. */
	sjme_enumInt(sjme_nvm_task_pipeRedirectType),
	
	/** Discard everything. */
	SJME_NVM_TASK_PIPE_REDIRECT_TYPE_DISCARD = 0,

	/** Store everything into a buffer. */
	SJME_NVM_TASK_PIPE_REDIRECT_TYPE_BUFFER = 1,

	/** Send everything to the terminal. */
	SJME_NVM_TASK_PIPE_REDIRECT_TYPE_TERMINAL = 2,

	/** The number of redirect types. */
	SJME_NVM_TASK_NUM_PIPE_REDIRECT_TYPES
} sjme_nvm_task_pipeRedirectType;

/**
 * The current task status.
 * 
 * @since 2024/09/30
 */
typedef enum sjme_nvm_task_statusType
{
	/** This is an int based enum. */
	sjme_enumInt(sjme_nvm_task_statusType),
	
	/** Task has exited. */
	SJME_NVM_TASK_STATUS_EXITED = 0,
	
	/** Task is alive. */
	SJME_NVM_TASK_STATUS_ALIVE = 1,
	
	/** The number of task statuses. */
	SJME_NVM_TASK_NUM_STATUS_TYPES
} sjme_nvm_task_statusType;

/**
 * Represents the starting state of a thread.
 *
 * @since 2025/01/04
 */
typedef enum sjme_nvm_thread_startType
{
	/** This is an enum based int. */
	sjme_enumInt(sjme_nvm_thread_startType),
	
	/** Thread was never started. */
	SJME_NVM_THREAD_START_NEVER = 0,

	/** Standard thread start. */
	SJME_NVM_THREAD_START_STANDARD = 1,

	/** Thread is in the finishing state, it is stopping execution. */
	SJME_NVM_THREAD_START_FINISHING = 2,

	/** Thread finished execution. */
	SJME_NVM_THREAD_START_FINISHED = 3,

	/** Callback thread which can reach zero frames and not be finished. */
	SJME_NVM_THREAD_START_CALLBACK = 4,

	/** The number of thread start types. */
	SJME_NVM_NUM_THREAD_START_TYPES = 5,
} sjme_nvm_thread_startType;

/** Atomic sjme_nvm_thread_startType . */
#define sjme_atomic_type sjme_nvm_thread_startType
#include "sjme/atomicTemplate.h" /* NOLINT */
	
/**
 * The type of thread status this is.
 * 
 * @since 2024/10/18
 */
typedef enum sjme_nvm_thread_statusType
{
	/** This is an enum based int. */
	sjme_enumInt(sjme_nvm_thread_statusType),
	
	/** Running. */
	SJME_NVM_THREAD_STATUS_RUNNING = 0,
	
	/** Sleeping. */
	SJME_NVM_THREAD_STATUS_SLEEPING = 1,
	
	/** Waiting on a monitor. */
	SJME_NVM_THREAD_STATUS_MONITOR_WAIT = 2,
	
	/** Running explicitly. */
	SJME_NVM_THREAD_STATUS_RUNNING_EXPLICIT = 3,
	
	/** Thread is running, awaiting execution in cooperative threading. */
	SJME_NVM_THREAD_STATUS_RUNNING_NICED = 4,
	
	/** The number of thread statuses. */
	SJME_NVM_THREAD_NUM_STATUS_TYPES = 5,
} sjme_nvm_thread_statusType;

#define sjme_atomic_type sjme_nvm_thread_statusType
#include "sjme/atomicTemplate.h" /* NOLINT */
	
/**
 * Interned task strings.
 *
 * @since 2025/01/25
 */
typedef struct sjme_nvm_taskStringsBase sjme_nvm_taskStringsBase;

/**
 * Interned task strings.
 *
 * @since 2025/01/25
 */
typedef sjme_nvm_taskStringsBase* sjme_nvm_taskStrings;

/**
 * This is called when a frame is waiting for a condition to be met.
 *
 * @param inFrame The frame that is waiting on the condition.
 * @param condition The condition value that was passed in, this may be
 * anything.
 * @param stackPush If the condition should push any value to the stack,
 * then this should be set to a value other than void.
 * @return Any resultant error, if
 * any, @link SJME_ERROR_NOT_MATCHED @endlink means that the condition has not
 * been met yet.
 * @since 2025/10/02
 */
typedef sjme_errorCode (*sjme_nvm_frame_conditionFunc)(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInValue sjme_intPointer condition,
	sjme_attrOutNotNull sjme_jvalueTyped* stackPush);

/** The number of items to store in a current GC commit. */
#define SJME_NVM_FRAME_NUM_GC_COMMIT 4

struct sjme_nvm_frame_gcCommit
{
	/** The objects waiting to be garbage collected. */
	struct
	{
		/** The object that is waiting. */
		sjme_jobject l;

		/** The number of times it should be garbage collected. */
		sjme_jint count;
	} objects[SJME_NVM_FRAME_NUM_GC_COMMIT];

	/** Is this a dynamically allocated commit? */
	sjme_jboolean isDynamic;

	/** The previous commit in the chain. */
	sjme_nvm_frame_gcCommit* prev;

	/** The next commit in the chain if there are more items. */
	sjme_nvm_frame_gcCommit* next;
};

/**
 * The type of GC consideration to make.
 *
 * @since 2025/07/20
 */
typedef enum sjme_nvm_frame_considerGc
{
	/** This is an int based enum. */
	sjme_enumInt(sjme_nvm_frame_considerGc),
	
	/** Do not garbage collect. */
	SJME_NVM_FRAME_CONSIDER_GC_NONE,

	/** Always GC. */
	SJME_NVM_FRAME_CONSIDER_GC_ALWAYS,

	/** Use commit based GC. */
	SJME_NVM_FRAME_CONSIDER_GC_COMMIT,
} sjme_nvm_frame_considerGc;

/**
 * Frame state flags.
 *
 * @since 2025/10/21
 */
typedef enum sjme_nvm_frame_stateFlags
{
	/** This is an int based enum. */
	sjme_enumInt(sjme_nvm_frame_stateFlags),
	
	/** Is this a static initializer? */
	SJME_NVM_FRAME_STATE_INIT_STATIC = SJME_NVM_CLASS_INIT_STATIC,

	/** Is this an instance initializer? */
	SJME_NVM_FRAME_STATE_INIT_INSTANCE = SJME_NVM_CLASS_INIT_INSTANCE,

	/** Is this any static initializer? */
	SJME_NVM_FRAME_STATE_INIT_ANY = SJME_NVM_CLASS_INIT_ANY,
	
	/** Enter synchronization was performed. */
	SJME_NVM_FRAME_STATE_SYNC_ENTER = INT8_C(0x4),

	/** Exit synchronization was performed. */
	SJME_NVM_FRAME_STATE_SYNC_EXIT = INT8_C(0x8),
	
	/** Needs synchronization to occur. */
	SJME_NVM_FRAME_STATE_NEED_SYNC = INT8_C(0x10),
	
	/** Force exception check or pop when ready. */
	SJME_NVM_FRAME_STATE_FORCE_CHECK_OR_POP = INT8_C(0x20),
} sjme_nvm_frame_stateFlags;

/**
 * Checks if the given bits set a flag state for a frame.
 * 
 * @param bits The bits to check.
 * @param x The check to make.
 * @return Boolean of whether the given bit is set.
 * @since 2025/10/21
 */
#define SJME_NVM_FRAME_STATE_IS(bits, x) \
	(((bits) & SJME_TOKEN_PASTE_PP(SJME_NVM_FRAME_STATE_, x)) != 0)

struct sjme_nvm_frameBase
{
	/** Common virtual machine structure. */
	sjme_nvm_commonBase common;

	/** The state this frame is in. */
	sjme_phantom(sjme_nvm) inState;

	/** The thread this frame is in. */
	sjme_phantom(sjme_nvm_thread) inThread;

	/** The task this is in. */
	sjme_phantom(sjme_nvm_task) inTask;

	/** The parent frame. */
	sjme_phantom(sjme_nvm_frame) parent;
	
	/** The current program counter. */
	sjme_pcAddr pc;
	
	/** This class this is currently in. */
	sjme_jclass inClass;

	/** The method ID of the current method. */
	sjme_jmethodID inMethod;
	
	/** The constant pool of this class. */
	sjme_nvm_class_poolInfo pool;

	/** The code this is executing within. */
	sjme_nvm_class_codeInfo inCode;

	/** The instance object or class. */
	sjme_jobject instance;
	
	/** The last PC address. */
	sjme_jint lastPc;

	/** The last IV. */
	sjme_byteCode lastIv;

	/** The ID of this frame, used for JDWP and tracing. */
	sjme_jint id;

	/** Phantom tracepoint reference, for recycling. */
	sjme_phantom(sjme_jbracketTrace) phantomTracePoint;

	/** The index of this frame. */
	sjme_jint index;

	/** Waiting condition. */
	struct
	{
		/** The function to call for the condition. */
		sjme_nvm_frame_conditionFunc function;
	} condition;

	/** Frame state flags. */
	sjme_nvm_frame_stateFlags flags;

	/** The register window. */
	sjme_nvm_store_window* storeWindow;
};

/** List of stack frames. */
SJME_LIST_DECLARE(sjme_nvm_frame, 0);

struct sjme_nvm_task_taskNewConfig
{
	/** Redirection for standard output. */
	sjme_nvm_task_pipeRedirectType stdOut;

	/** Redirection for standard error. */
	sjme_nvm_task_pipeRedirectType stdErr;

	/** The class path to use. */
	sjme_list(sjme_nvm_rom_library)* classPath;

	/** Main class to start in. */
	sjme_lpcstr mainClass;

	/** Main arguments. */
	const sjme_list(sjme_lpcstr)* mainArgs;

	/** System properties. */
	const sjme_list(sjme_lpcstr)* sysProps;
	
	/** The class loader for this task. */
	sjme_nvm_vmClass_loader classLoader;

	/** The classpath is a strong reference. */
	sjme_jboolean strongClassPath;

	/** The belay for the task. */
	sjme_nvm_bootBelayType belay;

	/** Do not optimize. */
	sjme_jboolean noOptimize;
};

struct sjme_nvm_taskStringsBase
{
	/** Common structure details. */
	sjme_nvm_commonBase common;

	/** The interned strings. */
	sjme_list(sjme_jstring)* interns;
};

/**
 * A class that is very commonly used.
 *
 * @since 2025/03/20
 */
typedef enum sjme_nvm_task_commonClassId
{
	/** This is an integer enum. */
	sjme_enumInt(sjme_nvm_task_commonClassId),
	
	/** Null class. */
	SJME_NVM_COMMON_NULL,
	
	/** @code java.lang.ArithmeticException @endcode. */
	SJME_NVM_COMMON_EXCEPTION_ARITHMETIC,
	
	/** @code java.lang.ArrayStoreException @endcode. */
	SJME_NVM_COMMON_EXCEPTION_ARRAY_STORE,
	
	/** @code java.lang.ArrayIndexOutOfBoundsException @endcode. */
	SJME_NVM_COMMON_EXCEPTION_ARRAY_IOOB,

	/** @code java.lang.ClassCastException @endcode . */
	SJME_NVM_COMMON_EXCEPTION_CLASS_CAST,
	
	/** @code java.lang.ClassNotFoundException @endcode . */
	SJME_NVM_COMMON_EXCEPTION_CLASS_NOT_FOUND,

	/** @code java.lang.LinkageError @endcode . */
	SJME_NVM_COMMON_EXCEPTION_LINKAGE_ERROR,
	
	/** @code cc.squirreljme.jvm.mle.exceptions.MLECallError @endcode . */
	SJME_NVM_COMMON_EXCEPTION_MLE_CALL,
	
	/** @code java.lang.NegativeArraySizeException @endcode . */
	SJME_NVM_COMMON_EXCEPTION_NEGATIVE_ARRAY_SIZE,
	
	/** @code java.lang.NullPointerException @endcode . */
	SJME_NVM_COMMON_EXCEPTION_NULL_POINTER,
	
	/** @code java.lang.OutOfMemoryError @endcode . */
	SJME_NVM_COMMON_EXCEPTION_OOM,

	/** @code cc.squirreljme.jvm.mle.brackets.JarPackageBracket @endcode . */
	SJME_NVM_COMMON_JAR_PACKAGE,

	/** @code cc.squirreljme.jvm.mle.brackets.PipeBracket @endcode . */
	SJME_NVM_COMMON_PIPE,
	
	/** @code boolean @endcode . */
	SJME_NVM_COMMON_PRIMITIVE_BOOLEAN,
	
	/** @code byte @endcode . */
	SJME_NVM_COMMON_PRIMITIVE_BYTE,
	
	/** @code char @endcode . */
	SJME_NVM_COMMON_PRIMITIVE_CHARACTER,
	
	/** @code double @endcode . */
	SJME_NVM_COMMON_PRIMITIVE_DOUBLE,
	
	/** @code float @endcode . */
	SJME_NVM_COMMON_PRIMITIVE_FLOAT,
	
	/** @code int @endcode . */
	SJME_NVM_COMMON_PRIMITIVE_INTEGER,
	
	/** @code long @endcode . */
	SJME_NVM_COMMON_PRIMITIVE_LONG,
	
	/** @code short @endcode . */
	SJME_NVM_COMMON_PRIMITIVE_SHORT,
	
	/** @code void @endcode . */
	SJME_NVM_COMMON_PRIMITIVE_VOID,
	
	/** @code java.lang.Boolean @endcode . */
	SJME_NVM_COMMON_BOXED_BOOLEAN,
	
	/** @code java.lang.Byte @endcode . */
	SJME_NVM_COMMON_BOXED_BYTE,
	
	/** @code java.lang.Character @endcode . */
	SJME_NVM_COMMON_BOXED_CHARACTER,
	
	/** @code java.lang.Double @endcode . */
	SJME_NVM_COMMON_BOXED_DOUBLE,
	
	/** @code java.lang.Float @endcode . */
	SJME_NVM_COMMON_BOXED_FLOAT,
	
	/** @code java.lang.Integer @endcode . */
	SJME_NVM_COMMON_BOXED_INTEGER,
	
	/** @code java.lang.Long @endcode . */
	SJME_NVM_COMMON_BOXED_LONG,
	
	/** @code java.lang.Short @endcode . */
	SJME_NVM_COMMON_BOXED_SHORT,

	/** @code java.lang.ref.PhantomReference @endcode . */
	SJME_NVM_COMMON_REFERENCE_PHANTOM,

	/** @code java.lang.ref.SoftReference @endcode . */
	SJME_NVM_COMMON_REFERENCE_SOFT,

	/** @code java.lang.ref.WeakReference @endcode . */
	SJME_NVM_COMMON_REFERENCE_WEAK,

	/**
	 * @code cc.squirreljme.jvm.mle.scritchui.ScritchUnifiedInterface @endcode.
	 */
	SJME_NVM_COMMON_SCRITCH_UI_PROXY,

	/** @code cc.squirreljme.jvm.mle.brackets.TracePointBracket @endcode . */
	SJME_NVM_COMMON_TRACE_POINT,

	/** ScritchUI Base. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_BASE,

	/** ScritchUI Button. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_BUTTON,

	/** ScritchUI Choice. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_CHOICE,

	/** ScritchUI ComboBox. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_COMBOBOX,

	/** ScritchUI Component. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_COMPONENT,

	/** ScritchUI Container. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_CONTAINER,

	/** ScritchUI Label. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_LABEL,

	/** ScritchUI List. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_LIST,

	/** ScritchUI MenuBar. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_MENU_BAR,

	/** ScritchUI Menu. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_MENU,

	/** ScritchUI MenuHasChildren. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_MENU_HAS_CHILDREN,

	/** ScritchUI MenuHasLabel. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_MENU_HAS_LABEL,

	/** ScritchUI MenuHasParent. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_MENU_HAS_PARENT,

	/** ScritchUI MenuItem. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_MENU_ITEM,

	/** ScritchUI MenuKind. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_MENU_KIND,

	/** ScritchUI Paintable. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_PAINTABLE,

	/** ScritchUI Panel. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_PANEL,

	/** ScritchUI Pencil. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_PENCIL,

	/** ScritchUI ProgressBar. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_PROGRESSBAR,

	/** ScritchUI Screen. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_SCREEN,

	/** ScritchUI ScrollBar. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_SCROLLBAR,

	/** ScritchUI ScrollPanel. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_SCROLL_PANEL,

	/** ScritchUI Slider. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_SLIDER,

	/** ScritchUI State. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_STATE,

	/** ScritchUI TextBox. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_TEXTBOX,

	/** ScritchUI Trigger. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_TRIGGER,

	/** ScritchUI View. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_VIEW,

	/** ScritchUI Window. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_WINDOW,
	
	/** @code cc.squirreljme...ScritchSizeSuggestListener @endcode . */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_SIZE_SUGGEST_LISTENER,
	
	/** @code cc.squirreljme...ScritchViewListener @endcode . */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_VIEW_LISTENER,
	
	/** Last ScritchUI type. */
	SJME_NVM_COMMON_SCRITCH_UI_TYPE_LAST,

	/**
	 * The start of very important classes, these are classes which must always
	 * be loaded at runtime. If these get garbage collected and require a
	 * reload, then effectively everything will break as everything depends on
	 * these.
	 */
	SJME_NVM_COMMON_VERY_IMPORTANT,

	/** @code java.lang.Error @endcode . */
	SJME_NVM_COMMON_ERROR,

	/** @code java.lang.Exception @endcode . */
	SJME_NVM_COMMON_EXCEPTION,

	/** @code java.lang.Throwable @endcode . */
	SJME_NVM_COMMON_THROWABLE,

	/** @code java.lang.Runnable @endcode . */
	SJME_NVM_COMMON_RUNNABLE,

	/** @code java.lang.Thread @endcode . */
	SJME_NVM_COMMON_THREAD,
	
	/** @code java.lang.String @endcode . */
	SJME_NVM_COMMON_STRING,
	
	/** @code java.lang.Class @endcode . */
	SJME_NVM_COMMON_CLASS,
	
	/** @code java.lang.Object @endcode . */
	SJME_NVM_COMMON_OBJECT,

	/** @code cc.squirreljme.jvm.mle.brackets.VMThreadBracket @endcode . */
	SJME_NVM_COMMON_VM_THREAD,
	
	/** @code cc.squirreljme.jvm.mle.AtomicShelf @endcode . */
	SJME_NVM_COMMON_MLE_ATOMIC_SHELF,

	/** @code cc.squirreljme.jvm.mle.AudioStreamShelf @endcode . */
	SJME_NVM_COMMON_MLE_AUDIO_STREAM_SHELF,

	/** @code cc.squirreljme.jvm.mle.BucketShelf @endcode . */
	SJME_NVM_COMMON_MLE_BUCKET_SHELF,

	/** @code cc.squirreljme.jvm.mle.DatagramShelf @endcode . */
	SJME_NVM_COMMON_MLE_DATAGRAM_SHELF,

	/** @code cc.squirreljme.jvm.mle.DebugShelf @endcode . */
	SJME_NVM_COMMON_MLE_DEBUG_SHELF,

	/** @code cc.squirreljme.jvm.mle.JarPackageShelf @endcode . */
	SJME_NVM_COMMON_MLE_JAR_PACKAGE_SHELF,

	/** @code cc.squirreljme.jvm.mle.MathAccelShelf @endcode . */
	SJME_NVM_COMMON_MLE_MATH_ACCEL_SHELF,

	/** @code cc.squirreljme.jvm.mle.MathShelf @endcode . */
	SJME_NVM_COMMON_MLE_MATH_SHELF,

	/** @code cc.squirreljme.jvm.mle.MidiShelf @endcode . */
	SJME_NVM_COMMON_MLE_MIDI_SHELF,

	/** @code cc.squirreljme.jvm.mle.NativeArchiveShelf @endcode . */
	SJME_NVM_COMMON_MLE_NATIVE_ARCHIVE_SHELF,

	/** @code cc.squirreljme.jvm.mle.ObjectShelf @endcode . */
	SJME_NVM_COMMON_MLE_OBJECT_SHELF,

	/** @code cc.squirreljme.jvm.mle.PencilFontShelf @endcode . */
	SJME_NVM_COMMON_MLE_PENCIL_FONT_SHELF,

	/** @code cc.squirreljme.jvm.mle.PencilShelf @endcode . */
	SJME_NVM_COMMON_MLE_PENCIL_SHELF,

	/** @code cc.squirreljme.jvm.mle.ReferenceShelf @endcode . */
	SJME_NVM_COMMON_MLE_REFERENCE_SHELF,

	/** @code cc.squirreljme.jvm.mle.ReflectionShelf @endcode . */
	SJME_NVM_COMMON_MLE_REFLECTION_SHELF,

	/** @code cc.squirreljme.jvm.mle.RuntimeShelf @endcode . */
	SJME_NVM_COMMON_MLE_RUNTIME_SHELF,

	/** @code cc.squirreljme.jvm.mle.SocketShelf @endcode . */
	SJME_NVM_COMMON_MLE_SOCKET_SHELF,

	/** @code cc.squirreljme.jvm.mle.StringShelf @endcode . */
	SJME_NVM_COMMON_MLE_STRING_SHELF,

	/** @code cc.squirreljme.jvm.mle.TaskShelf @endcode . */
	SJME_NVM_COMMON_MLE_TASK_SHELF,

	/** @code cc.squirreljme.jvm.mle.TerminalShelf @endcode . */
	SJME_NVM_COMMON_MLE_TERMINAL_SHELF,

	/** @code cc.squirreljme.jvm.mle.ThreadShelf @endcode . */
	SJME_NVM_COMMON_MLE_THREAD_SHELF,

	/** @code cc.squirreljme.jvm.mle.TypeShelf @endcode . */
	SJME_NVM_COMMON_MLE_TYPE_SHELF,

	/** The number of common classes. */
	SJME_NVM_TASK_NUM_COMMON_CLASS
} sjme_nvm_task_commonClassId;

/**
 * Singleton object instances which exist within a task of the virtual machine.
 *
 * @since 2026/09/19
 */
typedef enum sjme_nvm_task_singleton
{
	/** This is an int based enum. */
	sjme_enumInt(sjme_nvm_task_singleton),
	
	/** Null singleton. */
	SJME_NVM_TASK_SINGLETON_NULL,

	/** ScritchUI @code ScritchUnifiedInterface @endcode. */
	SJME_NVM_TASK_SINGLETON_SCRITCHUI,

	/** The number of singletons available. */
	SJME_NVM_TASK_NUM_SINGLETONS,
} sjme_nvm_task_singleton;

/** A list of Jar package brackets. */ 
SJME_LIST_DECLARE(sjme_jbracketJarPackage, 0);
	
/**
 * Globals for the task.
 *
 * @since 2025/02/23
 */
typedef struct sjme_nvm_task_globals
{
	/** The lock for global access. */
	sjme_thread_spinLock lock;

	/** The standard pipes for standard IO. */
	sjme_jbracketPipe stdPipes[SJME_NVM_MLE_NUM_STD_PIPES];

	/** Main class name to start in. */
	sjme_jstring mainClassName;

	/** Main arguments, as objects. */
	sjme_list(sjme_jstring)* mainArgs;

	/** Common classes. */
	sjme_atomic(sjme_jclass) commonClasses[SJME_NVM_TASK_NUM_COMMON_CLASS];

	/** Singleton class instances. */
	sjme_atomic(sjme_jobject) singletons[SJME_NVM_TASK_NUM_SINGLETONS];

	/** The default accessor for fields. */
	sjme_nvm_jfieldAccessFunc accessor[SJME_NVM_NUM_FIELD_ACCESS_TYPE];

	/** Cached @link sjme_jbracketJarPackage @endlink for libraries. */
	sjme_list(sjme_jbracketJarPackage)* jarBrackets;
	
	/** The main thread. */
	sjme_atomic(sjme_nvm_thread) mainThread;

	/** No optimization? */
	sjme_jboolean noOptimize;

	/** The next frame ID for this task, used for JDWP and debugging. */
	sjme_atomic(sjme_jint) nextFrameId;

	/** The identity hashcode generator. */
	sjme_random idHash;

	/** The next sequential ID. */
	sjme_atomic(sjme_jint) sequencedId;

	/** The thread for running ScritchUI events. */
	sjme_atomic(sjme_nvm_thread) scritchUiThread;

	/** The next "unique" atomic tick value. */
	sjme_atomic(sjme_jint) atomicTick;
} sjme_nvm_task_globals;

typedef enum sjme_nvm_task_threadCountType
{
	/** This is an int based enum. */
	sjme_enumInt(sjme_nvm_task_threadCountType),
	
	/** All. */
	SJME_NVM_THREAD_COUNT_ALL = 0,
	
	/** Non-daemon. */
	SJME_NVM_THREAD_COUNT_NORMAL = 1,
	
	/** Daemon. */
	SJME_NVM_THREAD_COUNT_DAEMON = 2,
	
	/** Await terminate. */
	SJME_NVM_THREAD_COUNT_AWAIT_CLEANUP = 3,

	/** Count for the main thread. */
	SJME_NVM_THREAD_COUNT_MAIN = 4,

	/** The number of thread counts. */
	SJME_NVM_THREAD_NUM_COUNT_TYPE = 5,
} sjme_nvm_task_threadCountType;
	
struct sjme_nvm_taskBase
{
	/** The base object for the task. */
	sjme_jobjectBase object;
	
	/** The identifier of this task. */
	sjme_jint id;
	
	/** The state machine which owns this task. */
	sjme_phantom(sjme_nvm) inState;
	
	/** The exit code of the task. */
	sjme_atomic(sjme_jint) exitCode;
	
	/** The current task status. */
	sjme_nvm_task_statusType status;

	/** Task @link sjme_nvm_terminateLevel @endlink level. */
	sjme_atomic(sjme_jint) terminate;

	/** The number of threads based on the count. */
	sjme_atomic(sjme_jint) numThreads[SJME_NVM_THREAD_NUM_COUNT_TYPE];
	
	/** The threads within the current task. */
	sjme_list(sjme_nvm_thread)* threads;
	
	/** The class loader for this specific task. */
	sjme_nvm_vmClass_loader classLoader;

	/** Internal strings for the task. */
	sjme_nvm_taskStrings strings;

	/** Globals for the task. */
	sjme_nvm_task_globals globals;

	/** The task initialization configuration. */
	const sjme_nvm_task_taskNewConfig* initConfig;

	/** Is this the main task. */
	sjme_jboolean isMain;
};

/**
 * Thread flags.
 *
 * @since 2025/10/26
 */
typedef enum sjme_nvm_thread_flags
{
	/* This is an int based enumeration. */
	sjme_enumInt(sjme_nvm_thread_flags),

	/** Is this a daemon thread? */
	SJME_NVM_THREAD_IS_DAEMON = INT32_C(0x0001),

	/**
	 * Explicitly scheduled thread? If this is set then scheduling
	 * system will never consider this thread for scheduling ever.
	 *
	 * Explicit threads cannot sleep, although it is possible for them to
	 * deadlock due to program bugs.
	 */
	SJME_NVM_THREAD_IS_EXPLICIT = INT32_C(0x0002),

	/** Never debug suspend this thread. */
	SJME_NVM_THREAD_NO_DEBUG_SUSPEND = INT32_C(0x0004),
} sjme_nvm_thread_flags;
	
/**
 * Checks if the given thread flag is set.
 * 
 * @param bits The flag bits to check.
 * @param flag The thread flag to check.
 * @return If the flag is set.
 * @since 2025/10/26
 */
#define SJME_NVM_THREAD_CHECK(bits, flag) \
	(((bits) & SJME_TOKEN_PASTE_PP(SJME_NVM_THREAD_, flag)) != 0)
	
/** The priority all threads start with. */
#define SJME_NVM_THREAD_NORM_PRIORITY INT32_C(5)
	
/**
 * The schedule state of a thread.
 * 
 * @since 2026/12/06
 */
typedef struct sjme_nvm_thread_scheduleState
{
	/** The @link sjme_nvm_threadScheduleMode @endlink of this thread? */
	sjme_atomic(sjme_nvm_threadScheduleMode) mode;
	
	/**
	 * The bonus to scheduling if this thread is not sleeping and is ready to
	 * run. This gets @c priority added to it when the thread can run but
	 * is unable to run because a higher priority thread is running. This is
	 * so that 
	 */
	sjme_atomic(sjme_jint) bonus;
	
	/** Waiting on this specific monitor. */
	sjme_atomic(sjme_jobject) monitorWait;
	
#if !defined(SJME_CONFIG_HAS_NO_JLONG_ATOMIC)
	/** Awakens at this specific nanotime, yield is @c INT64_MIN . */
	sjme_atomic(sjme_jlongNative) awakeNanos;
#else
	/** Awakens at this specific nanotime, yield is @c INT64_MIN . */
	sjme_jlong awakeNanos;
#endif
} sjme_nvm_thread_scheduleState;

struct sjme_nvm_threadBase
{
	/** The base object for the thread. */
	sjme_jobjectBase object;
	
	/** The VM state this thread is in. */
	sjme_phantom(sjme_nvm) inState;
	
	/** The owning task. */
	sjme_phantom(sjme_nvm_task) inTask;

	/** The @link sjme_nvm_thread_startType @endlink of the thread. */
	sjme_atomic(sjme_nvm_thread_startType) start;
	
	/** The current thread status. */
	sjme_atomic(sjme_nvm_thread_statusType) status;
	
	/** The wrapper in the front end. */
	sjme_frontEnd frontEnd;

	/** The native thread, if applicable. */
	sjme_atomic(sjme_thread) nativeThread;
	
	/** The name of this thread. */
	sjme_cchar threadName[SJME_BUF_SIZE_THREAD_NAME];
	
	/** The thread ID. */
	sjme_jint threadId;

	/** Is this the main thread? */
	sjme_jboolean isMain;

	/** Has this been initialized? */
	sjme_atomic(sjme_jint) isInitialized;
	
	/** The number of valid frames. */
	sjme_jint numFrames;
	
	/** The stack frames. */
	sjme_list(sjme_nvm_frame)* frames;
	
	/** The schedular state. */
	sjme_nvm_thread_scheduleState schedule;

	/** The value returned from a thread. */
	sjme_jvalueTyped returned;

	/** A @c Throwable which has been thrown. */
	sjme_atomic(sjme_jobject) tossed;

	/** The current frame level that the throwable was tossed at. */
	sjme_atomic(sjme_jint) tossedLevel;

	/** If this thread is interrupted. */
	sjme_atomic(sjme_jint) interrupted;

	/** Thread specific flags. */
	sjme_nvm_thread_flags flags;

	/** The register file for all stack storage. */
	sjme_nvm_store_file* storeFile;
	
	/** The current thread priority. */
	sjme_atomic(sjme_jint) priority;
	
	/** Thread snapshot state. */
	sjme_atomic(sjme_nvm_snapshot_thread) snapshot;
};

/**
 * Stores the state for printing stack traces.
 *
 * @since 2025/07/05
 */
typedef struct sjme_nvm_task_stackTraceState
{
	/** The current index. */
	sjme_jint i;

	/** The instruction ID. */
	sjme_jint instructionId;

	/** The PC index. */
	sjme_jint pc;

	/** The last class. */
	sjme_jclass lastClass;

	/** The current class. */
	sjme_jclass nowClass;

	/** The current code. */
	sjme_nvm_class_codeInfo nowCode;

	/** The current method. */
	sjme_nvm_class_methodInfo nowMethod;
	
	/** The source code line, if it is known. */
	sjme_jint sourceLine;
} sjme_nvm_task_stackTraceState;

/**
 * Returns the @c JarPackageBracket for the given library.
 * 
 * @param contextThread The context thread.
 * @param inLibrary The library to map.
 * @param outBracket The resultant bracket.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/07/06
 */
sjme_errorCode sjme_nvm_task_bracketJarPackage(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInNotNull sjme_nvm_rom_library inLibrary,
	sjme_attrOutNotNull sjme_jbracketJarPackage* outBracket);
	
/**
 * Loads a cached common class.
 * 
 * @param contextThread The context thread.
 * @param commonId The common class ID.
 * @param outClass The resultant class.
 * @param doInit Initialize the target class?
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @since 2025/03/20
 */
sjme_errorCode sjme_nvm_task_commonClass(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInValue sjme_nvm_task_commonClassId commonId,
	sjme_attrOutNotNull sjme_jclass* outClass,
	sjme_attrInValue sjme_jboolean doInit);

/**
 * Loads a cached common class.
 * 
 * @param contextThread The context thread.
 * @param commonId The common class ID.
 * @return The resultant class.
 * @since 2025/03/20
 */
sjme_jclass sjme_nvm_task_commonClassR(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInRange(0, SJME_NVM_TASK_NUM_COMMON_CLASS)
		sjme_nvm_task_commonClassId commonId);

/**
 * Enters a thread frame followed by an explicit execution of that thread.
 * 
 * This effectively is a sequence
 * of @link sjme_nvm_task_threadEnter() @endlink
 * followed by @link sjme_nvm_loop_tickExplicit() @endlink .
 * 
 * @param inThread The thread to enter within.
 * @param methodId The method being called.
 * @param callType The type of call to perform.
 * @param argRCopy The copy of the return value of the call, this is optional.
 * Note that the return value will always be on the parent stack.
 * @param argC The argument count.
 * @param argV Argument values to the call.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_ARGUMENT_TYPE_MISMATCH If this is an instance call
 * and the first argument is not an object type.
 * @throws SJME_ERROR_INVALID_ARGUMENT As one of the called functions above.
 * @throws SJME_ERROR_INVALID_EXPLICIT_NEST Same
 * as @link sjme_nvm_loop_tickExplicit() @endlink .
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @throws SJME_ERROR_NULL_STACK_POINTER If this is an instance call and the
 * first argument is null.
 * @since 2026/12/24
 */
sjme_errorCode sjme_nvm_task_explicitEnter(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInNotNull sjme_jmethodID methodId,
	sjme_attrInRange(0, SJME_NVM_NUM_METHOD_CALL_TYPE)
		sjme_nvm_methodCallType callType,
	sjme_attrInNullable sjme_jvalueTyped* argRCopy,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNullable sjme_jvalueTyped* argV);
	
/**
 * Looks up and then enters a thread frame followed by an explicit execution
 * of that thread.
 * 
 * This effectively is a sequence
 * of @link sjme_nvm_vmMethod_idByNameTypeU() @endlink
 * followed by @link sjme_nvm_task_explicitEnter() @endlink .
 * 
 * @param inThread The thread to enter within.
 * @param inClass The class to execute within.
 * @param instanceType The instance type of the method.
 * @param inName The name of the method.
 * @param inType The type of the method.
 * @param argRCopy The copy of the return value of the call, this is optional.
 * Note that the return value will always be on the parent stack.
 * @param argC The argument count.
 * @param argV Argument values to the call.
 * @return Any resultant error, if any.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2026/12/24
 */
sjme_errorCode sjme_nvm_task_explicitEnterA(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInNotNull sjme_lpcstr inClass,
	sjme_attrInRange(0, SJME_ERROR_INVALID_ARGUMENT)
		sjme_nvm_class_instanceType instanceType,
	sjme_attrInNotNull sjme_lpcstr inName,
	sjme_attrInNotNull sjme_lpcstr inType,
	sjme_attrInNullable sjme_jvalueTyped* argRCopy,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNullable sjme_jvalueTyped* argV);
	
/**
 * Looks up and then enters a thread frame followed by an explicit execution
 * of that thread.
 * 
 * This effectively is a sequence
 * of @link sjme_nvm_vmMethod_idByNameTypeU() @endlink
 * followed by @link sjme_nvm_task_explicitEnter() @endlink .
 * 
 * @param inThread The thread to enter within.
 * @param inClass The class to execute within.
 * @param instanceType The instance type of the method.
 * @param inName The name of the method.
 * @param inType The type of the method.
 * @param argRCopy The copy of the return value of the call, this is optional.
 * Note that the return value will always be on the parent stack.
 * @param argC The argument count.
 * @param argV Argument values to the call.
 * @return Any resultant error, if any.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2026/12/24
 */
sjme_errorCode sjme_nvm_task_explicitEnterA(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInNotNull sjme_lpcstr inClass,
	sjme_attrInRange(0, SJME_NVM_CLASS_NUM_INSTANCE_TYPE)
		sjme_nvm_class_instanceType instanceType,
	sjme_attrInNotNull sjme_lpcstr inName,
	sjme_attrInNotNull sjme_lpcstr inType,
	sjme_attrInNullable sjme_jvalueTyped* argRCopy,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNullable sjme_jvalueTyped* argV);
	
/**
 * Looks up and then enters a thread frame followed by an explicit execution
 * of that thread.
 * 
 * This effectively is a sequence
 * of @link sjme_nvm_vmMethod_idByNameTypeU() @endlink
 * followed by @link sjme_nvm_task_explicitEnter() @endlink .
 * 
 * @param inThread The thread to enter within.
 * @param inClass The class to execute within.
 * @param instanceType The instance type of the method.
 * @param inName The name of the method.
 * @param inType The type of the method.
 * @param argRCopy The copy of the return value of the call, this is optional.
 * Note that the return value will always be on the parent stack.
 * @param argC The argument count.
 * @param argV Argument values to the call.
 * @return Any resultant error, if any.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2026/12/24
 */
sjme_errorCode sjme_nvm_task_explicitEnterC(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInNotNull sjme_jclass inClass,
	sjme_attrInRange(0, SJME_NVM_CLASS_NUM_INSTANCE_TYPE)
		sjme_nvm_class_instanceType instanceType,
	sjme_attrInNotNull sjme_lpcstr inName,
	sjme_attrInNotNull sjme_lpcstr inType,
	sjme_attrInNullable sjme_jvalueTyped* argRCopy,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNullable sjme_jvalueTyped* argV);
	
/**
 * Looks up and then enters a thread frame followed by an explicit execution
 * of that thread.
 * 
 * This effectively is a sequence
 * of @link sjme_nvm_vmMethod_idByNameTypeU() @endlink
 * followed by @link sjme_nvm_task_explicitEnter() @endlink .
 * 
 * @param inThread The thread to enter within.
 * @param commonClass The common class identifier.
 * @param instanceType The instance type of the method.
 * @param inName The name of the method.
 * @param inType The type of the method.
 * @param argRCopy The copy of the return value of the call, this is optional.
 * Note that the return value will always be on the parent stack.
 * @param argC The argument count.
 * @param argV Argument values to the call.
 * @return Any resultant error, if any.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2026/12/24
 */
sjme_errorCode sjme_nvm_task_explicitEnterCC(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInValue sjme_nvm_task_commonClassId commonClass,
		sjme_nvm_class_instanceType instanceType,
	sjme_attrInNotNull sjme_lpcstr inName,
	sjme_attrInNotNull sjme_lpcstr inType,
	sjme_attrInNullable sjme_jvalueTyped* argRCopy,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNullable sjme_jvalueTyped* argV);
	
/**
 * Commits any pending garbage collection.
 * 
 * @param inFrame The frame to commit within.
 * @param commit Any pending garbage collection actions to be committed.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/09/06
 */
sjme_errorCode sjme_nvm_task_frameCommit(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit);

/**
 * Pushes an object to be commited for later garbage collection.
 * 
 * @param contextFrame The frame to push the commit within.
 * @param commit The commit to push into.
 * @param pushObject The object to be pushed.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/09/06
 */
sjme_errorCode sjme_nvm_task_frameCommitPush(
	sjme_attrInNullable sjme_nvm_frame contextFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit,
	sjme_attrInNotNull sjme_jobject pushObject);

/**
 * Emits an exception with the given message.
 * 
 * @param inFrame The frame to emit within.
 * @param commonClass The commit class to emit.
 * @param cause The cause of this exception, this is optional.
 * @param message The message to use for the message.
 * @param ... Any formatted parameters to the message.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT If the common class is invalid.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments, except for cause.
 * @since 2026/01/11
 */
sjme_errorCode sjme_nvm_task_frameEmit(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInValue sjme_nvm_task_commonClassId commonClass,
	sjme_attrInNullable sjme_jthrowable cause,
	sjme_attrInNullable sjme_attrFormatArg sjme_lpcstr message,
	...) sjme_attrFormatOuter(3, 4);

/**
 * Emits an exception with the given message.
 * 
 * @param inFrame The frame to emit within.
 * @param errorCode The error code to emit.
 * @param cause The cause of this exception, this is optional.
 * @param message The message to use for the message.
 * @param ... Any formatted parameters to the message.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT If the error does not map to a common
 * class.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments, except for cause.
 * @since 2026/10/25
 */
sjme_errorCode sjme_nvm_task_frameEmitE(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInValue sjme_errorCode errorCode,
	sjme_attrInNullable sjme_jthrowable cause,
	sjme_attrInNullable sjme_attrFormatArg sjme_lpcstr message,
	...) sjme_attrFormatOuter(3, 4);
	
/**
 * Locates the exception handler to use for exceptions, if one is found then
 * the stack is cleared nad the exception is placed onto the stack.
 * 
 * @param inFrame The frame to find the handler for.
 * @param tossed The tossed throwable.
 * @param handled If this is handled.
 * @param pcNew The PC handler.
 * @param commit The garbage collect commit.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2025/06/29
 */
sjme_errorCode sjme_nvm_task_frameHandler(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_jobject tossed,
	sjme_attrInOutNotNull sjme_jboolean* handled,
	sjme_attrInOutNotNull sjme_nvm_byteCode_pcNew* pcNew,
	sjme_attrInOutNullable sjme_nvm_frame_gcCommit* commit);

/**
 * Clears the entire set of locals for a frame.
 * 
 * @param inFrame The frame to clear.
 * @param commit The GC commit.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/07/10
 */
sjme_errorCode sjme_nvm_task_frameLocalClear(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit);

/**
 * Returns the value of a local variable.
 * 
 * @param inFrame The frame to read the local from.
 * @param typeId The type to read.
 * @param localIndex The index of the local.
 * @param outValue The output value.
 * @param outInfo Optional slot information for the local variable, this
 * may be @code NULL @endcode.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_LOCAL_INDEX_INVALID ...?
 * @throws SJME_ERROR_LOCAL_INVALID_READ ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/07/18
 */
sjme_errorCode sjme_nvm_task_frameLocalGet(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInRange(0, SJME_NUM_JAVA_TYPE_IDS) sjme_javaTypeId typeId,
	sjme_attrInPositive sjme_jint localIndex,
	sjme_attrInNotNull sjme_jvalueTyped* outValue,
	sjme_attrOutNullable sjme_nvm_store_slotInfo* outInfo);

/**
 * Pushes the specified local to the stack.
 * 
 * @param inFrame The frame to push the local to the stack from.
 * @param commit The GC commit.
 * @param typeId The type of local to push.
 * @param localIndex The index of the local.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/02/12
 */
sjme_errorCode sjme_nvm_task_frameLocalPush(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit,
	sjme_attrInValue sjme_javaTypeId typeId,
	sjme_attrInPositive sjme_jint localIndex);
	
/**
 * Sets the value of a local variable within a frame using the local variable
 * index, which is the same as the Java index.
 * 
 * @param inFrame The frame to set the value in.
 * @param commit The GC commit.
 * @param localIndex The local index to set.
 * @param inValue The value to set.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @throws SJME_ERROR_STACK_OVERFLOW ...?
 * @since 2025/01/04
 */
sjme_errorCode sjme_nvm_task_frameLocalSetL(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNullable sjme_nvm_frame_gcCommit* commit,
	sjme_attrInPositive sjme_jint localIndex,
	sjme_attrInNotNull const sjme_jvalueTyped* inValue);
	
/**
 * Obtains the given frame pool.
 * 
 * @param inFrame The frame to get a pool entry from.
 * @param poolIndex The pool index to read.
 * @param outEntry The resultant entry.
 * @param inType The first type to obtain, @c 0 is the end.
 * @param inTypeB The second type to obtain, @c 0 is the end.
 * @param ... The subsequent types to obtain, @c 0 is the end.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_CLASS_POOL_INDEX ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @throws SJME_ERROR_WRONG_CLASS_POOL_INDEX_TYPE ...?
 * @since 2025/01/10
 */
sjme_errorCode sjme_nvm_task_framePool(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInPositiveNonZero sjme_jint poolIndex,
	sjme_attrOutNotNull sjme_nvm_class_poolEntry** outEntry,
	sjme_attrInRange(0, SJME_NUM_CLASS_POOL_TYPE)
		sjme_nvm_class_poolType inType,
	sjme_attrInRange(0, SJME_NUM_CLASS_POOL_TYPE)
		sjme_nvm_class_poolType inTypeB,
	...);

/**
 * Clears the entire stack for a frame.
 * 
 * @param inFrame The frame to clear.
 * @param commit The GC commit.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/06/29
 */
sjme_errorCode sjme_nvm_task_frameStackClear(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit);
	
/**
 * Peeks a single value from the top of the stack.
 * 
 * @param inFrame The frame to pop from.
 * @param typeId The type ID to pop, if this
 * is @link SJME_NUM_JAVA_TYPE_IDS @endlink then this will disregard the type.
 * @param outValue The resultant value.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_STACK_INVALID_READ ...?
 * @since 2025/02/17
 */
sjme_errorCode sjme_nvm_task_frameStackPeek(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInRange(0, SJME_NUM_JAVA_TYPE_IDS) sjme_javaTypeId typeId,
	sjme_attrInNotNull sjme_jvalueTyped* outValue);

/**
 * Pops a value from the top of the stack.
 * 
 * @param inFrame The frame to pop from.
 * @param typeId The type ID to pop.
 * @param commit The commit to the garbage collector when the value is no
 * longer needed.
 * @param outValue The resultant value.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @throws SJME_ERROR_STACK_INVALID_READ ...?
 * @since 2025/02/16
 */
sjme_errorCode sjme_nvm_task_frameStackPop(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInRange(0, SJME_NUM_JAVA_TYPE_IDS) sjme_javaTypeId typeId,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit,
	sjme_attrInNotNull sjme_jvalueTyped* outValue);

/**
 * Pops multiple values from the stack and places their values into the given
 * typed values.
 * 
 * @param inFrame The frame to pop from.
 * @param commit The commit to the garbage collector when the value is no
 * longer needed.
 * @param argC The number of values to pop.
 * @param argT The types of values to pop.
 * @param argV The resultant values which were popped.
 * @return Any resultant errors, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/02/13
 */
sjme_errorCode sjme_nvm_task_frameStackPopA(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNotNullBuf(argC) sjme_javaTypeId* argT,
	sjme_attrInNotNullBuf(argC) sjme_jvalueTyped* argV);
	
/**
 * Pushes the given value to the stack.
 * 
 * @param inFrame The frame to push to.
 * @param commit The GC commit.
 * @param inValue The value being pushed.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @throws SJME_ERROR_STACK_OVERFLOW ...?
 * @since 2025/01/11
 */
sjme_errorCode sjme_nvm_task_frameStackPush(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit,
	sjme_attrInNotNull sjme_jvalueTyped* inValue);
	
/**
 * Pushes the given class, named by the pool string, to the stack.
 * 
 * @param inFrame The frame to push to.
 * @param commit The GC commit.
 * @param inClassName The name of the class to push.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/01/11
 */
sjme_errorCode sjme_nvm_task_frameStackPushClassPD(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit,
	sjme_attrInNotNull sjme_nvm_stringPool_string inClassName);
	
/**
 * Pushes the given string pool string to the stack.
 * 
 * @param inFrame The frame to push into the stack for.
 * @param commit The GC commit.
 * @param inString The string value being pushed.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/01/11
 */
sjme_errorCode sjme_nvm_task_frameStackPushStringP(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_gcCommit* commit,
	sjme_attrInNotNull sjme_nvm_stringPool_string inString);

/**
 * Returns the top of the stack, its type and value.
 * 
 * @param inFrame The frame to get the top of.
 * @param depth The depth from the stack top.
 * @param bySlots If @link SJME_JNI_TRUE @endlink , then the depth will be
 * by slots rather than by types, that is @c long and @c double count
 * as @c 2 depth rather than @c 1 . Otherwise, this will go by type.
 * @param outValue The resultant value.
 * @param outInfo Optional copy of the found slot's storage information, this
 * may be @code NULL @endcode.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT If the depth is negative.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @throws SJME_ERROR_STACK_INVALID_READ If depth is by slot and the resultant
 * slot is a wide marker.
 * @throws SJME_ERROR_STACK_UNDERFLOW If the depth goes past the bottom of the
 * stack.
 * @since 2025/02/24
 */
sjme_errorCode sjme_nvm_task_frameStackTop(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInPositive sjme_jint depth,
	sjme_attrInValue sjme_jboolean bySlots,
	sjme_attrOutNotNull sjme_jvalueTyped* outValue,
	sjme_attrOutNullable sjme_nvm_store_slotInfo* outInfo);

/**
 * Specifies that the given frame should wait for the given condition to be
 * met before execution can continue.
 * 
 * @param inFrame The frame that is waiting for the condition.
 * @param conditionFunc The condition function to wait on.
 * @param timeout The timeout before the condition will expire, if this
 * is @c -1 then this will wait forever.
 * @param value The condition parameter, this may be anything. 
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT If the timeout is negative.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2025/10/02
 */
sjme_errorCode sjme_nvm_task_frameWaitFor(
	sjme_attrInNotNull sjme_nvm_frame inFrame,
	sjme_attrInNotNull sjme_nvm_frame_conditionFunc conditionFunc,
	sjme_attrInNegativeOnePositive sjme_jint timeout,
	sjme_attrInValue sjme_intPointer value);
	
/**
 * Prints the stack trace for a thread using the standard compact SquirrelJME
 * style stack traces.
 * 
 * @param inThread The thread to print the trace for.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/02/16
 */
sjme_errorCode sjme_nvm_task_stackTraceThread(
	sjme_attrInNotNull sjme_nvm_thread inThread);

/**
 * Prints the stack trace for a throwable using the standard compact
 * SquirrelJME style stack traces.
 *
 * @param contextThread The context thread.
 * @param inThrowable The throwable to print the trace for.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_CLASS_CAST ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/07/05
 */
sjme_errorCode sjme_nvm_task_stackTraceThrowable(
	sjme_attrInNotNull sjme_nvm_thread contextThread,
	sjme_attrInNotNull sjme_jthrowable inThrowable);

/**
 * Enters the actual main for this task.
 * 
 * @param inTask The task to enter main for.
 * @param outThread The optional output thread.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/07/15
 */
sjme_errorCode sjme_nvm_task_taskEnterMain(
	sjme_attrInNotNull sjme_nvm_task inTask,
	sjme_attrOutNullable sjme_nvm_thread* outThread);
	
/**
 * Starts the task.
 *
 * @param inState The input state.
 * @param initConfig The start configuration for this task.
 * @param outTask The resultant task.
 * @return Any error state.
 * @since 2023/12/17
 */
sjme_errorCode sjme_nvm_task_taskNew(
	sjme_attrInNotNull sjme_nvm inState,
	sjme_attrInNotNull const sjme_nvm_task_taskNewConfig* initConfig,
	sjme_attrOutNullable sjme_nvm_task* outTask);

/**
 * Deletes the given thread from the schedule, this does not place it in
 * unscheduled.
 * 
 * @param inState The task to delete from.
 * @param inThread The thread to delete from the schedule.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/06/29
 */
sjme_errorCode sjme_nvm_task_taskScheduleDelete(
	sjme_attrInNotNull sjme_nvm inState,
	sjme_attrInNotNull sjme_nvm_thread inThread);
	
/**
 * Schedules the given thread for execution.
 * 
 * @param inState The virtual machine state.
 * @param inThread The thread to schedule.
 * @return Any resultant error.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/01/06
 */
sjme_errorCode sjme_nvm_task_taskScheduleIn(
	sjme_attrInNotNull sjme_nvm inState,
	sjme_attrInNotNull sjme_nvm_thread inThread);

/**
 * Returns the next scheduled thread.
 * 
 * @param inState The input state.
 * @param runThread The resultant thread.
 * @param isTerminated Is the virtual machine terminated?
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/06/29
 */
sjme_errorCode sjme_nvm_task_taskScheduleNext(
	sjme_attrInNotNull sjme_nvm inState,
	sjme_attrOutNotNull sjme_nvm_thread* runThread,
	sjme_attrOutNotNull sjme_jboolean* isTerminated);
	
/**
 * Un-schedules the given thread so that it does not execute but enters
 * a resting mode.
 * 
 * @param inState The virtual machine state.
 * @param inThread The thread to un-schedule.
 * @param monitorWait If this is scheduling out because of a monitor then
 * this will be non-null.
 * @param msResting The time to spend resting at the minimum, if zero then
 * this is just a yield and the thread will wake back up as soon as possible.
 * @param nsResting The time to spend resting at the minimum in nanoseconds,
 * if this and @c msResting are zero this is a yield.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2025/06/29
 */
sjme_errorCode sjme_nvm_task_taskScheduleOut(
	sjme_attrInNotNull sjme_nvm inState,
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInNullable sjme_jobject monitorWait,
	sjme_attrInPositive sjme_jint msResting,
	sjme_attrInPositive sjme_jint nsResting);

/**
 * Determines if the given thread can be scheduled.
 * 
 * @param inState The input state.
 * @param inThread If the thread can be scheduled.
 * @param isRunning Is this running?
 * @return Any resultant error, if any.
 * @since 2025/06/29
 */
sjme_errorCode sjme_nvm_task_taskScheduleYes(
	sjme_attrInNotNull sjme_nvm inState,
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrOutNotNull sjme_jboolean* isRunning);

/**
 * Emits an exception with the given message.
 * 
 * @param inThread The thread to emit within.
 * @param commonClass The commit class to emit.
 * @param cause The cause of this exception, this is optional.
 * @param message The message to use for the message.
 * @param ... Any formatted parameters to the message.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT If the common class is not a throwable.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2025/09/06
 */
sjme_errorCode sjme_nvm_task_threadEmit(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInValue sjme_nvm_task_commonClassId commonClass,
	sjme_attrInNullable sjme_jthrowable cause,
	sjme_attrInNullable sjme_attrFormatArg sjme_lpcstr message,
	...) sjme_attrFormatOuter(3, 4);
	
/**
 * Emits an exception with the given message.
 * 
 * @param inThread The thread to emit within.
 * @param errorCode The error code to emit.
 * @param cause The cause of this exception, this is optional.
 * @param message The message to use for the message.
 * @param ... Any formatted parameters to the message.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT If the common class is not a throwable.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2025/09/06
 */
sjme_errorCode sjme_nvm_task_threadEmitE(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInValue sjme_errorCode errorCode,
	sjme_attrInNullable sjme_jthrowable cause,
	sjme_attrInNullable sjme_attrFormatArg sjme_lpcstr message,
	...) sjme_attrFormatOuter(3, 4);
	
/**
 * Emits an exception with the given message.
 * 
 * @param inThread The thread to emit within.
 * @param errorCode The error code to emit.
 * @param cause The cause of this exception, this is optional.
 * @param message The message to use for the message.
 * @param args Any formatted parameters to the message.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT If the error does not map to a common
 * class.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2026/10/25
 */
sjme_errorCode sjme_nvm_task_threadEmitEV(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInValue sjme_errorCode errorCode,
	sjme_attrInNullable sjme_jthrowable cause,
	sjme_attrInNullable sjme_attrFormatArg sjme_lpcstr message,
	va_list args);

/**
 * Emits an exception with the given message.
 * 
 * @param inThread The thread to emit within.
 * @param commonClass The commit class to emit.
 * @param cause The cause of this exception, this is optional.
 * @param message The message to use for the message.
 * @param args Any formatted parameters to the message.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT If the common class is not a throwable.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2026/01/11
 */
sjme_errorCode sjme_nvm_task_threadEmitV(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInValue sjme_nvm_task_commonClassId commonClass,
	sjme_attrInNullable sjme_jthrowable cause,
	sjme_attrInNullable sjme_attrFormatArg sjme_lpcstr message,
	sjme_attrInValue va_list args);

/**
 * Enters a frame for the given exact method within the thread.
 * 
 * @param inThread The thread to enter within.
 * @param outFrame The resultant frame.
 * @param inMethod The method being called.
 * @param callType The type of call to perform.
 * @param argC The argument count.
 * @param argV Argument values to the call.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_ARGUMENT_COUNT_MISMATCH ...?
 * @throws SJME_ERROR_ARGUMENT_TYPE_MISMATCH ...?
 * @throws SJME_ERROR_CLASS_CHANGED ...?
 * @throws SJME_ERROR_ILLEGAL_STATE ...?
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_INVALID_THREAD_STATE ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @throws SJME_ERROR_PURE_VIRTUAL_CALL ...?
 * @throws SJME_ERROR_UNBOUND_METHOD ...?
 * @since 2024/10/19
 */
sjme_errorCode sjme_nvm_task_threadEnter(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrOutNotNull sjme_nvm_frame* outFrame,
	sjme_attrInNotNull sjme_jmethodID inMethod,
	sjme_attrInRange(0, SJME_NVM_NUM_METHOD_CALL_TYPE)
		sjme_nvm_methodCallType callType,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNullable sjme_jvalueTyped* argV);

/**
 * Enters a frame within the thread.
 * 
 * @param inThread The thread to enter within.
 * @param outFrame The resultant frame.
 * @param inClass The class to execute within.
 * @param instanceType The instance type of the method.
 * @param inName The name of the method.
 * @param inType The type of the method.
 * @param argC The argument count.
 * @param argV Argument values to the call.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_ILLEGAL_STATE ...?
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2024/10/19
 */
sjme_errorCode sjme_nvm_task_threadEnterA(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrOutNotNull sjme_nvm_frame* outFrame,
	sjme_attrInNotNull sjme_lpcstr inClass,
	sjme_attrInRange(0, SJME_ERROR_INVALID_ARGUMENT)
		sjme_nvm_class_instanceType instanceType,
	sjme_attrInNotNull sjme_lpcstr inName,
	sjme_attrInNotNull sjme_lpcstr inType,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNullable sjme_jvalueTyped* argV);

/**
 * Enters a frame within the thread.
 * 
 * @param inThread The thread to enter within.
 * @param outFrame The resultant frame.
 * @param inClass The class to execute within.
 * @param instanceType The instance type of the method.
 * @param inName The name of the method.
 * @param inType The type of the method.
 * @param argC The argument count.
 * @param argV Argument values to the call.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2024/10/19
 */
sjme_errorCode sjme_nvm_task_threadEnterC(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrOutNotNull sjme_nvm_frame* outFrame,
	sjme_attrInNotNull sjme_jclass inClass,
	sjme_attrInRange(0, SJME_ERROR_INVALID_ARGUMENT)
		sjme_nvm_class_instanceType instanceType,
	sjme_attrInNotNull sjme_charSeq inName,
	sjme_attrInNotNull sjme_charSeq inType,
	sjme_attrInPositive sjme_jint argC,
	sjme_attrInNullable sjme_jvalueTyped* argV);
	
/**
 * Returns the next empty frame at the top of the stack, this does not
 * increment the frame count.
 * 
 * @param inThread The thread to get the next frame for.
 * @param outFrame The resultant frame.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/01/04
 */
sjme_errorCode sjme_nvm_task_threadFrameNext(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrOutNotNull sjme_nvm_frame* outFrame);

/**
 * Initializes a thread within the given task.
 *
 * @param inTask The task the thread exists in.
 * @param inThread The thread to be initialized.
 * @param threadName The name of the new thread.
 * @return On any errors, if any.
 * @throws SJME_ERROR_INVALID_THREAD_STATE ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2026/10/05
 */
sjme_errorCode sjme_nvm_task_threadInit(
	sjme_attrInNotNull sjme_nvm_task inTask,
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInNotNull sjme_lpcstr threadName);

/**
 * Interrupts the given thread.
 * 
 * @param inThread The thread to interrupt.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/10/02
 */
sjme_errorCode sjme_nvm_task_threadInterrupt(
	sjme_attrInNotNull sjme_nvm_thread inThread);

/**
 * Checks if the given thread is in the interrupt state, then optionally
 * clears it.
 * 
 * @param inThread The thread to check if interrupted.
 * @param clear If the interrupt signal should be cleared.
 * @return Any resultant error, if any, interrupted threads
 * will be @link SJME_ERROR_INTERRUPTED @endlink.
 * @throws SJME_ERROR_INTERRUPTED If this thread was interrupted.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2025/10/02
 */
sjme_errorCode sjme_nvm_task_threadInterruptCheck(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrInValue sjme_jboolean clear);
	
/**
 * Leaves a frame of execution.
 * 
 * @param inThread The thread which is leaving a thread.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_THREAD_STATE ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @throws SJME_ERROR_UNCAUGHT_EXCEPTION ...?
 * @since 2025/02/24
 */
sjme_errorCode sjme_nvm_task_threadLeave(
	sjme_attrInNotNull sjme_nvm_thread inThread);
	
/**
 * Creates a new thread within the given task.
 * 
 * @param inTask The task to create the thread in.
 * @param outThread The resultant thread.
 * @param threadName The name of the new thread.
 * @param isMain Is this the main thread? If a main thread already exists
 * then this parameter will have no effect.
 * @param isCallback Is this a callback thread?
 * @return On any errors, if any.
 * @throws SJME_ERROR_INVALID_THREAD_STATE ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2024/10/15
 */
sjme_errorCode sjme_nvm_task_threadNew(
	sjme_attrInNotNull sjme_nvm_task inTask,
	sjme_attrOutNotNull sjme_nvm_thread* outThread,
	sjme_attrInNotNull sjme_lpcstr threadName,
	sjme_attrInValue sjme_jboolean isMain,
	sjme_attrInValue sjme_jboolean isCallback);

/**
 * Starts the specified thread.
 * 
 * @param inThread The thread to start. 
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_THREAD_STATE ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2024/10/15
 */
sjme_errorCode sjme_nvm_task_threadStart(
	sjme_attrInNotNull sjme_nvm_thread inThread);

/**
 * Loads the given character sequence as a string object.
 * 
 * @param inThread The context thread to load as the string requires
 * initialization.
 * @param outString The resultant string object.
 * @param isIntern Should this be interned?
 * @param refString The referring string pool string, if applicable.
 * @param inSeq The input sequence.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/01/25
 */
sjme_errorCode sjme_nvm_task_threadStringValueOfCS(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrOutNotNull sjme_jstring* outString,
	sjme_attrInValue sjme_jboolean isIntern,
	sjme_attrInNullable sjme_nvm_stringPool_string refString,
	sjme_attrInNotNull sjme_charSeq inSeq);
	
/**
 * Loads the given string pool string as a string object.
 * 
 * @param inThread The context thread to load as the string requires
 * initialization.
 * @param outString The resultant string object.
 * @param inPool The pooled string to load.
 * @return Any resultant error.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2025/01/11
 */
sjme_errorCode sjme_nvm_task_threadStringValueOfP(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrOutNotNull sjme_jstring* outString,
	sjme_attrInNotNull sjme_nvm_stringPool_string inPool);
	
/**
 * Loads the given UTF string as a string object.
 * 
 * @param inThread The context thread to load as the string requires
 * initialization.
 * @param outString The resultant string object.
 * @param isIntern Should this be interned?
 * @param inUtf The input UTF string.
 * @return Any resultant error, if any.
 * @since 2025/03/07
 */
sjme_errorCode sjme_nvm_task_threadStringValueOfUtf(
	sjme_attrInNotNull sjme_nvm_thread inThread,
	sjme_attrOutNotNull sjme_jstring* outString,
	sjme_attrInValue sjme_jboolean isIntern,
	sjme_attrInNotNull sjme_lpcstr inUtf);

/** Frame thread. */
#define SJME_F_T(frame) \
	sjme_atomic_g(sjme_nvm_thread, &(frame)->inThread)

/** Frame task. */
#define SJME_F_K(frame) \
	sjme_atomic_g(sjme_nvm_task, &(frame)->inTask)

/** Frame classloader. */
#define SJME_F_CL(frame) \
	(sjme_atomic_g(sjme_nvm_task, &(frame)->inTask)->classLoader)

/** Frame state. */
#define SJME_F_S(frame) \
	sjme_atomic_g(sjme_nvm, &SJME_F_K(frame)->inState)

/** Thread state. */
#define SJME_T_S(thread) \
	sjme_atomic_g(sjme_nvm, &(thread)->inState)

/** Thread task. */
#define SJME_T_K(thread) \
	sjme_atomic_g(sjme_nvm_task, &(thread)->inTask)

/** Thread classloader. */
#define SJME_T_CL(thread) \
	(sjme_atomic_g(sjme_nvm_task, &(thread)->inTask)->classLoader)
	
/** Class info. */
#define SJME_CL_I(classy) \
	(sjme_atomic_g(sjme_nvm_class_info, &(classy)->info))
	
/*--------------------------------------------------------------------------*/

/* Anti-C++. */
#ifdef __cplusplus
	#ifdef SJME_CXX_SQUIRRELJME_TASK_H
}
		#undef SJME_CXX_SQUIRRELJME_TASK_H
		#undef SJME_CXX_IS_EXTERNED
	#endif /* #ifdef SJME_CXX_SQUIRRELJME_TASK_H */
#endif     /* #ifdef __cplusplus */

#endif /* SQUIRRELJME_TASK_H */
