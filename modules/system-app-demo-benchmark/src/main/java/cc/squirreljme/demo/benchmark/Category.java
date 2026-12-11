// -*- Mode: Java; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// Multi-Phasic Applications: SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// ---------------------------------------------------------------------------

package cc.squirreljme.demo.benchmark;

/**
 * The category of a benchmark.
 *
 * @since 2026/12/10
 */
public enum Category
{
	/** Determining a baseline. */
	BASELINE,
	
	/** Testing raw performance. */
	PERFORMANCE,
	
	/** Testing how long something lasts. */
	ENDURANCE,
	
	/** Entirely subjective, does not mean anything and is for debugging. */
	SUBJECTIVE,
	
	/** Tests for floating point, which can vary greatly. */
	FLOATING_POINT,
	
	/* End. */
	;
}
