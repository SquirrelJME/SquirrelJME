// -*- Mode: Java; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// ---------------------------------------------------------------------------

package cc.squirreljme.jvm.mle;

import cc.squirreljme.jvm.mle.brackets.JarPackageBracket;
import cc.squirreljme.jvm.mle.exceptions.MLECallError;
import cc.squirreljme.runtime.cldc.annotation.SquirrelJMENativeApi;
import org.intellij.lang.annotations.Language;
import org.intellij.lang.annotations.Pattern;
import org.intellij.lang.annotations.Subst;
import org.jetbrains.annotations.CheckReturnValue;
import org.jetbrains.annotations.NotNull;
import org.jetbrains.annotations.Nullable;
import org.jetbrains.annotations.Range;

/**
 * Provides the shelf for types that exist within the JVM.
 *
 * @since 2020/05/30
 */
@SquirrelJMENativeApi(min = "0.4.0")
public final class TypeShelf
{
	/**
	 * Not used.
	 * 
	 * @since 2021/01/20
	 */
	private TypeShelf()
	{
	}
	
	/**
	 * Returns the binary name of the given class.
	 *
	 * @param __type The type to get the binary name of.
	 * @return The binary name of this class.
	 * @throws MLECallError If the type is not valid.
	 * @since 2020/06/07
	 */
	@Pattern("^(\\p{javaJavaIdentifierStart}\\p{javaJavaIdentifierPart}*)" +
		"(/?(\\p{javaJavaIdentifierStart}\\p{javaJavaIdentifierPart}*))*$")
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native String binaryName(@NotNull Class<?> __type)
		throws MLECallError;
	
	/**
	 * Returns the name of the package the class is within.
	 *
	 * @param __type The type to get the binary package of.
	 * @return The binary name of the package the class is in.
	 * @since 2020/06/07
	 */
	@Pattern("^(\\p{javaJavaIdentifierStart}\\p{javaJavaIdentifierPart}*)" +
		"(/?(\\p{javaJavaIdentifierStart}\\p{javaJavaIdentifierPart}*))*$")
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native String binaryPackageName(
		@NotNull Class<?> __type);
	
	/**
	 * Returns the component type of the class.
	 *
	 * @param __type The type to get the component of.
	 * @return The component type of the class.
	 * @throws MLECallError If {@code __type} is {@code null} or is not an
	 * array type.
	 * @since 2020/06/07
	 */
	@Nullable
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native Class<?> component(@NotNull Class<?> __type)
		throws MLECallError;
	
	/**
	 * Returns the root component of this type, this is essentially calling
	 * {@link #component(Class)} over until the type is no longer an
	 * array type.
	 *
	 * @param __type The type to get the root component of.
	 * @return The root component of the type.
	 * @since 2020/06/07
	 */
	@NotNull
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native Class<?> componentRoot(
		@NotNull Class<?> __type);
	
	/**
	 * Returns the number of dimensions this type has.
	 *
	 * @param __type The type to get the dimension count for.
	 * @return The number of dimensions for the type, this will be {@code 0}
	 * if this is not an array.
	 * @throws MLECallError If {@code __type} is {@code null}.
	 * @since 2020/07/06
	 */
	@Range(from = 0, to = Integer.MAX_VALUE)
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native int dimensions(@NotNull Class<?> __type)
		throws MLECallError;
	
	/**
	 * Gets the enumeration values for the given type.
	 * 
	 * @param __type The type to get the enumerated values from.
	 * @return The enumeration values for the given type.
	 * @throws MLECallError If {@code __type} is {@code null} or is not an
	 * enumeration.
	 * @since 2020/06/28
	 */
	@SuppressWarnings("rawtypes")
	@NotNull
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native Enum[] enumValues(@NotNull Class<?> __type)
		throws MLECallError;
	
