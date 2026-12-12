// -*- Mode: Java; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// Multi-Phasic Applications: SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// ---------------------------------------------------------------------------

package cc.squirreljme.runtime.cldc;

import cc.squirreljme.jvm.suite.Configuration;
import cc.squirreljme.jvm.suite.SuiteVersion;
import java.util.ServiceLoader;

/**
 * Runtime version interface, used to obtain the current runtime version.
 * 
 * This is intended to be used with {@link ServiceLoader}.
 *
 * @since 2026/12/12
 */
public interface RuntimeVersion
{
	/**
	 * Returns the direct suite configuration specified, or {@code null}.
	 *
	 * @return The suite configuration, or {@code null} if unspecified.
	 * @since 2026/12/12
	 */
	Configuration suiteConfiguration();
	
	/**
	 * Returns the suite version.
	 *
	 * @return The suite version.
	 * @since 2026/12/12
	 */
	SuiteVersion suiteVersion();
	
	/**
	 * The version group this is in.
	 *
	 * @return The version group.
	 * @since 2026/12/12
	 */
	String versionGroup();
}
