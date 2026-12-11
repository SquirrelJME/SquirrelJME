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
 * An individual benchmark interface.
 *
 * @since 2026/12/10
 */
public interface Benchmark
	extends Runnable
{
	/**
	 * Returns the benchmark category.
	 *
	 * @return The benchmark category.
	 * @since 2026/12/10
	 */
	Category category();
}
