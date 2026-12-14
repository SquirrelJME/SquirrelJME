// -*- Mode: Java; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// Multi-Phasic Applications: SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// ---------------------------------------------------------------------------

package nano;

import java.lang.annotation.Documented;
import java.lang.annotation.ElementType;
import java.lang.annotation.Retention;
import java.lang.annotation.RetentionPolicy;
import java.lang.annotation.Target;
import org.jetbrains.annotations.VisibleForTesting;

/**
 * Expected stack layout.
 *
 * @since 2026/12/13
 */
@VisibleForTesting
@Documented
@Retention(value = RetentionPolicy.RUNTIME)
@Target(value = {ElementType.TYPE})
@SuppressWarnings("unused")
public @interface NanoStack
{
	/** Integer value. */
	int intValue() default 0;
	
	/** Long value. */
	long longValue() default 0L;
	
	/** Float value. */
	float floatValue() default 0.0F;
	
	/** Double value. */
	double doubleValue() default 0.0D;
	
	/** String value. */
	String stringValue() default "";
}
