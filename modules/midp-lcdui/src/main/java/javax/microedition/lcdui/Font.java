// -*- Mode: Java; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// ---------------------------------------------------------------------------

package javax.microedition.lcdui;

import cc.squirreljme.jvm.mle.ObjectShelf;
import cc.squirreljme.jvm.mle.PencilFontShelf;
import cc.squirreljme.jvm.mle.brackets.PencilFontBracket;
import cc.squirreljme.jvm.mle.constants.PencilFontFace;
import cc.squirreljme.jvm.mle.constants.PencilFontParam;
import cc.squirreljme.jvm.mle.exceptions.MLECallError;
import cc.squirreljme.jvm.mle.exceptions.MLECallErrorCode;
import cc.squirreljme.jvm.mle.scritchui.ScritchInterface;
import cc.squirreljme.runtime.cldc.annotation.Api;
import cc.squirreljme.runtime.cldc.debug.Debugging;
import cc.squirreljme.runtime.cldc.util.CharArrayCharSequence;
import cc.squirreljme.runtime.lcdui.font.FontUtilities;
import cc.squirreljme.runtime.lcdui.scritchui.DisplayManager;
import java.io.IOException;
import java.io.InputStream;
import java.util.ArrayList;
import java.util.List;
import org.intellij.lang.annotations.MagicConstant;
import org.jetbrains.annotations.NotNull;

import static cc.squirreljme.runtime.cldc.debug.ErrorCode.__error__;

/**
 * This class represents a font which is a representation of the glyphs which
 * are used to display text and pictographs.
 *
 * @since 2017/05/25
 */
@Api
public final class Font
{
	/** The monospace font. */
	@Api
	public static final int FACE_MONOSPACE =
		32;
	
	/** Proportional fonts. */
	@Api
	public static final int FACE_PROPORTIONAL =
		64;
	
	/** The system font. */
	@Api
	public static final int FACE_SYSTEM =
		0;
	
	/** The font used for input text. */
	@Api
	public static final int FONT_INPUT_TEXT =
		1;
	
	/** The text used to draw item and screen content, such as buttons. */
	@Api
	public static final int FONT_STATIC_TEXT =
		0;
	
	/** The font used for unfocused text on the idle screen. */
	@Api
	public static final int FONT_IDLE_TEXT =
		2;
	
	/** The font used for highlighted and focused text on the idle screen. */ 
	@Api
	public static final int FONT_IDLE_HIGHLIGHTED_TEXT =
		3;
	
	/** Large font size. */
	@Api
	public static final int SIZE_LARGE =
		16;
	
	/** Medium font size, this is the default. */
	@Api
	public static final int SIZE_MEDIUM =
		0;
	
	/** Small font size. */
	@Api
	public static final int SIZE_SMALL =
		8;
	
	/** Bold text. */
	@Api
	public static final int STYLE_BOLD =
		1;
	
	/** Italic (slanted) text. */
	@Api
	public static final int STYLE_ITALIC =
		2;
	
	/** Plain style text. */
	@Api
	public static final int STYLE_PLAIN =
		0;
	
	/** Underlined text. */
	@Api
	public static final int STYLE_UNDERLINED =
		4;
	
	/** The default font size. */
	private static final int _DEFAULT_FONT_SIZE =
		12;
	
	/** Built-in available fonts. */
	private static Font[] _BUILTIN_FONTS;
	
	/** The default font. */
	private static Font _DEFAULT_FONT;
	
	/** The bracket used to access the font. */
	final PencilFontBracket _font;
	
	/** The parameters for the font. */
	final int[] _fontParams;
	
	/** The name of this font. */
	private final String _name;
	
	/** The ScritchUI interface used. */
	private final ScritchInterface _scritch;
	
	/** The style of this font. */
	private final int _style;
	
	/** The pixel size of the font. */
	private final int _pixelsize;
	
	/** The face of the font. */
	private final int _face;
	
	/** The height of the font, is pre-calculated. */
	private int _height =
		-1;
	
