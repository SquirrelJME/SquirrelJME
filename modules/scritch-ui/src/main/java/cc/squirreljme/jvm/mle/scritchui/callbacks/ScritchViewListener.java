// -*- Mode: Java; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// Multi-Phasic Applications: SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// ---------------------------------------------------------------------------

package cc.squirreljme.jvm.mle.scritchui.callbacks;

import cc.squirreljme.jvm.mle.scritchui.brackets.ScritchComponentBracket;
import cc.squirreljme.jvm.mle.scritchui.brackets.ScritchViewBracket;
import cc.squirreljme.runtime.cldc.annotation.SquirrelJMENativeApi;
import org.jetbrains.annotations.NotNull;

/**
 * Listener for changes to the viewport.
 *
 * @since 2024/07/29
 */
@SquirrelJMENativeApi(min = "0.4.0")
public interface ScritchViewListener
	extends ScritchListener
{
	/**
	 * Notifies the view of its current view rectangle.
	 *
	 * @param __view The view that has its rectangle updated.
	 * @param __x The X offset.
	 * @param __y The Y offset.
	 * @param __width The view width.
	 * @param __height The view height.
	 * @throws NullPointerException On null arguments.
	 * @since 2026/12/24
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	void viewRect(@NotNull ScritchViewBracket __view,
		int __x, int __y, int __width, int __height)
		throws NullPointerException;
}
