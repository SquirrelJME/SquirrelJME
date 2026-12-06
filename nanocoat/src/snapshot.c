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

#define sjme_atomic_type sjme_nvm_snapshot
#define sjme_atomic_refs 1
#include "sjme/atomicTemplateC.h" /* NOLINT */

#define sjme_atomic_type sjme_nvm_snapshot_thread
#define sjme_atomic_refs 1
#include "sjme/atomicTemplateC.h" /* NOLINT */

/*--------------------------------------------------------------------------*/

#if defined(SQUIRRELJME_ENABLE_NPS_SNAPSHOTS)

/*--------------------------------------------------------------------------*/

sjme_errorCode sjme_nvm_snapshot_threadEnter(
	sjme_attrInNotNull sjme_nvm_snapshot_thread* snapshotThread,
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
	sjme_attrInNotNull sjme_nvm_snapshot_thread* snapshotThread,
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

sjme_errorCode sjme_nvm_snapshot_writeTo(
	sjme_attrInNotNull sjme_nvm_snapshot* snapshot,
	sjme_attrInNotNull sjme_stream_output* output)
{
	if (snapshot == NULL || output == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}

/*--------------------------------------------------------------------------*/

#endif