	/**
	 * Since types are virtual objects that do not have a true base off
	 * {@link Object}, this method is used to compare two types with each
	 * other.
	 *
	 * @param __a The first type.
	 * @param __b The second type.
	 * @return If these two types are the same.
	 * @throws MLECallError If either are {@code null}.
	 * @since 2020/06/04
	 */
	@CheckReturnValue
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native boolean equals(@NotNull Class<?> __a,
		@NotNull Class<?> __b)
		throws MLECallError;
	
	/**
	 * Finds a type by its name.
	 *
	 * @param __name The name of the type.
	 * @return The type bracket for the type or {@code null} if none was
	 * found.
	 * @throws MLECallError If no name was specified.
	 * @since 2020/06/02
	 */
	@Nullable
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native Class<?> findType(@NotNull
		@Subst("java/lang/Object")
		@Pattern("^(\\p{javaJavaIdentifierStart}" +
			"\\p{javaJavaIdentifierPart}*)" +
			"(/?(\\p{javaJavaIdentifierStart}" +
			"\\p{javaJavaIdentifierPart}*))*$")
			String __name)
		throws MLECallError;
	
	/**
	 * Initializes the given class.
	 * 
	 * @param __info The class info to initialize.
	 * @throws MLECallError If the class is {@code null}.
	 * @since 2020/11/28
	 */
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native void initClass(@NotNull Class<?> __info)
		throws MLECallError;
	
	/**
	 * Returns the JAR that the type is within.
	 *
	 * @param __type The type to get the JAR of.
	 * @return The JAR that the type is within or {@code null} if this type
	 * is not within any JAR.
	 * @since 2020/06/07
	 */
	@Nullable
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native JarPackageBracket inJar(@NotNull Class<?> __type);
	
	/**
	 * Returns the interfaces of the type.
	 *
	 * @param __type The type to get the interfaces of.
	 * @return The interfaces of the class.
	 * @throws MLECallError If {@code __type} is null. 
	 * @since 2020/06/07
	 */
	@NotNull
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native Class<?>[] interfaces(@NotNull Class<?> __type)
		throws MLECallError;
	
	/**
	 * Returns true if this type is an array.
	 *
	 * @param __type The type to check.
	 * @return If this is an array.
	 * @throws MLECallError If {@code __type} is {@code null}.
	 * @since 2020/06/07
	 */
	@CheckReturnValue
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native boolean isArray(@NotNull Class<?> __type)
		throws MLECallError;
	
	/**
	 * Performs the same logic as {@link Class#isAssignableFrom(Class)}, 
	 * checks if the given class can be assigned to this one. The check is
	 * in the same order as {@code instanceof Object} that is
	 * {@code b.getClass().isAssignableFrom(a.getClass()) == (a instanceof b)}
	 * and {@code (Class<B>)a} does not throw {@link ClassCastException}.
	 * 
	 * @param __canAssignTo The target class to be cast to.
	 * @param __fromClass The target class which is checked for assignment.
	 * @return If the given 
	 * @throws MLECallError On null arguments.
	 * @since 2021/02/07
	 */
	@CheckReturnValue
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native boolean isAssignableFrom(
		@NotNull Class<?> __canAssignTo,
		@NotNull Class<?> __fromClass)
		throws MLECallError;
	
	/**
	 * Checks if the given class is initialized.
	 * 
	 * @param __type The class info to initialize.
	 * @return If the class is initialized.
	 * @throws MLECallError If the type is not valid.
	 * @since 2021/01/20
	 */
	@CheckReturnValue
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native boolean isClassInit(@NotNull Class<?> __type)
		throws MLECallError;
	
	/**
	 * Checks if this is an enumeration.
	 * 
	 * @param __type The type to check.
	 * @return If this is an enumeration.
	 * @throws MLECallError If {@code __type} is {@code null}.
	 * @since 2020/06/28
	 */
	@CheckReturnValue
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native boolean isEnum(@NotNull Class<?> __type)
		throws MLECallError;
	
