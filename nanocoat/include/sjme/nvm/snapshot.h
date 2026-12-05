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
#include "sjme/stdTypes.h"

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
typedef struct sjme_nvm_snapshot
{
	sjme_jint todo;
} sjme_nvm_snapshot;

#define sjme_atomic_type sjme_nvm_snapshot
#define sjme_atomic_refs 1
#include "sjme/atomicTemplate.h" /* NOLINT */
	
/*--------------------------------------------------------------------------*/
	
#if defined(SQUIRRELJME_ENABLE_NPS_SNAPSHOTS)

/*--------------------------------------------------------------------------*/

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