	/**
	 * Initializes a font that wraps a bracket.
	 *
	 * @param __scritch The ScritchUI API.
	 * @param __bracket The bracket to wrap.
	 * @param __params Font parameters.
	 * @throws NullPointerException On null arguments.
	 * @since 2024/05/17
	 */
	Font(ScritchInterface __scritch, PencilFontBracket __bracket,
		int[] __params)
		throws NullPointerException
	{
		if (__scritch == null || __bracket == null || __params == null)
			throw new NullPointerException("NARG");
		
		// Store for later
		this._scritch = __scritch;
		this._font = __bracket;
		this._fontParams = __params;
		
		// Get information on the font
		this._name = PencilFontShelf.metricFontName(__bracket);
		
		// What is the face of this font?
		int face = PencilFontShelf.metricFontFace(__bracket);
		if ((face & PencilFontFace.MONOSPACE) != 0)
			this._face = Font.FACE_MONOSPACE;
		else
			this._face = Font.FACE_PROPORTIONAL;
		
		// Get pixel size of font
		this._pixelsize = PencilFontShelf.metricPixelSize(__bracket,
			__params, -1);
		
		// Font style directly maps
		this._style = PencilFontShelf.metricFontStyle(__bracket);
	}
	
	/**
	 * Returns the width of the specified character.
	 *
	 * @param __c The character to get the width of.
	 * @return The width of the given character.
	 * @since 2017/10/21
	 */
	@Api
	public int charWidth(char __c)
	{
		return PencilFontShelf.pixelCharWidth(this._font, this._fontParams,
			__c);
	}
	
	/**
	 * Returns the width of the specified characters, as if it were drawn
	 * on the screen.
	 *
	 * @param __c The characters to check.
	 * @param __o The offset.
	 * @param __l The length.
	 * @return The width of the string.
	 * @throws ArrayIndexOutOfBoundsException If the offset and/or length are
	 * negative or exceed the array bounds.
	 * @throws NullPointerException On null arguments.
	 * @since 2016/09/21
	 */
	@Api
	public int charsWidth(char[] __c, int __o, int __l)
		throws ArrayIndexOutOfBoundsException, NullPointerException
	{
		if (__c == null)
			throw new NullPointerException("NARG");
		if (__o < 0 || __l < 0 || (__o + __l) < 0 || (__o + __l) > __c.length)
			throw new ArrayIndexOutOfBoundsException("IOOB");
		
		// This is duplicated otherwise
		return this.__charSeqWidth(new CharArrayCharSequence(__c), __o, __l);
	}
	
	/**
	 * Derives a font using the given pixel size.
	 *
	 * @param __pixelSize The pixel size of the font.
	 * @return The derived font.
	 * @throws IllegalArgumentException If this font is a bitmap font and
	 * no font is available using that size.
	 * @since 2018/11/24
	 */
	@Api
	public Font deriveFont(int __pixelSize)
		throws IllegalArgumentException
	{
		return this.deriveFont(this.getStyle(), __pixelSize);
	}
	
