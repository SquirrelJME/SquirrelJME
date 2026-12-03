// -*- Mode: Java; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// ---------------------------------------------------------------------------

package java.util;

import cc.squirreljme.runtime.cldc.annotation.Api;
import cc.squirreljme.runtime.cldc.debug.Debugging;

/**
 * This is a last-in-first-out, this uses {@link Vector} as a base and provides
 * operations for pushing and popping.
 *
 * It is recommended to use {@link LinkedList} or {@link ArrayDeque} as they
 * are newer classes.
 *
 * @since 2019/05/08
 */
@Api
public class Stack<E>
	extends Vector<E>
{
	/**
	 * Returns true if the stack is empty.
	 *
	 * @return If the stack is empty or not.
	 * @since 2026/12/02
	 */
	@Api
	public boolean empty()
	{
		return this.isEmpty();
	}
	
	/**
	 * Returns the object at the top of the stack without removing it.
	 * 
	 * Relative to the vector, this is the last item.
	 *
	 * @return The item that is at the top of the stack.
	 * @throws EmptyStackException If the stack is empty.
	 * @since 2026/12/02
	 */
	@Api
	public E peek()
		throws EmptyStackException
	{
		// Vector is synchronized
		synchronized (this)
		{
			// Is the stack empty?
			if (this.isEmpty())
				throw new EmptyStackException();
			
			return this.lastElement();
		}
	}
	
	/**
	 * Returns and removes the object at the top of the stack.
	 * 
	 * Relative to the vector, this is the last item.
	 *
	 * @return The item that was at the top of the stack.
	 * @throws EmptyStackException If the stack is empty.
	 * @since 2026/12/02
	 */
	@Api
	public E pop()
		throws EmptyStackException
	{
		// Vector is synchronized
		synchronized (this)
		{
			// Is the stack empty?
			if (this.isEmpty())
				throw new EmptyStackException();
			
			// Grab and remove the last item
			E rv = this.lastElement();
			this.removeElementAt(this.size() - 1);
			return rv;
		}
	}
	
	/**
	 * Pushes an object to the stack.
	 * 
	 * Relative to vector, this is added to the end of the vector so it
	 * becomes the last item.
	 *
	 * @param __item The object to push.
	 * @return Always {@code __item}.
	 * @since 2026/12/02
	 */
	@Api
	public E push(E __item)
	{
		// Vector is synchronized
		synchronized (this)
		{
			// Add to the end
			this.addElement(__item);
			
			// return the added item
			return __item;
		}
	}
	
	/**
	 * Searches the stack, top to bottom, for the given item.
	 * 
	 * Comparison is done with the {@link Object#equals(Object)} method.
	 *
	 * @param __item The item to search for.
	 * @return The distance from the top of the stack of the item, zero
	 * indicates the top of the stack; {@code -1} is returned if the stack
	 * does not contain this item.
	 * @since 2026/12/02
	 */
	@Api
	public int search(Object __item)
	{
		// Vector is synchronized
		synchronized (this)
		{
			// Go through and find the item
			for (int n = this.size(), i = n - 1; i >= 0; i--)
			{
				// Is this the item?
				Object at = this.elementAt(i);
				if (Objects.equals(at, __item))
					return (n - 1) - i;
			}
			
			// Not found
			return -1;
		}
	}
}

