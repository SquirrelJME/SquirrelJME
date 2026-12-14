package nano;// -*- Mode: Java; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// Multi-Phasic Applications: SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// ---------------------------------------------------------------------------

import cc.squirreljme.runtime.cldc.annotation.SquirrelJMENativeApi;

/**
 * Used for expected NanoTest results.
 *
 * @since 2025/09/24
 */
@SquirrelJMENativeApi(min = "0.4.0")
public final class NanoShelf
{
	/**
	 * Not used.
	 *
	 * @since 2025/09/24
	 */
	private NanoShelf()
	{
	}
	
	/**
	 * Creates a boolean array.
	 *
	 * @param __n The number of elements.
	 * @return The resultant boolean array.
	 * @since 2026/10/25
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native boolean[] makeArrayBoolean(int __n);
	
	/**
	 * Creates a byte array.
	 *
	 * @param __n The number of elements.
	 * @return The resultant byte array.
	 * @since 2026/10/25
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native byte[] makeArrayByte(int __n);
	
	/**
	 * Creates a character array.
	 *
	 * @param __n The number of elements.
	 * @return The resultant character array.
	 * @since 2026/10/25
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native char[] makeArrayChar(int __n);
	
	/**
	 * Creates a double array.
	 *
	 * @param __n The number of elements.
	 * @return The resultant double array.
	 * @since 2026/10/25
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native double[] makeArrayDouble(int __n);
	
	/**
	 * Creates a float array.
	 *
	 * @param __n The number of elements.
	 * @return The resultant float array.
	 * @since 2026/10/25
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native float[] makeArrayFloat(int __n);
	
	/**
	 * Creates an integer array.
	 *
	 * @param __n The number of elements.
	 * @return The resultant integer array.
	 * @since 2026/10/25
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native int[] makeArrayInt(int __n);
	
	/**
	 * Creates a long array.
	 *
	 * @param __n The number of elements.
	 * @return The resultant long array.
	 * @since 2026/10/25
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native long[] makeArrayLong(int __n);
	
	/**
	 * Returns {@code null}.
	 *
	 * @return {@code null}.
	 * @since 2026/01/10
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native String[] makeArrayNull();
	
	/**
	 * Creates a short array.
	 *
	 * @param __n The number of elements.
	 * @return The resultant short array.
	 * @since 2026/10/25
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native short[] makeArrayShort(int __n);
	
	/**
	 * Creates a string array.
	 *
	 * @param __n The number of elements.
	 * @return The resultant string array.
	 * @since 2026/01/05
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native String[] makeArrayString(int __n);
	
	/**
	 * Push to the end of the stack.
	 *
	 * @param __value The value to push.
	 * @since 2026/12/13
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void push(int __value);
	
	/**
	 * Push to the end of the stack.
	 *
	 * @param __value The value to push.
	 * @since 2026/12/13
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void push(long __value);
	
	/**
	 * Push to the end of the stack.
	 *
	 * @param __value The value to push.
	 * @since 2026/12/13
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void push(float __value);
	
	/**
	 * Push to the end of the stack.
	 *
	 * @param __value The value to push.
	 * @since 2026/12/13
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void push(double __value);
	
	/**
	 * Push to the end of the stack.
	 *
	 * @param __value The value to push.
	 * @since 2026/12/13
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void push(String __value);
	
	/**
	 * There was a result, however it was void.
	 *
	 * @since 2025/09/24
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void result();
	
	/**
	 * The specified value was the given result.
	 *
	 * @param __v The result value.
	 * @since 2025/09/24
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void result(int __v);
	
	/**
	 * The specified value was the given result.
	 *
	 * @param __v The result value.
	 * @since 2026/10/22
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void result(int[] __v);
	
	/**
	 * The specified value was the given result.
	 *
	 * @param __v The result value.
	 * @since 2025/09/24
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void result(float __v);
	
	/**
	 * The specified value was the given result.
	 *
	 * @param __v The result value.
	 * @since 2026/10/22
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void result(float[] __v);
	
	/**
	 * The specified value was the given result.
	 *
	 * @param __v The result value.
	 * @since 2025/09/24
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void result(long __v);
	
	/**
	 * The specified value was the given result.
	 *
	 * @param __v The result value.
	 * @since 2026/10/22
	 */
	public static native void result(long[] __v);
	
	/**
	 * The specified value was the given result.
	 *
	 * @param __v The result value.
	 * @since 2025/09/24
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void result(double __v);
	
	/**
	 * The specified value was the given result.
	 *
	 * @param __v The result value.
	 * @since 2026/10/22
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void result(double[] __v);
	
	/**
	 * The specified value was the given result.
	 *
	 * @param __v The result value.
	 * @since 2026/11/30
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void result(boolean[] __v);
	
	/**
	 * The specified value was the given result.
	 *
	 * @param __v The result value.
	 * @since 2026/11/30
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void result(byte[] __v);
	
	/**
	 * The specified value was the given result.
	 *
	 * @param __v The result value.
	 * @since 2026/11/30
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void result(short[] __v);
	
	/**
	 * The specified value was the given result.
	 *
	 * @param __v The result value.
	 * @since 2026/11/30
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void result(char[] __v);
	
	/**
	 * The specified value was the given result.
	 *
	 * @param __v The result value.
	 * @since 2025/09/24
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void result(String __v);
	
	/**
	 * The specified value was the given result.
	 *
	 * @param __v The result value.
	 * @since 2026/10/22
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void result(String[] __v);
	
	/**
	 * The specified value was the given result.
	 *
	 * @param __v The first value.
	 * @param __w The second value.
	 * @since 2026/11/02
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void result(String __v, String __w);
	
	/**
	 * This test needs to be written.
	 *
	 * @since 2025/11/26
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void todo();
}