	/**
	 * Derives a font using the given style and pixel size.
	 *
	 * @param __style The style of the font.
	 * @param __pixelSize The pixel size of the font.
	 * @return The derived font.
	 * @throws IllegalArgumentException If this font is a bitmap font and
	 * no font is available using that size, or the style is not valid.
	 * @since 2018/11/24
	 */
	@Api
	public Font deriveFont(int __style, int __pixelSize)
		throws IllegalArgumentException
	{
		/* {@squirreljme.error EB1t Invalid font style specified.
		(The style)} */
		if (__style != Font.STYLE_PLAIN && (__style & ~(Font.STYLE_UNDERLINED |
			Font.STYLE_BOLD | Font.STYLE_ITALIC)) != 0)
			throw new IllegalArgumentException(String.format("EB1t %d",
				__style));
		
		// Use default font size?
		if (__pixelSize == 0)
			__pixelSize = FontUtilities.logicalSizeToPixelSize(
				Font.SIZE_MEDIUM);
		
		/* {@squirreljme.error EB1u The pixel size of a font cannot be
		negative.} */
		else if (__pixelSize < 0)
			throw new IllegalArgumentException("EB1u");
		
		// Same exact font?
		if (this._style == __style && this._pixelsize == __pixelSize)
			return this;
		
		// Always use the same parameters as a base
		int[] oldParams = this._fontParams;
		int[] newParams = new int[PencilFontParam.NUM_PARAMS];
		ObjectShelf.arrayCopy(oldParams, 0,
			newParams, 0, PencilFontParam.NUM_PARAMS);
		
		// Set new parameters
		newParams[PencilFontParam.STYLE] = __style;
		newParams[PencilFontParam.PIXEL_SIZE] = __pixelSize;
		
		// Derive natively, we technically do not have to do the native call
		// however it is possible that there is a better choice of font that
		// is exactly or closer to the desired font
		ScritchInterface scritch = this._scritch;
		return new Font(scritch, scritch.environment()
			.fontDerive(this._font, newParams, newParams), newParams);
	}
	
	/**
	 * {@inheritDoc}
	 * @since 2018/12/01
	 */
	@Override
	public boolean equals(Object __o)
	{
		// Same object?
		if (__o == this)
			return true;
		
		// Not a font?
		if (!(__o instanceof Font))
			return false;
		
		Font o = (Font)__o;
		return this._pixelsize == o._pixelsize &&
			this._style == o._style &&
			this._name.equals(o._name) &&
			PencilFontShelf.equals(this._font, this._fontParams,
				o._font, o._fontParams);
	}
	
	/**
	 * This returns the ascent of the font from the top of the line to the
	 * average point where the tops of characters are.
	 *
	 * @return The ascent of the font.
	 * @since 2017/10/24
	 */
	@Api
	public int getAscent()
	{
		return PencilFontShelf.metricPixelAscent(this._font, this._fontParams,
			false);
	}
	
	/**
	 * Returns the baseline position of the font which will be the maximum
	 * baseline position of every character.
	 *
	 * @return The baseline of the font.
	 * @since 2018/11/29
	 */
	@Api
	public int getBaselinePosition()
	{
		return PencilFontShelf.metricPixelBaseline(
			this._font, this._fontParams);
	}
	
	/**
	 * This returns the descent of the font from the baseline of the font to
	 * the bottom of most alphanumeric characters.
	 *
	 * @return The descent of the font.
	 * @since 2017/10/24
	 */
	@Api
	public int getDescent()
	{
		return PencilFontShelf.metricPixelDescent(
			this._font, this._fontParams, false);
	}
	
	/**
	 * Returns the face of the font.
	 *
	 * @return The font face.
	 * @since 2018/12/13
	 */
	@Api
	public int getFace()
	{
		return this._face;
	}
	
	@Api
	public String getFamily()
	{
		throw Debugging.todo();
	}
	
	/**
	 * Returns the name of this font.
	 *
	 * @return The font name.
	 * @since 2018/12/01
	 */
	@Api
	public String getFontName()
	{
		return this._name;
	}
	
	/**
	 * Returns the standard height of a line for this font. This is equal
	 * to the sum of the leading, ascent, and the descent.
	 *
	 * @return The standard font height.
	 * @since 2017/10/20
	 */
	@Api
	public int getHeight()
	{
		int height = this._height;
		if (height == -1)
			this._height = (height = this.getLeading() + this.getAscent() +
				this.getDescent());
		return height;
	}
	
	/**
	 * Returns the standard leading of the font in pixels. The leading is the
	 * standard number of pixels which are between each line. The space is
	 * reserved between the descent of the first line and the ascent of the
	 * next line.
	 *
	 * @return The standard leading.
	 * @since 2017/10/24
	 */
	@Api
	public int getLeading()
	{
		return PencilFontShelf.metricPixelLeading(
			this._font, this._fontParams);
	}
	
