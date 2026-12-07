// -*- Mode: Java; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// ---------------------------------------------------------------------------

package javax.microedition.lcdui;

import cc.squirreljme.jvm.mle.scritchui.ScritchInterface;
import cc.squirreljme.jvm.mle.scritchui.ScritchPanelInterface;
import cc.squirreljme.jvm.mle.scritchui.brackets.ScritchComponentBracket;
import cc.squirreljme.jvm.mle.scritchui.brackets.ScritchPanelBracket;
import cc.squirreljme.jvm.mle.scritchui.brackets.ScritchViewBracket;
import cc.squirreljme.runtime.cldc.annotation.Api;
import cc.squirreljme.runtime.cldc.debug.Debugging;
import cc.squirreljme.runtime.lcdui.SerializedEvent;
import cc.squirreljme.runtime.lcdui.scritchui.DisplayState;
import cc.squirreljme.runtime.lcdui.scritchui.DisplayableState;
import org.jetbrains.annotations.Async;

@Api
public class Form
	extends Screen
{
	/** The default layout policy for this form. */
	final FormLayoutPolicy _defaultLayout;
	
	/** The ScritchUI API. */
	final ScritchInterface _scritch;
	
	/** The ScritchUI panel to use to store form items. */
	private final ScritchPanelBracket _scritchPanel;
	
	/** The viewport for this component. */
	private final ScritchViewBracket _scritchView;
	
	/** The non-default layout policy for this form. */
	volatile FormLayoutPolicy _layout;
	
	/**
	 * Initializes an empty form with an optionally specified title.
	 *
	 * @param __title The title of the form, may be {@code null}.
	 * @since 2017/08/19
	 */
	@Api
	public Form(String __title)
	{
		this(__title, null);
	}
	
	/**
	 * Initializes a form with the given items and an optionally specified
	 * title.
	 *
	 * @param __title The title of the form, may be {@code null}.
	 * @param __i The items to add to the form.
	 * @throws IllegalStateException If an item in the form is already owned
	 * by another container.
	 * @throws NullPointerException If any element in {@code __i} is
	 * {@code null}.
	 * @since 2017/08/19
	 */
	@Api
	public Form(String __title, Item[] __i)
		throws IllegalStateException, NullPointerException
	{
		// Defensive copy and check for null items
		if (__i != null)
		{
			__i = __i.clone();
			for (int i = 0, n = __i.length; i < n; i++)
				if (__i[i] == null)
					throw new NullPointerException("NARG");
		}
		
		// Get the interfaces to set up everything
		DisplayableState state = this.__state();
		ScritchInterface scritchApi = state.scritchApi();
		this._scritch = scritchApi;
		
		// Create a panel that will contain all the form elements, this will
		// be placed into a view that is then scrolled
		ScritchPanelInterface panelApi = scritchApi.panel();
		ScritchPanelBracket newPanel = panelApi.panelNew();
		this._scritchPanel = newPanel;
		
		// Setup viewport where the panel will be in
		ScritchViewBracket newView = Screen.__setupView(scritchApi, newPanel);
		this._scritchView = newView;
		
		// Always initialize a default layout
		this._defaultLayout = new __DefaultFormLayoutPolicy__(this);
		this._layout = this._defaultLayout;
		
		// Set title
		this._trackerTitle.set(__title);
		
		// Append items in order
		if (__i != null)
			for (Item i : __i)
				this.append(i);
	}
	
	/**
	 * Appends the given string.
	 *
	 * @param __s The string.
	 * @return The index of the item.
	 * @throws NullPointerException On null arguments.
	 * @since 2019/05/17
	 */
	@Api
	public int append(String __s)
		throws NullPointerException
	{
		if (__s == null)
			throw new NullPointerException("NARG");
		
		return this.append(new StringItem(null, __s));
	}
	
	/**
	 * Appends the given image.
	 *
	 * @param __i The image.
	 * @return The index of the item.
	 * @throws NullPointerException On null arguments.
	 * @since 2019/05/17
	 */
	@Api
	public int append(Image __i)
		throws NullPointerException
	{
		if (__i == null)
			throw new NullPointerException("NARG");
		
		return this.append(new ImageItem(null, __i,
			ImageItem.LAYOUT_DEFAULT, null));
	}
	
	/**
	 * Appends the given item to the form.
	 *
	 * @param __i The item to append.
	 * @return The index of the item.
	 * @throws IllegalStateException If the item is already associated with
	 * a form.
	 * @throws NullPointerException On null arguments.
	 * @since 2019/05/17
	 */
	@Api
	public int append(Item __i)
		throws NullPointerException
	{
		if (__i == null)
			throw new NullPointerException("NARG");
		
		throw Debugging.todo();
		/*
		/* {@squirreljme.error EB23 Cannot append an item which has already
		been associated with a form.} * /
		if (__i._displayable != null)
			throw new IllegalStateException("EB23");
		__i._displayable = this;
		
		// Append item
		__VolatileList__<Item> items = this._items;
		int rv = items.append(__i);
		
		// Update display
		this.__update();
		
		return rv;
		*/
	}
	
	/**
	 * Deletes the specified index in the form.
	 * 
	 * @param __i The index to delete.
	 * @throws IndexOutOfBoundsException If the item is not valid.
	 * @since 2022/07/07
	 */
	@Api
	public void delete(int __i)
		throws IndexOutOfBoundsException
	{
		throw Debugging.todo();
		/*
		// Delete item
		this._items.remove(__i);
		
		// Update display
		this.__update();
		
		 */
	}
	
	@Api
	public void deleteAll()
	{
		throw Debugging.todo();
	}
	
	/**
	 * Returns the given form item.
	 *
	 * @param __i The index to get.
	 * @return The item.
	 * @throws IndexOutOfBoundsException If the index is not within range.
	 * @since 2019/05/19
	 */
	@Api
	public Item get(int __i)
		throws IndexOutOfBoundsException
	{
		throw Debugging.todo();
		/*
		return this._items.get(__i);
		
		 */
	}
	
	/**
	 * Returns the currently focused item in the form, or {@code null} if there
	 * is not item being focused.
	 *
	 * @return The current focus item.
	 * @since 2019/12/09
	 */
	@Api
	public Item getCurrent()
	{
		throw Debugging.todo();
	}
	
	/**
	 * {@inheritDoc}
	 * @since 2017/05/24
	 */
	@Override
	public int getHeight()
	{
		return super.__getHeight();
	}
	
	/**
	 * Returns the current layout policy for the form.
	 * 
	 * @return The form layout policy currently in effect, if there is none
	 * this will be {@code null}.
	 * @since 2021/11/26
	 */
	@Api
	public FormLayoutPolicy getLayoutPolicy()
	{
		FormLayoutPolicy layout = this._layout;
		if (layout.getClass() == __DefaultFormLayoutPolicy__.class)
			return null;
		
		return layout;
	}
	
	/**
	 * {@inheritDoc}
	 * @since 2017/05/24
	 */
	@Override
	public int getWidth()
	{
		return super.__getWidth();
	}
	
	@Api
	public void insert(int __a, Item __b)
	{
		throw Debugging.todo();
	}
	
	@Api
	public void set(int __a, Item __b)
	{
		throw Debugging.todo();
	}
	
	@Api
	public void setItemStateListener(ItemStateListener __isl)
	{
		throw Debugging.todo();
	}
	
	@Api
	public void setItemTraversalListener(ItemTraversalListener __itl)
	{
		throw Debugging.todo();
	}
	
	/**
	 * Sets the layout policy for the current form.
	 * 
	 * @param __layout The layout to set to, may be {@code null} to reset the
	 * policy to the default.
	 * @throws IllegalArgumentException If {@link FormLayoutPolicy#getForm()}
	 * does not match this form.
	 * @since 2021/11/26
	 */
	@Api
	public void setLayoutPolicy(FormLayoutPolicy __layout)
		throws IllegalArgumentException
	{
		/* {@squirreljme.error EB3p The layout belongs to a different
		form.} */
		if (__layout != null && __layout.getForm() != this)
			throw new IllegalArgumentException("EB3p");
		
		// Make sure this happens in the event loop as we might need to
		// update widgets and otherwise
		this._scritch.eventLoop().loopExecuteWait(
			new __ExecFormSetLayoutPolicy__(this, __layout));
	}
	
	/**
	 * Returns the number of items in the form.
	 *
	 * @return The number of form items.
	 * @since 2109/05/19
	 */
	@Api
	public int size()
	{
		throw Debugging.todo();
		/*
		return this._items.size();
		
		 */
	}
	
	/**
	 * {@inheritDoc}
	 * @since 2026/12/07
	 */
	@Override
	void __execRevalidate(DisplayState __parent)
	{
		// Setup super first
		super.__execRevalidate(__parent);
		
		// Arrange all the items on the form
		throw Debugging.todo();
	}
	
	/**
	 * Sets the layout policy for the current form, this is the actual
	 * implementation due to non-{@code final}.
	 * 
	 * @param __layout The layout to set to, may be {@code null} to reset the
	 * policy to the default.
	 * @throws IllegalArgumentException If {@link FormLayoutPolicy#getForm()}
	 * does not match this form.
	 * @since 2021/11/26
	 */
	@SerializedEvent
	@Async.Execute
	final void __execSetLayoutPolicy(FormLayoutPolicy __layout)
		throws IllegalArgumentException
	{
		// Initialize back to the default?
		if (__layout == null)
			this._layout = this._defaultLayout;
		
		// Otherwise a new layout
		else
			this._layout = __layout;
		
		// Revalidate this form to rearrange itself accordingly
		this.__execRevalidate(this.__state().currentDisplay());
	}
	
	/**
	 * {@inheritDoc}
	 * @since 2026/12/07
	 */
	@Override
	ScritchComponentBracket __scritchComponent()
	{
		// Return the form's container
		return this._scritchPanel;
	}
}


