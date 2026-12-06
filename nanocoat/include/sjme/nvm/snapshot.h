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
#include "sjme/stdTypes.h"
#include "sjme/stream.h"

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
 * Stores the snapshot state for a given thread.
 * 
 * @since 2026/12/06
 */
typedef struct sjme_nvm_snapshot_thread sjme_nvm_snapshot_thread;
	
/**
 * Stores the current snapshot state.
 * 
 * @since 2026/12/05
 */
typedef struct sjme_nvm_snapshot
{
	/** The native abstraction layer to use for timing. */
	const sjme_nal* nal;
} sjme_nvm_snapshot;
	
struct sjme_nvm_snapshot_thread
{
	/** The native abstraction layer to use for timing. */
	const sjme_nal* nal;
	
	/** The name of the current thread. */
	sjme_cchar threadName[SJME_BUF_SIZE_SYMBOL];
};

#define sjme_atomic_type sjme_nvm_snapshot
#define sjme_atomic_refs 1
#include "sjme/atomicTemplate.h" /* NOLINT */

#define sjme_atomic_type sjme_nvm_snapshot_thread
#define sjme_atomic_refs 1
#include "sjme/atomicTemplate.h" /* NOLINT */
	
/*--------------------------------------------------------------------------*/
	
#if defined(SQUIRRELJME_ENABLE_NPS_SNAPSHOTS)

/*--------------------------------------------------------------------------*/
	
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
	sjme_attrInNotNull sjme_nvm_snapshot_thread* snapshotThread,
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
	sjme_attrInNotNull sjme_nvm_snapshot_thread* snapshotThread,
	sjme_attrInNullable const sjme_jlong* inNanos);
	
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
	sjme_attrInNotNull sjme_nvm_snapshot* snapshot,
	sjme_attrInNotNull sjme_stream_output* output);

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