	@Api
	public int getMaxAscent()
	{
		throw Debugging.todo();
	}
	
	@Api
	public int getMaxDescent()
	{
		throw Debugging.todo();
	}
	
	/**
	 * Returns the size of this font in pixels.
	 *
	 * @return The font size in pixels.
	 * @since 2018/11/24
	 */
	@Api
	public int getPixelSize()
	{
		return this._pixelsize;
	}
	
	/**
	 * Returns the logical size of the font.
	 *
	 * @return The logical font size.
	 * @since 2018/11/24
	 */
	@Api
	public int getSize()
	{
		return FontUtilities.pixelSizeToLogicalSize(this._pixelsize);
	}
	
	/**
	 * Gets the style of the font.
	 *
	 * @return The style used.
	 * @since 2018/11/24
	 */
	@Api
	public int getStyle()
	{
		return this._style;
	}
	
	/**
	 * {@inheritDoc}
	 * @since 2017/10/20
	 */
	@Override
	public int hashCode()
	{
		return this._name.hashCode() ^
			this._style ^
			this._pixelsize;
	}
	
	@Api
	public boolean isBold()
	{
		throw Debugging.todo();
	}
	
	@Api
	public boolean isItalic()
	{
		throw Debugging.todo();
	}
	
	@Api
	public boolean isPlain()
	{
		throw Debugging.todo();
	}
	
	@Api
	public boolean isUnderlined()
	{
		throw Debugging.todo();
	}
	
	/**
	 * Returns the width of the specified string in pixels.
	 *
	 * @param __s The string to get the width.
	 * @return The width of the string in pixels.
	 * @throws NullPointerException On null arguments.
	 * @since 2017/10/21
	 */
	@Api
	public int stringWidth(String __s)
		throws NullPointerException
	{
		if (__s == null)
			throw new NullPointerException("NARG");
		
		return this.substringWidth(__s, 0, __s.length());
	}
	
	/**
	 * Returns the width of the specified sub-string in pixels.
	 *
	 * @param __s The string to get the width.
	 * @param __o The offset into the string.
	 * @param __l The number of characters to count.
	 * @return The width of the string in pixels.
	 * @throws NullPointerException On null arguments.
	 * @throws StringIndexOutOfBoundsException If the string index is not
	 * within bounds.
	 * @since 2017/10/21
	 */
	@Api
	public int substringWidth(String __s, int __o, int __l)
		throws NullPointerException, StringIndexOutOfBoundsException
	{
		if (__s == null)
			throw new NullPointerException("NARG");
		if (__o < 0 || __l < 0 || (__o + __l) < 0 ||
			(__o + __l) > __s.length())
			throw new StringIndexOutOfBoundsException("IOOB");
		
		// This is duplicated otherwise
		return this.__charSeqWidth(__s, __o, __l);
	}
	
	
	/**
	 * Returns the width of the specified sub-string in pixels.
	 *
	 * @param __s The string to get the width.
	 * @param __o The offset into the string.
	 * @param __l The number of characters to count.
	 * @return The width of the string in pixels.
	 * @throws NullPointerException On null arguments.
	 * @throws StringIndexOutOfBoundsException If the string index is not
	 * within bounds.
	 * @since 2026/09/21
	 */
	@Api
	public int __charSeqWidth(CharSequence __s, int __o, int __l)
		throws NullPointerException, StringIndexOutOfBoundsException
	{
		if (__s == null)
			throw new NullPointerException("NARG");
		if (__o < 0 || __l < 0 || (__o + __l) < 0 ||
			(__o + __l) > __s.length())
			throw new StringIndexOutOfBoundsException("IOOB");
		
		// Access this font always
		PencilFontBracket font = this._font;
		int[] fontParams = this._fontParams;
		
		// Basic width calculation
		int totalW = 0;
		for (int i = 0, at = __o; i < __l; i++, at++)
		{
			// Get character here
			char c = __s.charAt(at);
			
			// Add to the width
			totalW += PencilFontShelf.pixelCharWidth(font, fontParams, c);
		}
		
		// Give the total
		return totalW;
	}
	