	/**
	 * Returns true if this type is an interface.
	 *
	 * @param __type The type to check.
	 * @return If this is an interface.
	 * @throws MLECallError If {@code __type} is {@code null}.
	 * @since 2020/06/07
	 */
	@CheckReturnValue
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native boolean isInterface(@NotNull Class<?> __type)
		throws MLECallError;
	
	/**
	 * Returns true if this is a primitive type.
	 *
	 * @param __type The type to check.
	 * @return If this is a primitive.
	 * @throws MLECallError If {@code __type} is {@code null}.
	 * @since 2020/06/07
	 */
	@CheckReturnValue
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native boolean isPrimitive(@NotNull Class<?> __type)
		throws MLECallError;
	
	/**
	 * Returns the type of the given object.
	 *
	 * @param __o The object to get the type of.
	 * @return The type of the given object.
	 * @throws MLECallError On null arguments.
	 * @since 2020/06/02
	 */
	@CheckReturnValue
	@NotNull
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native Class<?> objectType(@NotNull Object __o)
		throws MLECallError;
	
	/**
	 * Returns the run-time name of a type as it would be if
	 * {@link Class#getName()} were called.
	 *
	 * @param __type The type to get the name of.
	 * @return The runtime name of the class.
	 * @throws MLECallError If {@code __type} is {@code null}.
	 * @since 2020/06/07
	 */
	@Language("jvm-class-name")
	@Pattern("^(\\p{javaJavaIdentifierStart}\\p{javaJavaIdentifierPart}*)" +
		"(\\.?(\\p{javaJavaIdentifierStart}\\p{javaJavaIdentifierPart}*))*$")
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native String runtimeName(@NotNull Class<?> __type)
		throws MLECallError;
	
	/**
	 * Returns the super class of this class.
	 *
	 * @param __type The super class of this type.
	 * @return Return the super class or {@code null} on null arguments.
	 * @throws MLECallError If {@code __type} is {@code null}.
	 * @since 2020/06/07
	 */
	@Nullable
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native Class<?> superClass(@NotNull Class<?> __type)
		throws MLECallError;
	
	/**
	 * Returns the type holder for the {@code boolean} primitive type.
	 *
	 * @return The type for the primitive type.
	 * @since 2020/05/30
	 */
	@NotNull
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native Class<Boolean> typeOfBoolean();
	
	/**
	 * Returns the type holder for the {@code byte} primitive type.
	 *
	 * @return The type for the primitive type.
	 * @since 2020/05/30
	 */
	@NotNull
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native Class<Byte> typeOfByte();
	
	/**
	 * Returns the type holder for the {@code short} primitive type.
	 *
	 * @return The type for the primitive type.
	 * @since 2020/05/30
	 */
	@NotNull
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native Class<Short> typeOfShort();
	
	/**
	 * Returns the type holder for the {@code char} primitive type.
	 *
	 * @return The type for the primitive type.
	 * @since 2020/05/30
	 */
	@NotNull
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native Class<Character> typeOfCharacter();
	
	/**
	 * Returns the type holder for the {@code int} primitive type.
	 *
	 * @return The type for the primitive type.
	 * @since 2020/05/30
	 */
	@NotNull
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native Class<Integer> typeOfInteger();
	
	/**
	 * Returns the type holder for the {@code long} primitive type.
	 *
	 * @return The type for the primitive type.
	 * @since 2020/05/30
	 */
	@NotNull
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native Class<Long> typeOfLong();
	
	/**
	 * Returns the type holder for the {@code float} primitive type.
	 *
	 * @return The type for the primitive type.
	 * @since 2020/05/30
	 */
	@NotNull
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native Class<Float> typeOfFloat();
	
	/**
	 * Returns the type holder for the {@code double} primitive type.
	 *
	 * @return The type for the primitive type.
	 * @since 2020/05/30
	 */
	@NotNull
	@SquirrelJMENativeApi(min = "0.4.0")
	public static native Class<Double> typeOfDouble();
}
