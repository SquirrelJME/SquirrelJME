/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

#include "sjme/nvm/snapshot.h"

/*--------------------------------------------------------------------------*/

/** The size that the thread list grows by. */
#define SJME_SNAPSHOT_GROW_SIZE 16

#define sjme_atomic_type sjme_nvm_snapshot
#include "sjme/atomicTemplateC.h" /* NOLINT */

#define sjme_atomic_type sjme_nvm_snapshot_thread
#include "sjme/atomicTemplateC.h" /* NOLINT */

/*--------------------------------------------------------------------------*/

#if defined(SQUIRRELJME_ENABLE_NPS_SNAPSHOTS)

/*--------------------------------------------------------------------------*/

/** Tracker for overhead. */
#define SJME_SNAPSHOT_OVERHEAD "<OVERHEAD>"

sjme_errorCode sjme_nvm_snapshot_key(
	sjme_attrInNotNull sjme_nvm_snapshot snapshot,
	sjme_attrOutNotNull sjme_nvm_snapshot_location* outLocation,
	sjme_attrInNotNull sjme_lpcstr inClass,
	sjme_attrInNotNull sjme_lpcstr inMethodName,
	sjme_attrInNotNull sjme_lpcstr inMethodType)
{
	if (snapshot == NULL || outLocation == NULL || inClass == NULL ||
		inMethodName == NULL || inMethodType == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}

sjme_errorCode sjme_nvm_snapshot_new(
	sjme_attrInNotNull sjme_alloc_pool allocPool,
	sjme_attrInNullable const sjme_nal* nal,
	sjme_attrInNullable sjme_nal_nanoTimeFunc nanoTime,
	sjme_attrInNullable sjme_lpcstr inPath,
	sjme_attrOutNotNull sjme_nvm_snapshot* outSnapshot)
{
	sjme_errorCode error;
	sjme_nvm_snapshot result;
	
	if (allocPool == NULL || outSnapshot == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Use default NAL? */
	if (nal == NULL)
		nal = &sjme_nal_default;
	
	/* No snapshot name specified? */
	if (inPath == NULL || inPath[0] == '\0')
		inPath = "squirreljme.nps";
	
	/* Allocate result. */
	result = NULL;
	if (sjme_error_is(error = sjme_alloc(allocPool, sizeof(*result),
		(sjme_pointer*)&result)) || result == NULL)
		goto fail_alloc;
	
	/* Setup base result. */
	result->allocPool = allocPool;
	result->nal = nal;
	result->nanoTime = (nanoTime != NULL ? nanoTime : nal->nanoTime);
	result->lock.read = &result->readLock;
	
	/* Resolve path for writing. */
	if (sjme_error_is(error = sjme_path_parseYN(nal, &result->writePath,
		inPath)))
		goto fail_resolvePath;
	
	/* Success! */
	*outSnapshot = result;
	return SJME_ERROR_NONE;
	
fail_resolvePath:
fail_alloc:
	if (result != NULL)
		sjme_alloc_free(result);
	return sjme_error_default(error);
}

sjme_errorCode sjme_nvm_snapshot_threadEnter(
	sjme_attrInNotNull sjme_nvm_snapshot_thread snapshotThread,
	sjme_attrInNullable const sjme_jlong* inNanos,
	sjme_attrInNotNull sjme_lpcstr inClass,
	sjme_attrInNotNull sjme_lpcstr inMethodName,
	sjme_attrInNotNull sjme_lpcstr inMethodType)
{
	const sjme_nal* nal;
	sjme_jlong atNanos;
	
	if (snapshotThread == NULL || inClass == NULL || inMethodName == NULL ||
		inMethodType == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Use default NAL? */
	nal = snapshotThread->nal;
	if (nal == NULL)
		nal = &sjme_nal_default;
	
	/* Derive time from the NAL? */
	memset(&atNanos, 0, sizeof(atNanos));
	if (inNanos != NULL)
		memmove(&atNanos, inNanos, sizeof(atNanos));
	else if (nal->nanoTime != NULL)
		nal->nanoTime(&atNanos);
	
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
	
sjme_errorCode sjme_nvm_snapshot_threadExit(
	sjme_attrInNotNull sjme_nvm_snapshot_thread snapshotThread,
	sjme_attrInNullable const sjme_jlong* inNanos)
{
	const sjme_nal* nal;
	sjme_jlong atNanos;
	
	if (snapshotThread == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Use default NAL? */
	nal = snapshotThread->nal;
	if (nal == NULL)
		nal = &sjme_nal_default;
	
	/* Derive time from the NAL? */
	memset(&atNanos, 0, sizeof(atNanos));
	if (inNanos != NULL)
		memmove(&atNanos, inNanos, sizeof(atNanos));
	else if (nal->nanoTime != NULL)
		nal->nanoTime(&atNanos);
	
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}

sjme_errorCode sjme_nvm_snapshot_threadNew(
	sjme_attrInNotNull sjme_nvm_snapshot snapshot,
	sjme_attrInNotNull sjme_nvm_snapshot_thread* outSnapshotThread,
	sjme_attrInNullable sjme_lpcstr inThreadName,
	sjme_attrInValue sjme_jint inThreadId)
{
	sjme_errorCode error;
	sjme_nvm_snapshot_thread result;
	
	if (snapshot == NULL || outSnapshotThread == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Allocate result. */
	result = NULL;
	if (sjme_error_is(error = sjme_alloc(snapshot->allocPool,
		sizeof(*result), (sjme_pointer*)&result)) || result == NULL)
		goto fail_alloc;
	
	/* Set thread details. */
	result->nanoTime = snapshot->nanoTime;
	result->threadId = inThreadId;
	result->logicalId = sjme_atomic_ga(sjme_jint, &snapshot->nextLogicalId,
		1);
	
	/* Phantom owner, for obtaining keys. */
	sjme_atomic_s(sjme_nvm_snapshot, &result->owner,
		snapshot);
	
	/* Set thread name, or use a default. */
	if (inThreadName != NULL)
		strncpy(result->threadName, inThreadName, SJME_BUF_SIZE_SYMBOL - 1);
	else
		snprintf(result->threadName, SJME_BUF_SIZE_SYMBOL - 1,
			"Thread+%"PRId32"#%08"PRIx32,
			result->logicalId, result->threadId);
	result->threadName[SJME_BUF_SIZE_SYMBOL - 1] = '\0';
	
	/* Lock the snapshot. */
	if (sjme_error_is(error = sjme_thread_rwLockGrabWrite(&snapshot->lock)))
		goto fail_lock;
	
	/* Inject/grow the list as needed. */
	if (sjme_error_is(error = sjme_list_injectGrow(snapshot->allocPool,
		SJME_SNAPSHOT_GROW_SIZE, &snapshot->threads, result,
		sjme_nvm_snapshot_thread, 0)))
		goto fail_inject;
	
	/* Release the lock. */
	if (sjme_error_is(error = sjme_thread_rwLockReleaseWrite(&snapshot->lock,
		NULL)))
		goto fail_unlock;
	
	/* Return the result. */
	*outSnapshotThread = result;
	return SJME_ERROR_NONE;
	
fail_inject:
	/* Release lock before failing. */
	sjme_thread_rwLockReleaseWrite(&snapshot->lock, NULL);
	
fail_unlock:
fail_lock:
fail_alloc:
	if (result != NULL)
		sjme_alloc_free(result);
	return sjme_error_default(error);
}

sjme_errorCode sjme_nvm_snapshot_writeTo(
	sjme_attrInNotNull sjme_nvm_snapshot snapshot,
	sjme_attrInNotNull sjme_stream_output output)
{
	if (snapshot == NULL || output == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}

/*--------------------------------------------------------------------------*/

#endif