	@Api
	public static Font createFont(InputStream __data)
		throws IOException
	{
		throw Debugging.todo();
	}
	
	/**
	 * Returns all the fonts which are available.
	 *
	 * @return All the available fonts.
	 * @since 2018/11/24
	 */
	@Api
	public static Font[] getAvailableFonts()
	{
		// Already read these fonts?
		Font[] rv = Font._BUILTIN_FONTS;
		if (rv != null)
			return rv.clone();
		
		DisplayManager manager = DisplayManager.instance();
		
		// Obtain built-in fonts
		ScritchInterface scritch = manager.scritch();
		PencilFontBracket[] builtin = scritch.environment()
			.builtinFonts();
		
		throw Debugging.todo();
		/*
		// Wrap built-in fonts
		int n = builtin.length;
		rv = new Font[n]; 
		for (int i = 0; i < n; i++)
			rv[i] = new Font(scritch, builtin[i]);
		
		// Cache and use
		Font._BUILTIN_FONTS = rv;
		return rv.clone();
		
		 */
	}
	
	/**
	 * Returns all the fonts which are available on the system using the
	 * standard font size.
	 *
	 * @param __style The style of the font, may be a combination of styles.
	 * @return An array of matching font and styles.
	 * @throws IllegalArgumentException If the parameters are not correct.
	 * @since 2017/05/25
	 */
	@Api
	public static Font[] getAvailableFonts(int __style)
		throws IllegalArgumentException
	{
		/* {@squirreljme.error EB1v Invalid font style specified. (The style)} */
		if ((__style & ~(Font.STYLE_PLAIN | Font.STYLE_ITALIC |
			Font.STYLE_UNDERLINED | Font.STYLE_BOLD)) != 0)
			throw new IllegalArgumentException(String.format("EB1v %d",
				__style));
		
		List<Font> rv = new ArrayList<>();
		for (Font f : Font.getAvailableFonts())
			try
			{
				rv.add(f.deriveFont(__style, f.getPixelSize()));
			}
			catch (IllegalArgumentException e)
			{
			}
		
		return rv.<Font>toArray(new Font[rv.size()]);
	}
	
	/**
	 * Returns all the fonts which are available in the given format.
	 *
	 * @param __face The font face, this is a single value, one of:
	 * {@link Font#FACE_SYSTEM}, {@link Font#FACE_MONOSPACE}, or
	 * {@link Font#FACE_PROPORTIONAL}.
	 * @param __style The style of the font, this may be a combination of
	 * values, one of: {@link Font#STYLE_BOLD}, {@link Font#STYLE_ITALIC},
	 * {@link Font#STYLE_PLAIN}, or {@link Font#STYLE_UNDERLINED}.
	 * @param __pxs The pixel size of the font.
	 * @return The available fonts.
	 * @throws IllegalArgumentException If the parameters are not correct.
	 * @since 2018/11/24
	 */
	@Api
	public static Font[] getAvailableFonts(int __face, int __style, int __pxs)
		throws IllegalArgumentException
	{
		/* {@squirreljme.error EB1w Invalid font style specified. (The style)} */
		if ((__style & ~(Font.STYLE_PLAIN | Font.STYLE_ITALIC |
			Font.STYLE_UNDERLINED | Font.STYLE_BOLD)) != 0)
			throw new IllegalArgumentException(String.format("EB1w %d",
				__style));
		
		// Need to filter by face, then derive
		List<Font> rv = new ArrayList<>();
		for (Font f : Font.getAvailableFonts())
		{
			// Has the wrong face, ignore
			if (f.getFace() != __face)
				continue;
			
			// Derive it
			try
			{
				rv.add(f.deriveFont(__style, __pxs));
			}
			catch (IllegalArgumentException e)
			{
			}
		}
		
		return rv.<Font>toArray(new Font[rv.size()]);
	}
	
