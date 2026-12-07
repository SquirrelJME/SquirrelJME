// -*- Mode: Java; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// Multi-Phasic Applications: SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// ---------------------------------------------------------------------------

package javax.microedition.lcdui;

import cc.squirreljme.jvm.mle.scritchui.brackets.ScritchComponentBracket;
import cc.squirreljme.jvm.mle.scritchui.callbacks.ScritchVisibleListener;
import cc.squirreljme.runtime.cldc.debug.Debugging;

/**
 * Handles visibility changes for {@link CustomItem}.
 *
 * @since 2026/12/07
 */
final class __ExecCustomItemVisible__
	implements ScritchVisibleListener
{
	/** The custom item that is being monitored. */
	final CustomItem _item;
	
	/**
	 * Initializes the listener.
	 * 
	 * @param __item The item to listen for visibility changes for.
	 * @throws NullPointerException On null arguments.
	 * @since 2026/12/07
	 */
	__ExecCustomItemVisible__(CustomItem __item)
		throws NullPointerException
	{
		if (__item == null)
			throw new NullPointerException("NARG");
		
		this._item = __item;
	}
	
	/**
	 * {@inheritDoc}
	 * @since 2026/12/07
	 */
	@Override
	public void visibilityChanged(ScritchComponentBracket __component,
		boolean __from, boolean __to)
	{
		throw Debugging.todo();
	}
}
