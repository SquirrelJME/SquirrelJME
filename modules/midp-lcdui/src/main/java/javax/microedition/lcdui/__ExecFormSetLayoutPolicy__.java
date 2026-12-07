// -*- Mode: Java; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// Multi-Phasic Applications: SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// ---------------------------------------------------------------------------

package javax.microedition.lcdui;

import cc.squirreljme.jvm.mle.scritchui.ScritchInterface;
import cc.squirreljme.runtime.cldc.debug.Debugging;

/**
 * Sets the layout policy of a form.
 *
 * @since 2026/12/07
 */
final class __ExecFormSetLayoutPolicy__
	implements Runnable
{
	/** The form that is getting the new policy. */
	private final Form _form;
	
	/** The new layout policy of the form. */
	private final FormLayoutPolicy _layout;
	
	/**
	 * Initializes the executor.
	 *
	 * @param __form The form to get the new layout.
	 * @param __layout The layout to change to, may be {@code null}.
	 * @throws NullPointerException On null arguments.
	 * @since 2026/12/07
	 */
	__ExecFormSetLayoutPolicy__(Form __form, FormLayoutPolicy __layout)
		throws NullPointerException
	{
		if (__form == null)
			throw new NullPointerException("NARG");
		
		this._form = __form;
		this._layout = __layout;
	}
	
	/**
	 * {@inheritDoc}
	 * @since 2026/12/07
	 */
	@Override
	public void run()
	{
		// Forward
		this._form.__execSetLayoutPolicy(this._layout);
	}
}