	/**
	 * Returns the default system font.
	 *
	 * @return The default system font.
	 * @since 2017/05/24
	 */
	@Api
	public static Font getDefaultFont()
	{
		// Use cached default
		Font rv = Font._DEFAULT_FONT;
		if (rv != null)
			return rv;
		
		// Use a sensible default
		rv = Font.getFont(Font.FACE_PROPORTIONAL, Font.STYLE_PLAIN,
			Font.SIZE_MEDIUM);
		if (rv == null)
			rv = Font.getAvailableFonts()[0];
		
		Font._DEFAULT_FONT = rv;
		return rv;
	}
	
	/**
	 * Returns the font by the given specifier.
	 *
	 * @param __spec The specifier of the font to get.
	 * @return The font for the given specifier.
	 * @throws IllegalArgumentException If the specifier is not valid.
	 * @since 2018/11/24
	 */
	@Api
	public static Font getFont(int __spec)
		throws IllegalArgumentException
	{
		/* {@squirreljme.error EB1x Invalid font specifiers.
		(The specifiers)} */
		if (__spec != Font.FONT_INPUT_TEXT &&
			__spec != Font.FONT_STATIC_TEXT &&
			__spec != Font.FONT_IDLE_TEXT &&
			__spec != Font.FONT_IDLE_HIGHLIGHTED_TEXT)
			throw new IllegalArgumentException("EB1x " + __spec);
		
		// This is always the default font
		return Font.getDefaultFont();
	}
	
	/**
	 * Locates a font which matches the specified parameters the closest, a
	 * font will always be returned if the parameters do not match.
	 *
	 * @param __face The font face, this is a single value, one of:
	 * {@link Font#FACE_SYSTEM}, {@link Font#FACE_MONOSPACE}, or
	 * {@link Font#FACE_PROPORTIONAL}.
	 * @param __style The style of the font, this may be a combination of
	 * values, one of: {@link Font#STYLE_BOLD}, {@link Font#STYLE_ITALIC},
	 * {@link Font#STYLE_PLAIN}, or {@link Font#STYLE_UNDERLINED}.
	 * @param __size The size of the font, this is a single value, one of:
	 * {@link Font#SIZE_SMALL}, {@link Font#SIZE_MEDIUM}, or
	 * {@link Font#SIZE_LARGE}.
	 * @return The nearest font which matches the specified parameters.
	 * @throws IllegalArgumentException If the input parameters are not valid.
	 * @since 2017/05/25
	 */
	@Api
	public static Font getFont(
		@MagicConstant(flagsFromClass = Font.class) int __face,
		int __style, int __size)
		throws IllegalArgumentException
	{
		/* {@squirreljme.error EB1y Invalid font face specified. (The face)} */
		if ((__face & ~(Font.FACE_SYSTEM | Font.FACE_MONOSPACE |
			Font.FACE_PROPORTIONAL)) != 0 || Integer.bitCount(__face) > 1)
			throw new IllegalArgumentException(String.format("EB1y %d",
				__face));
		
		/* {@squirreljme.error EB1z Invalid font size specified. (The size)} */
		if ((__size & ~(Font.SIZE_SMALL | Font.SIZE_MEDIUM |
			Font.SIZE_LARGE)) != 0 || Integer.bitCount(__size) > 1)
			throw new IllegalArgumentException(String.format("EB1z %d",
				__size));
		
		// Setup parameters for input/output
		int[] params = new int[PencilFontParam.NUM_PARAMS];
		params[PencilFontParam.STYLE] = __style;
		params[PencilFontParam.PIXEL_SIZE] = 
			FontUtilities.logicalSizeToPixelSize(__size);
		
		// Lookup font
		return Font.__byFace(FontUtilities.faceToPencil(__face),
			__style, FontUtilities.logicalSizeToPixelSize(__size), 
			params);
	}
	
