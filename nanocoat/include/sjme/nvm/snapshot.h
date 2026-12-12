/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

/**
 * NPS Snapshot generation.
 * 
 * @since 2026/12/05
 */

#ifndef SJME_C_SQUIRRELJME_SNAPSHOT_H
#define SJME_C_SQUIRRELJME_SNAPSHOT_H

#include "sjme/config.h"
#include "sjme/error.h"
#include "sjme/native.h"
#include "sjme/path.h"
#include "sjme/stdTypes.h"
#include "sjme/stream.h"
#include "sjme/list.h"

/* Anti-C++. */
#ifdef __cplusplus
#ifndef SJME_CXX_IS_EXTERNED
#define SJME_CXX_IS_EXTERNED
#define SJME_CXX_SQUIRRELJME_SNAPSHOT_H

extern "C"
{
#endif /* #ifdef SJME_CXX_IS_EXTERNED */
#endif /* #ifdef __cplusplus */
	
/*--------------------------------------------------------------------------*/

/**
 * Stores the current snapshot state.
 * 
 * @since 2026/12/05
 */
typedef struct sjme_nvm_snapshotBase sjme_nvm_snapshotBase;
	
/**
 * Stores the current snapshot state.
 * 
 * @since 2026/12/05
 */
typedef sjme_nvm_snapshotBase* sjme_nvm_snapshot;
	
/**
 * Stores the snapshot state for a given thread.
 * 
 * @since 2026/12/06
 */
typedef struct sjme_nvm_snapshot_threadBase sjme_nvm_snapshot_threadBase;
	
/**
 * Stores the snapshot state for a given thread.
 * 
 * @since 2026/12/06
 */
typedef sjme_nvm_snapshot_threadBase* sjme_nvm_snapshot_thread;
	
/** List of snapshot threads. */
SJME_LIST_DECLARE(sjme_nvm_snapshot_thread, 0);
	
/**
 * A single key within the snapshot.
 * 
 * @since 2026/12/11
 */
typedef struct sjme_nvm_snapshot_key
{
	/** The name of this class. */
	sjme_cchar className[SJME_BUF_SIZE_SYMBOL];
	
	/** The hash for the class name. */
	sjme_jint classNameHash;
	
	/** The name of the method. */
	sjme_cchar methodName[SJME_BUF_SIZE_SYMBOL];
	
	/** The hash for the method name. */
	sjme_jint methodNameHash;
	
	/** The type of the method. */
	sjme_cchar methodType[SJME_BUF_SIZE_SYMBOL];
	
	/** The hash for the method type. */
	sjme_jint methodTypeHash;
} sjme_nvm_snapshot_key;
	
struct sjme_nvm_snapshotBase
{
	/** The lock for this snapshot. */
	sjme_thread_spinLock lock;
	
	/** The allocation pool to use. */
	sjme_alloc_pool allocPool;
	
	/** The native abstraction layer to use for timing. */
	const sjme_nal* nal;
	
	/** The time to get the current monotonic nanoseconds. */
	sjme_nal_nanoTimeFunc nanoTime;
	
	/** The path to write to. */
	sjme_path writePath;
	
	/** Threads which are being snapshotted. */
	sjme_list(sjme_nvm_snapshot_thread)* threads;
	
	/** The next logical thread ID. */
	sjme_atomic(sjme_jint) nextLogicalId;
};
	
struct sjme_nvm_snapshot_threadBase
{
	/** The native abstraction layer to use for timing. */
	const sjme_nal* nal;
	
	/** The time to get the current monotonic nanoseconds. */
	sjme_nal_nanoTimeFunc nanoTime;
	
	/** The name of the current thread. */
	sjme_cchar threadName[SJME_BUF_SIZE_SYMBOL];
	
	/** The numeric thread identifier. */
	sjme_jint threadId;
	
	/** The logical thread identifier. */
	sjme_jint logicalId;
};
	
/** All snapshots are objects. */
#define SJME_TYPEOF_BASIC_sjme_nvm_snapshot \
	SJME_TYPEOF_BASIC_sjme_jobject
	
/** All snapshots threads are objects. */
#define SJME_TYPEOF_BASIC_sjme_nvm_snapshot_thread \
	SJME_TYPEOF_BASIC_sjme_jobject

#define sjme_atomic_type sjme_nvm_snapshot
#include "sjme/atomicTemplate.h" /* NOLINT */

#define sjme_atomic_type sjme_nvm_snapshot_thread
#include "sjme/atomicTemplate.h" /* NOLINT */
	
/*--------------------------------------------------------------------------*/
	
#if defined(SQUIRRELJME_ENABLE_NPS_SNAPSHOTS)

/*--------------------------------------------------------------------------*/
	
/**
 * Allocates a new snapshot.
 * 
 * @param allocPool The allocation pool to use.
 * @param nal The native abstraction layer to use, if not the default.
 * @param nanoTime Optional alternative to obtain the monotonic clock.
 * @param inPath The path of the snapshot file, if @c NULL then this will
 * be @code squirreljme.nps @endcode .
 * @param outSnapshot The resultant snapshot.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2026/12/09
 */
sjme_errorCode sjme_nvm_snapshot_new(
	sjme_attrInNotNull sjme_alloc_pool allocPool,
	sjme_attrInNullable const sjme_nal* nal,
	sjme_attrInNullable sjme_nal_nanoTimeFunc nanoTime,
	sjme_attrInNullable sjme_lpcstr inPath,
	sjme_attrOutNotNull sjme_nvm_snapshot* outSnapshot);
	
/**
 * Enters a frame within a thread being profiled.
 * 
 * @param snapshotThread The thread being profiled.
 * @param inNanos The current time, if this is @c NULL then it is derived
 * from the current NAL.
 * @param inClass The class being entered.
 * @param inMethodName The method name being entered.
 * @param inMethodType The method type being entered.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2026/12/06
 */
sjme_errorCode sjme_nvm_snapshot_threadEnter(
	sjme_attrInNotNull sjme_nvm_snapshot_thread snapshotThread,
	sjme_attrInNullable const sjme_jlong* inNanos,
	sjme_attrInNotNull sjme_lpcstr inClass,
	sjme_attrInNotNull sjme_lpcstr inMethodName,
	sjme_attrInNotNull sjme_lpcstr inMethodType);
	
/**
 * Exits the current frame in a thread being profiled.
 * 
 * @param snapshotThread The thread being profiled.
 * @param inNanos The current time, if this is @c NULL then it is derived
 * from the current NAL.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2026/12/06
 */
sjme_errorCode sjme_nvm_snapshot_threadExit(
	sjme_attrInNotNull sjme_nvm_snapshot_thread snapshotThread,
	sjme_attrInNullable const sjme_jlong* inNanos);
	
/**
 * Initializes a new thread for the snapshot.
 * 
 * @param snapshot The owning snapshot.
 * @param outSnapshotThread The resultant snapshot thread storage.
 * @param inThreadName The name of the thread.
 * @param inThreadId The identifier of the thread
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2026/12/09
 */
sjme_errorCode sjme_nvm_snapshot_threadNew(
	sjme_attrInNotNull sjme_nvm_snapshot snapshot,
	sjme_attrInNotNull sjme_nvm_snapshot_thread* outSnapshotThread,
	sjme_attrInNullable sjme_lpcstr inThreadName,
	sjme_attrInValue sjme_jint inThreadId);
	
/**
 * Writes the snapshot to the given stream.
 * 
 * @param snapshot The snapshot to write.
 * @param output The stream to write to.
 * @return On any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2026/12/06
 */
sjme_errorCode sjme_nvm_snapshot_writeTo(
	sjme_attrInNotNull sjme_nvm_snapshot snapshot,
	sjme_attrInNotNull sjme_stream_output output);

/*--------------------------------------------------------------------------*/
	
#endif

/* Anti-C++. */
#ifdef __cplusplus
#ifdef SJME_CXX_SQUIRRELJME_SNAPSHOT_H
}
#undef SJME_CXX_SQUIRRELJME_SNAPSHOT_H
#undef SJME_CXX_IS_EXTERNED
#endif /* #ifdef SJME_CXX_SQUIRRELJME_SNAPSHOT_H */
#endif /* #ifdef __cplusplus */

#endif /* SJME_C_SQUIRRELJME_SNAPSHOT_H */
