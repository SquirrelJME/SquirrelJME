// -*- Mode: Java; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// Multi-Phasic Applications: SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// ---------------------------------------------------------------------------

package cc.squirreljme.runtime.midlet;

import cc.squirreljme.jvm.launch.IModeProperty;
import cc.squirreljme.jvm.suite.Configuration;
import cc.squirreljme.jvm.suite.Profile;
import cc.squirreljme.jvm.suite.SuiteVersion;
import cc.squirreljme.runtime.cldc.RuntimeVersion;
import java.util.LinkedHashMap;
import java.util.Map;
import java.util.ServiceLoader;

/**
 * Runtime properties for DoJa applications.
 *
 * @since 2024/07/28
 */
public final class DoJaRuntime
	implements RuntimeVersion
{
	/** Key which specifies the launch type. */
	public static final String LAUNCH_TYPE =
		"X-SquirrelJME-DoJa-LaunchType";
	
	/** The source URL from where the application came from. */
	public static final String SOURCE_URL =
		"X-SquirrelJME-DoJa-SourceUrl";
	
	/** Internally set properties. */
	private static final Map<String, String> _PROPERTIES =
		new LinkedHashMap<>();
	
	/** The cached DoJa version. */
	private static volatile SuiteVersion _VERSION;
	
	/** Is this DoJa? */
	private static volatile boolean _isDoJa;
	
	/**
	 * Intended only to be used by {@link ServiceLoader}.
	 *
	 * @since 2024/07/28
	 */
	public DoJaRuntime()
	{
	}
	
	/**
	 * {@inheritDoc}
	 * @since 2026/12/12
	 */
	@Override
	public Configuration suiteConfiguration()
	{
		return null;
	}
	
	/**
	 * {@inheritDoc}
	 * @since 2026/12/12
	 */
	@Override
	public SuiteVersion suiteVersion()
	{
		if (DoJaRuntime.isDoJa())
			return DoJaRuntime.version();
		return null;
	}
	
	/**
	 * {@inheritDoc}
	 * @since 2026/12/12
	 */
	@Override
	public String versionGroup()
	{
		return "doja";
	}
	
	/**
	 * Gets a key from internal storage.
	 *
	 * @param __key The key to get.
	 * @return The resultant value, will be {@code null} if there is none.
	 * @throws NullPointerException On null arguments.
	 * @since 2024/07/28
	 */
	public static String getProperty(String __key)
		throws NullPointerException
	{
		if (__key == null)
			throw new NullPointerException("NARG");
		
		// Determine the full system property key
		String sysKey = IModeProperty.ADF_PROPERTY_PREFIX + "." + __key;
		
		// Get from system first
		String result = System.getProperty(sysKey);
		if (result != null)
			return result;
		
		// Otherwise from the stored map
		Map<String, String> properties = DoJaRuntime._PROPERTIES;
		synchronized (DoJaRuntime.class)
		{
			// Prefer basic keys first, then use longer format keys
			result = properties.get(__key);
			if (result == null || result.isEmpty())
				result = properties.get(sysKey);
			
			return result;
		}
	}
	
	/**
	 * Is this DoJa?
	 *
	 * @return If this is DoJa.
	 * @since 2025/06/03
	 */
	public static boolean isDoJa()
	{
		synchronized (DoJaRuntime.class)
		{
			return DoJaRuntime._isDoJa;
		}
	}
	
	/**
	 * Puts a property into the internal mapping.
	 *
	 * @param __key The key.
	 * @param __value The value.
	 * @throws NullPointerException On null arguments.
	 * @since 2024/07/28
	 */
	public static void putProperty(String __key, String __value)
		throws NullPointerException
	{
		if (__key == null || __value == null)
			throw new NullPointerException("NARG");
		
		synchronized (DoJaRuntime.class)
		{
			DoJaRuntime._PROPERTIES.put(__key, __value);
		}
	}
	
	/**
	 * Sets that this is DoJa.
	 *
	 * @param __set The value to set.
	 * @since 2025/06/03
	 */
	public static void setDoJa(boolean __set)
	{
		synchronized (DoJaRuntime.class)
		{
			DoJaRuntime._isDoJa = __set;
		}
	}
	
	/**
	 * Returns the DoJa version.
	 *
	 * @return The DoJa version.
	 * @since 2025/04/09
	 */
	public static SuiteVersion version()
	{
		// Already cached?
		SuiteVersion version = DoJaRuntime._VERSION;
		if (version != null)
			return version;
		
		// Setup version based on the current profile
		String profile = DoJaRuntime.getProperty(
			IModeProperty.DOJA_PROFILE_PROPERTY);
		if (profile != null && !profile.isEmpty())
			version = new Profile(profile.trim()).version();
		else
			version = DoJaRuntime.__profile();
		
		// Cache and use it
		DoJaRuntime._VERSION = version;
		return version;
	}
	
	/**
	 * Checks if the DoJa version is before the given version.
	 *
	 * @param __major The major version.
	 * @param __minor The minor version.
	 * @return If this is before the given DoJa version.
	 * @since 2025/04/09
	 */
	public static boolean versionBefore(int __major, int __minor)
	{
		return DoJaRuntime.isDoJa() &&
			!DoJaRuntime.version().atLeast(__major, __minor);	
	}
	
	/**
	 * Checks if the DoJa version is at least the given version.
	 *
	 * @param __major The major version.
	 * @param __minor The minor version.
	 * @return If this is at least the given DoJa version.
	 * @since 2025/04/09
	 */
	public static boolean versionLeast(int __major, int __minor)
	{
		return DoJaRuntime.isDoJa() &&
			DoJaRuntime.version().atLeast(__major, __minor);	
	}
	
	/**
	 * Returns the DoJa profile used via the direct profile, or a heuristic.
	 * This is used to determine if an application is DoJa 1.0 or newer.
	 *
	 * @return The DoJa profile.
	 * @since 2026/12/25
	 */
	private static SuiteVersion __profile()
	{
		// Profile specified directly? Use that
		// This will be for any DoJa 2.0+ application
		// This can be specified for DoJa 1.0 however it is ignored on those
		// devices, it is only intended for older apps that are "ported"
		String profile = DoJaRuntime.getProperty(
			IModeProperty._PROFILE_VER);
		if (profile != null && !profile.isEmpty())
			return new Profile(profile.trim()).version();
		
		// Obtain properties needed for the following checks...
		String appMainTitle = DoJaRuntime.getProperty(
			IModeProperty._APP_MAIN_TITLE);
		String deniedMultiApp = DoJaRuntime.getProperty(
			IModeProperty._DENIED_MULTI_APP);
		
		// DoJa 5.1 adds the capability to set a main title
		// And to deny multi-applications, hopefully they do
		// not deny multi-phasic applications
		if ((appMainTitle != null && !appMainTitle.isEmpty()) ||
			(deniedMultiApp != null && !deniedMultiApp.isEmpty()))
			return new SuiteVersion(5, 1);
		
		// Obtain properties needed for the following checks...
		String appIcon = DoJaRuntime.getProperty(
			IModeProperty._APP_ICON);
		
		// DoJa 4.0 adds icons! Fancy!
		if ((appIcon != null && !appIcon.isEmpty()))
			return new SuiteVersion(4, 0);
		
		// Obtain properties needed for the following checks...
		String scratchPad = DoJaRuntime.getProperty(
			IModeProperty._SP_SIZE);
		String launchApp = DoJaRuntime.getProperty(
			IModeProperty._LAUNCH_APP);
		String launchByApp = DoJaRuntime.getProperty(
			IModeProperty._LAUNCH_BY_APP);
		
		// DoJa 3.0 adds support for multiple scratchpads
		if ((scratchPad != null && scratchPad.indexOf(',') > 0) ||
			(launchApp != null && !launchApp.isEmpty()) ||
			(launchByApp != null && !launchByApp.isEmpty()))
			return new SuiteVersion(3, 0);
		
		// Obtain properties needed for the following checks...
		String getUtn = DoJaRuntime.getProperty(
			IModeProperty._GET_UTN);
		
		// This exists in DoJa 2.1+
		if ((getUtn != null && !getUtn.isEmpty()))
			return new SuiteVersion(2, 1);
		
		// Obtain properties needed for the following checks...
		String configNew = DoJaRuntime.getProperty(
			IModeProperty._CONFIGURATION_VER);
		String useBrowser = DoJaRuntime.getProperty(
			IModeProperty._USE_BROWSER);
		String useTelephone = DoJaRuntime.getProperty(
			IModeProperty._USE_TELEPHONE);
		String myConcierge = DoJaRuntime.getProperty(
			IModeProperty._MY_CONCIERGE);
		String drawArea = DoJaRuntime.getProperty(
			IModeProperty._DRAW_AREA);
		
		// The new config key existing is at least DoJa 2.0+
		// Along with the use of some specific functions
		if ((configNew != null && !configNew.isEmpty()) ||
			(useBrowser != null && !useBrowser.isEmpty()) ||
			(useTelephone != null && !useTelephone.isEmpty()) ||
			(myConcierge != null && !myConcierge.isEmpty()) ||
			(drawArea != null && !drawArea.isEmpty()))
			return new SuiteVersion(2, 0);
		
		// All heuristics failed, so assume original DoJa
		return new SuiteVersion(1, 0);
	}
}