	/**
	 * Returns a font which matches the given name.
	 *
	 * @param __name The name of the font to find.
	 * @param __style The style to use.
	 * @param __pxs The pixel size of the font.
	 * @return The font.
	 * @throws IllegalArgumentException If no font was found or the style
	 * and/or pixel size were not correct.
	 * @throws NullPointerException On null arguments.
	 * @since 2018/11/24
	 */
	@Api
	public static Font getFont(String __name, int __style, int __pxs)
		throws IllegalArgumentException, NullPointerException
	{
		if (__name == null)
			throw new NullPointerException("NARG");
		
		// TODO: Use a real font name
		Debugging.todoNote("Use real font name and derivation.");
		
		// Fallback to a logical font in the event the font does not actually
		// exist in the system
		// Setup parameters for input/output
		int[] params = new int[PencilFontParam.NUM_PARAMS];
		params[PencilFontParam.STYLE] = __style;
		params[PencilFontParam.PIXEL_SIZE] = __pxs;
		
		// Lookup font
		return Font.__byFace(FontUtilities.faceNameToPencil(__name),
			__style, __pxs, params);
	}
	
	/**
	 * Returns the pixel size of the given font.
	 *
	 * @param __name The name of the font.
	 * @return The pixel size of the font.
	 * @throws IllegalArgumentException If the font does not exist.
	 * @throws NullPointerException On null arguments.
	 * @since 2018/11/24
	 */
	@Api
	public static int getPixelSize(String __name)
		throws IllegalArgumentException, NullPointerException
	{
		if (__name == null)
			throw new NullPointerException("NARG");
		
		for (Font f : Font.getAvailableFonts())
			if (__name.equals(f.getFontName()))
				return f.getPixelSize();
		
		/* {@squirreljme.error EB21 No font with the given name exists.
		(The font name)} */
		throw new IllegalArgumentException("EB21 " + __name);
	}
	
	/**
	 * Returns the style of the given font.
	 *
	 * @param __name The name of the font.
	 * @return The style of the font.
	 * @throws IllegalArgumentException If the font does not exist.
	 * @throws NullPointerException On null arguments.
	 * @since 2018/11/24
	 */
	@Api
	public static int getStyle(String __name)
		throws IllegalArgumentException, NullPointerException
	{
		if (__name == null)
			throw new NullPointerException("NARG");
		
		for (Font f : Font.getAvailableFonts())
			if (__name.equals(f.getFontName()))
				return f.getStyle();
		
		/* {@squirreljme.error EB22 No font with the given name exists.
		(The font name)} */
		throw new IllegalArgumentException("EB2g " + __name);
	}
	
	/**
	 * Locates the given font by face.
	 *
	 * @param __face The face to locate.
	 * @param __style The style of the font.
	 * @param __pixelSize The size of the font.
	 * @param __params The parameters of the font.
	 * @return The resultant font.
	 * @throws NullPointerException On null arguments.
	 * @since 2026/06/15
	 */
	private static @NotNull Font __byFace(
		@MagicConstant(flagsFromClass = PencilFontFace.class) int __face,
		int __style, int __pixelSize, int[] __params)
		throws NullPointerException
	{
		if (__params == null)
			throw new NullPointerException("NARG");
		
		// Try to locate a font with a matching face and parameter set
		DisplayManager manager = DisplayManager.instance();
		ScritchInterface scritch = manager.scritch();
		PencilFontBracket found;
		
		// Finding a font may fail
		try
		{
			found = scritch.environment().fontByFace(__face, __params, 
				__params);
		}
		catch (MLECallError __e)
		{
			// Some other distinction?
			if (__e.distinction != MLECallErrorCode.INVALID_FONT)
				throw __e;
			
			// Consider as not found
			found = null;
		}
		
		// If not found, fallback to the very baseline fallback font just so
		// something actually works
		if (found == null)
		{
			// Use this font
			found = scritch.environment().builtinFonts()[0];
			
			// Restore parameters
			__params[PencilFontParam.STYLE] = __style;
			__params[PencilFontParam.PIXEL_SIZE] = __pixelSize;
		}
		
		// Setup font otherwise
		return new Font(scritch, found, __params);
	}
}


