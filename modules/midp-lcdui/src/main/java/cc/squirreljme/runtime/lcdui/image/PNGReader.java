// -*- Mode: Java; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// ---------------------------------------------------------------------------

package cc.squirreljme.runtime.lcdui.image;

import cc.squirreljme.jvm.mle.ObjectShelf;
import cc.squirreljme.jvm.mle.callbacks.NativeImageLoadCallback;
import cc.squirreljme.runtime.cldc.debug.Debugging;
import cc.squirreljme.runtime.midlet.MeepRuntime;
import java.io.ByteArrayInputStream;
import java.io.DataInputStream;
import java.io.IOException;
import java.io.InputStream;
import java.util.Arrays;
import net.multiphasicapps.io.CRC32Calculator;
import net.multiphasicapps.io.ChecksumInputStream;
import net.multiphasicapps.io.SizeLimitedInputStream;
import net.multiphasicapps.io.ZLibDecompressor;

/**
 * This class parses PNG images.
 *
 * PNG specifications:
 *  * http://www.libpng.org/pub/png/pngdocs.html
 *  * http://www.libpng.org/pub/png/spec/iso/index-object.html
 *  * https://www.w3.org/TR/PNG/
 *  * https://tools.ietf.org/html/rfc2083
 *
 * @since 2017/02/28
 */
public class PNGReader
	implements ImageReader
{
	/** The input source. */
	protected final DataInputStream in;
	
	/** The image loader to use. */
	protected final NativeImageLoadCallback loader;
	
	/** Are indexed pixels desired? */
	private boolean _wantIndexed;
	
	/** Image width. */
	private int _width;
	
	/** Scanline length. */
	private int _scanLen;
	
	/** Image height. */
	private int _height;
	
	/** The bit depth. */
	private int _bitDepth;
	
	/** The color type. */
	private int _colorType;
	
	/** Is adam7 interlacing being used? */
	private boolean _adamSeven;
	
	/** RGB image data. */
	private int[] _argb;
	
	/** Palette data. */
	private int[] _palette;
	
	/** Was an alpha channel used? */
	private boolean _hasAlpha;
	
	/** Initial value for read Y position, for multiple IDAT chunks. */
	private int _initVy;
	
	/** Initial value for read X position, for multiple IDAT chunks. */
	private int _initVx;
	
	/** The number of colors used. */
	private int _numColors;
	
	/** The maximum number of permitted colors. */
	private int _maxColors;
	
	/**
	 * Initializes the PNG parser.
	 *
	 * @param __in The input stream.
	 * @param __loader The loader to use.
	 * @throws NullPointerException On null arguments.
	 * @since 2017/02/28
	 */
	public PNGReader(InputStream __in, NativeImageLoadCallback __loader)
		throws NullPointerException
	{
		// Check
		if (__in == null || __loader == null)
			throw new NullPointerException("NARG");
		
		// Set
		this.in = new DataInputStream(__in);
		this.loader = __loader;
	}
	
	/**
	 * Parses the PNG image data.
	 *
	 * @throws IOException On read errors.
	 * @since 2017/02/28
	 */
	public void parse()
		throws IOException
	{
		DataInputStream in = this.in;
		NativeImageLoadCallback loader = this.loader;
		
		/* {@squirreljme.error EB0t Illegal PNG magic number.} */
		if (in.readUnsignedByte() != 137 ||
			in.readUnsignedByte() != 80 ||
			in.readUnsignedByte() != 78 ||
			in.readUnsignedByte() != 71 ||
			in.readUnsignedByte() != 13 ||
			in.readUnsignedByte() != 10 ||
			in.readUnsignedByte() != 26 ||
			in.readUnsignedByte() != 10)
			throw new IOException("EB0t");
		
		// Some J2ME games such as Bobby Carrot have invalid PNG files that
		// contain a tRNS chunk after the IDAT chunk. This violates the PNG
		// standard so the image chunk has to cached and process later,
		// otherwise the images will be corrupt.
		byte[] imageChunk = null;
		
		// Keep reading chunks in the file
		for (;;)
		{
			// {@squirreljme.erorr EB1l Length of chunk is negative.}
			int len = in.readInt();
			if (len < 0)
				throw new IOException("EB1l");
			
			// Setup data stream for reading packet data, do not propogate
			// close
			int lastType = 0;
			int beforeClose = 0;
			boolean ignoreCrc = false;
			CRC32Calculator crc = new CRC32Calculator(true, true,
				0x04C11DB7, 0xFFFFFFFF, 0xFFFFFFFF);
			try (DataInputStream data = new DataInputStream(
				new SizeLimitedInputStream(new ChecksumInputStream(crc, in),
				len + 4, true, false)))
			{
				// Read the packet type
				int type = data.readInt();
				lastType = type;
				
				// End of PNG, stop processing
				if (type == 0x49454E44)
				{
					// Ignore CRC if end of PNG reached
					ignoreCrc = true;
					break;
				}
				
				// Depends on the type
				switch (type)
				{
						// Header
					case 0x49484452:
						this.__parseHeader(data);
						break;
						
						// Palette
					case 0x504c5445:
						this.__parsePalette(data, len);
						break;
						
						// Image data
					case 0x49444154:
						// There may be multiple consecutive IDAT chunks which
						// just continue where the previous one left off, so
						// just smash them together
						if (imageChunk != null)
						{
							// Read chunk data, decompress the data
							// additionally so that the decoder does not need
							// to worry about the data being compressed at
							// all...
							byte[] xtrachunk = __PNGUtil__.__chunkLater(data);
							
							// Setup new array which contains the original
							// data but has more space
							int gn = imageChunk.length;
							int xn = xtrachunk.length;
							int nl = gn + xn;
							imageChunk = Arrays.copyOf(imageChunk, nl);
							
							// Write in all the data
							// for (int i = 0, o = gn; i < xn; i++, o++)
							// 	imageChunk[o] = xtrachunk[i];
							ObjectShelf.arrayCopy(xtrachunk, 0,
								imageChunk, gn, xn);
						}
						
						// The first chunk
						else
							imageChunk = __PNGUtil__.__chunkLater(data);
						break;
						
						// Transparency information
					case 0x74524E53:
						this.__parseAlpha(data, len);
						break;
						
						// Suggested Palette (MIDP 3+)
					case 0x73504C54:
						if (MeepRuntime.versionLeast(3, 0))
							Debugging.todoNote("MIDP 3 PNG 1.2 sPLT");
						break;
					
						// Unknown, ignore the CRC for chunks we are not
						// looking at 
					default:
						ignoreCrc = true;
						break;
				}
				
				// What is the current CRC before close?
				beforeClose = crc.checksum();
			}
			
			// MIDP 2 is PNG 1.0 and MIDP 3 is PNG 1.2, these are effectively
			// the same as 1.2 introduces a few more chunks. The wording in the
			// specification is exactly: "It is strongly recommended that
			// decoders should verify the CRC on each chunk.", as this is
			// a recommendation and not a requirement, this is a warning
			int want = in.readInt();
			int real = crc.checksum();
			if (!ignoreCrc && want != real && want != beforeClose)
				Debugging.notice("Ignoring invalid CRC PNG due to RFC " +
					"SHOULD (chunk %08x wants %08x, it was %08x or %08x).",
					lastType, want, real, beforeClose);
		}
		
		/* {@squirreljme.error EB0v No image data has been loaded.} */
		int[] argb = this._argb;
		if (argb == null || imageChunk == null)
			throw new IOException("EB0v");
		
		// Is an alpha channel being used?
		if (!this._hasAlpha)
		{
			// Force all pixels to opaque
			for (int i = 0; i < argb.length; i++)
				argb[i] |= 0xFF_000000;
			
			// Make all pixels opaque in the palette
			int[] palette = this._palette;
			if (palette != null)
				for (int i = 0, n = palette.length; i < n; i++)
					palette[i] |= 0xFF_000000;
		}
		
		/* {@squirreljme.error EB0w Unsupported bit-depth. (The bitdepth)} */
		int bitDepth = this._bitDepth;
		if (Integer.bitCount(bitDepth) != 1 || bitDepth > 8)
			throw new IOException("EB0w " + bitDepth);
		
		/* {@squirreljme.error EB0x Adam7 interlacing not supported.} */
		if (this._adamSeven)
			throw new IOException("EB0x");
		
		/* {@squirreljme.error EB0y Paletted PNG image has no palette.} */
		if (this._colorType == 3 && this._palette == null)
			throw new IOException("EB0y");
		
		// Process the image chunk now that the other information was read
		// Note that the chunk needs to be unfiltered first
		int colorType = this._colorType;
		try (InputStream data = new ByteArrayInputStream(this.__unfilter(
			new ZLibDecompressor(new ByteArrayInputStream(imageChunk)),
				this.__determineUnfilterBpp())))
		{
			// Grayscale or Indexed
			if (colorType == 0 || colorType == 3)
				this.__pixelIndexed(data, (colorType == 3));
			
			// RGB(A)
			else if (colorType == 2 || colorType == 6)
				this.__pixelsRGB(data, (colorType == 6));
			
			// YA (Grayscale + Alpha)
			else
				this.__pixelsYA(data);
		}
		
		// Create image
		loader.initialize(this._width, this._height,
			false, false);
		loader.addImage(argb, 0, argb.length,
			0, this._hasAlpha);
	}
	
	/**
	 * Determines the total number of bytes that represent a single pixel,
	 * rounded up.
	 * 
	 * @return The bytes per pixel.
	 * @since 2022/06/14
	 */
	private int __determineUnfilterBpp()
	{
		// These are used in the calculations
		int colorType = this._colorType;
		int bitDepth = this._bitDepth;
		
		// Determine the number of bytes per pixel, needed for unfiltering
		// Since these refer to previous pixels rather than previous bytes
		// in the algorithm
		switch (colorType)
		{
			// Grayscale or Indexed
			case __PNGConst__.COLORTYPE_GRAYSCALE:
			case __PNGConst__.COLORTYPE_INDEXED:
				return __PNGUtil__.__roundNumBitsToByte(bitDepth);
				
				// RGB
			case __PNGConst__.COLORTYPE_RGB:
				return __PNGUtil__.__roundNumBitsToByte(bitDepth * 3);
			
				// RGBA
			case __PNGConst__.COLORTYPE_RGBA:
				return __PNGUtil__.__roundNumBitsToByte(bitDepth * 4);
			
				// YA (Grayscale + Alpha), aka 4
			default:
				return __PNGUtil__.__roundNumBitsToByte(bitDepth * 2);
		}
	}
	
	/**
	 * Parses the alpha transparency data.
	 *
	 * @param __in The stream to read data from.
	 * @param __dlen The data length/
	 * @throws IOException On parse errors.
	 * @throws NullPointerException On null arguments.
	 * @since 2019/04/14
	 */
	private void __parseAlpha(DataInputStream __in, int __dlen)
		throws IOException, NullPointerException
	{
		// Check
		if (__in == null)
			throw new NullPointerException("NARG");
		
		int[] palette = this._palette;
		int colortype = this._colorType;
		int numPals = (palette != null ? palette.length : 0);
		int numColors = this._numColors;
		
		// Force alpha channel to be set
		this._hasAlpha = true;
		
		// Alpha values for grayscale or true-color
		if (colortype == 0)
		{
			// Read double-byte values
			for (int at = 0;;)
			{
				// Read in color
				int col = __in.read();
				int ign = __in.read();
				
				// EOF?
				if ((col | ign) < 0)
					break;
				
				// Find color to remove the alpha channel from the palette
				for (int p = 0; p < numPals; p++)
					if (palette[p] == col)
						palette[p] &= 0xFFFFFF;
			}
		}
		
		// Alpha values for indexed values
		else if (colortype == 3)
		{
			// Read as many entries as possible
			int i = 0;
			for (; i < numColors; i++)
			{
				int val = __in.read();
				
				// Reached end of data, the rest are implied opaque
				if (val < 0)
					break;
				
				// Fill in color
				palette[i] |= ((val & 0xFF) << 24);
			}
			
			// The alpha data can be short, which means that all of
			// the following colors are fully opaque
			for (; i < numColors; i++)
				palette[i] |= 0xFF_000000;
		}
	}
	
	/**
	 * Parses the PNG header.
	 *
	 * @param __in The stream to read data from.
	 * @throws IOException On parse errors.
	 * @throws NullPointerException On null arguments.
	 * @since 2017/02/28
	 */
	private void __parseHeader(DataInputStream __in)
		throws IOException, NullPointerException
	{
		// Check
		if (__in == null)
			throw new NullPointerException("NARG");
		
		/* {@squirreljme.error EB0z Image has zero or negative width.
		(The width)} */
		int width = __in.readInt();
		if (width <= 0)
			throw new IOException(String.format("EB0z %d", width));
		this._width = width;
		
		/* {@squirreljme.error EB10 Image has zero or negative height. (The
		height)} */
		int height = __in.readInt();
		if (height <= 0)
			throw new IOException(String.format("EB10 %d", height));
		this._height = height;
		
		// Debug
		Debugging.debugNote("Size: %dx%d%n", width, height);
		
		// Read the bit depth and the color type
		int bitDepth = __in.readUnsignedByte();
		int colorType = __in.readUnsignedByte();
		
		/* {@squirreljme.error EB11 Invalid PNG bit depth.
		(The bit depth)} */
		if (Integer.bitCount(bitDepth) != 1 || bitDepth < 0 || bitDepth > 16)
			throw new IOException(String.format("EB11 %d", bitDepth));
		
		/* {@squirreljme.error EB12 Invalid PNG bit depth and color type
		combination. (The color type; The bit depth)} */
		if ((bitDepth < 8 && (colorType != __PNGConst__.COLORTYPE_GRAYSCALE && 
				colorType != __PNGConst__.COLORTYPE_INDEXED)) ||
			(bitDepth > 8 && colorType == __PNGConst__.COLORTYPE_INDEXED))
			throw new IOException(String.format("EB12 %d %d", colorType,
				bitDepth));
			
		// Set
		this._bitDepth = bitDepth;
		this._colorType = colorType;
		
		// These two color types have alpha, this field may be set later on
		// if a transparency chunk was found
		boolean hasAlpha = (colorType == __PNGConst__.COLORTYPE_4 ||
			colorType == __PNGConst__.COLORTYPE_RGBA);
		this._hasAlpha = hasAlpha;
		
		// Determine number of channels
		int channels = (colorType == 0 || colorType == 3 ? 1 :
			(colorType == __PNGConst__.COLORTYPE_RGB ? 3 :
			(colorType == __PNGConst__.COLORTYPE_4 ? 2 :
			(colorType == __PNGConst__.COLORTYPE_RGBA ? 4 : 1))));
		
		// Scan length, 7 extra bits are added for any needed padding if there
		// is any
		this._scanLen = ((width * channels * bitDepth) + 7) / 8;
		
		/* {@squirreljme.error EB13 Only deflate compressed PNG images are
		supported. (The compression method)} */
		int compMethod = __in.readUnsignedByte();
		if (compMethod != 0)
			throw new IOException(String.format("EB13 %d", compMethod));
		
		/* {@squirreljme.error EB14 Only adapative filtered PNGs are supported.
		(The filter type)} */
		int filter = __in.readUnsignedByte();
		if (filter != 0)
			throw new IOException(String.format("EB14 %d", filter));
		
		/* {@squirreljme.error EB15 Unsupported PNG interlace method. (The
		interlace type)} */
		int interlace = __in.readUnsignedByte();
		if (interlace != 0 && interlace != 1)
			throw new IOException(String.format("EB15 %d", interlace));
		this._adamSeven = (interlace == 1);
		
		// Allocate image buffer
		this._argb = new int[width * height];
		
		// If this is grayscale, then force a palette to be initialized so the
		// colors are more easily read without needing to process them further
		// So all values are treated as indexed
		if (colorType == 0)
		{
			// 2^d colors available
			int numColors = (1 << bitDepth);
			
			// Build palette, force everything to opaque, it will be cleared
			// later
			int[] palette = new int[numColors];
			for (int i = 0; i < numColors; i++)
			{
				int gray = (i * 255) / (numColors - 1);
				palette[i] = 0xFF000000 | (gray << 16) | (gray << 8) | gray;
			}
			
			// Set
			this._palette = palette;
		}
	}
	
	/**
	 * Parses the PNG palette.
	 *
	 * @param __in The stream to read data from.
	 * @param __len The length of the palette data.
	 * @throws IOException On parse errors.
	 * @throws NullPointerException On null arguments.
	 * @since 2017/02/28
	 */
	private void __parsePalette(DataInputStream __in, int __len)
		throws IOException, NullPointerException
	{
		// Check
		if (__in == null)
			throw new NullPointerException("NARG");
		
		// Ignore the palette if this is not an indexed image
		if (this._colorType != 3)
			return;
		
		// Determine the number of colors
		int numColors = __len / 3;
		int maxColors = 1 << this._bitDepth;
		if (numColors > maxColors)
			numColors = maxColors;
		
		// Set
		this._numColors = numColors;
		this._maxColors = maxColors;
		
		// Load palette data, any remaining colors are left uninitialized and
		// are fully transparent or just black
		int[] palette = new int[maxColors];
		this._palette = palette;
		for (int i = 0; i < numColors; i++)
		{
			int r = __in.readUnsignedByte();
			int g = __in.readUnsignedByte();
			int b = __in.readUnsignedByte();
			
			// Fill in color
			palette[i] = (r << 16) | (g << 8) | b;
		}
		
		// Notify that a palette was set
		this._wantIndexed =
			this.loader.setPalette(palette, 0, maxColors, 
				true, -1);
	}
	
	/**
	 * Decodes grayscale/indexed image data.
	 *
	 * @param __dis Input Stream.
	 * @param __idx Indexed colors instead of just grayscale?
	 * @throws IOException On read errors.
	 * @throws NullPointerException On null arguments.
	 * @since 2019/04/15
	 */
	private void __pixelIndexed(InputStream __dis, boolean __idx)
		throws IOException, NullPointerException
	{
		if (__dis == null)
			throw new NullPointerException("NARG");
			
		int[] argb = this._argb;
		int[] palette = this._palette;
		int width = this._width;
		int height = this._height;
		int bitDepth = this._bitDepth;
		int bitMask = (1 << bitDepth) - 1;
		
		// Do not translate paletted colors, get their raw index values?
		boolean wantIndexed = __idx && this._wantIndexed;
		int paletteSize = (__idx ? this._numColors : palette.length);

		int o = 0;
		
		// Indexed images must be read row-by-row due to possible padding. Any
		// remaining bits at the last byte of a scanline must be ignored since
		// their contents are undefined.
		for (int y = 0; y < height; y++)
		{
			int remainingBits = 0;
			int v = 0;

			for (int x = 0; x < width; x++)
			{
				if (remainingBits == 0)
				{
					// Has any byte hit EOF? Notify as a decode error.
					v = __dis.read();
					if (v < 0)
					{
						Debugging.notice("PNG has truncated pixel data.");
						break;
					}
				
					remainingBits = 8;
				}
				
				remainingBits -= bitDepth;
				int index = (v >>> remainingBits) & bitMask;

				// Referencing an invalid palette index is a decode error.
				if (index >= paletteSize)
					throw new IOException("Invalid palette index: " + index);
				
				argb[o++] = (wantIndexed ? index : palette[index]);
			}

			// We don't care about whatever remains in the "v" packed byte, as
			// it's all padding and must be ignored.
		}
	}
	
	/**
	 * Decodes RGB or RGBA image data.
	 *
	 * @param __dis Input Stream.
	 * @param __alpha RGBA is used?
	 * @throws IOException On read errors.
	 * @throws NullPointerException On null arguments.
	 * @since 2019/04/15
	 */
	private void __pixelsRGB(InputStream __dis, boolean __alpha)
		throws IOException, NullPointerException
	{
		if (__dis == null)
			throw new NullPointerException("NARG");
		
		// Get output
		int[] argb = this._argb;
		int width = this._width,
			height = this._height,
			limit = width * height;
		
		// Keep reading in data
		for (int o = 0; o < limit; o++)
		{
			// Read in all values, the mask is used to keep the sign bit in
			// place but also cap the value to 255!
			int r = __dis.read() & __PNGConst__.SIGN_MASK;
			int g = __dis.read() & __PNGConst__.SIGN_MASK;
			int b = __dis.read() & __PNGConst__.SIGN_MASK;
			int a = (__alpha ? (__dis.read() & __PNGConst__.SIGN_MASK) : 0xFF);
			
			// Has any byte hit EOF? Notify as a decode error.
			if ((r | g | b | a) < 0)
			{
				Debugging.notice("PNG has truncated RGB data.");
				break;
			}
			
			// Write pixel
			argb[o] = (a << 24) | (r << 16) | (g << 8) | b;
		}
	}
	
	/**
	 * Decodes image data.
	 *
	 * @param __dis Input Stream.
	 * @throws IOException On read errors.
	 * @throws NullPointerException On null arguments.
	 * @since 2019/04/15
	 */
	private void __pixelsYA(InputStream __dis)
		throws IOException, NullPointerException
	{
		if (__dis == null)
			throw new NullPointerException("NARG");
		
		// Get output
		int[] argb = this._argb;
		int width = this._width;
		int height = this._height;
		int limit = width * height;
		
		// Keep reading in data
		for (int o = 0; o < limit;)
		{
			// Read in all values, the mask is used to keep the sign bit in
			// place but also cap the value to 255! PNG Type 4 stores gray and
			// then alpha.
			int y = __dis.read() & __PNGConst__.SIGN_MASK;
			int a = __dis.read() & __PNGConst__.SIGN_MASK;
			
			// Has any byte hit EOF? Notify as a decode error.
			if ((y | a) < 0)
			{
				Debugging.notice("PNG has truncated gray-alpha data.");
				break;
			}
			
			// Write pixel
			argb[o++] = (a << 24) | (y << 16) | (y << 8) | y;
		}
	}
	
	/**
	 * Unfilters the PNG data.
	 *
	 * @param __in The stream to read from.
	 * @param __bpp Rounded bytes per pixel.
	 * @return The unfiltered data.
	 * @throws IOException On read errors.
	 * @throws NullPointerException On null arguments.
	 * @since 2019/04/15
	 */
	private byte[] __unfilter(InputStream __in, int __bpp)
		throws IOException, NullPointerException
	{
		if (__in == null)
			throw new NullPointerException("NARG");
		
		// Need these
		int scanLen = this._scanLen;
		int height = this._height;
		
		// Allocate buffer that will be returned, containing the unfiltered
		// data
		byte[] rv = new byte[scanLen * height];
		
		// Read the image scanline by scanline and process it
		for (int dy = 0; dy < height; dy++)
		{
			// Base output for this scanline
			int iBase = scanLen * dy;
			
			// At the start of every scanline is the filter type, which
			// describes how the data should be treated
			/* {@squirreljme.error EB16 Unknown filter type. (The type; The
			scanline base coordinate; The scan line length; Image size)} */
			int type = __in.read();
			if (type < 0 || type > 4)
				throw new IOException(String.format(
					"EB16 %d (%d, %d) %d [%d, %d]",
					type, 0, dy, scanLen, this._width, height));
			
			// Go through each byte in the scanline
			for (int dx = 0; dx < scanLen; dx++)
			{
				// Virtual X position
				int vX = dx / __bpp;
				
				// The current position in the buffer
				int di = iBase + dx;
				
				// The filter algorithm is a bit confusing and it uses the
				// prior and old pixel information, so according to the PNG
				// spec just to be easier to use the variables will be named
				// the same. Anywhere that bleeds off the image will always be
				// treated as zero.
				
				// The current byte being filtered
				int x = __in.read();
				if (x < 0)
					Debugging.notice("PNG has truncated filter data.");
				
				// The byte to the left of (x, y) [-1, 0]
				int a = (vX <= 0 ?
					0 : rv[di - __bpp]) & 0xFF;
				
				// The byte to the top of (x, y) [0, -1]
				int b = (dy <= 0 ? 0 : rv[di - scanLen]) & 0xFF;
				
				// The byte to the top and left of (x, y) [-1, -1]
				int c = (vX <= 0 || dy <= 0 ?
					0 : rv[(di - scanLen) - __bpp]) & 0xFF;
				
				// Depends on the decoding algorithm
				int res = 0;
				switch (type)
				{
						// None
					case 0:
						res = x;
						break;
						
						// Sub
					case 1:
						res = x + a;
						break;
						
						// Up
					case 2:
						res = x + b;
						break;
						
						// Average
					case 3:
						res = x + ((a + b) >>> 1);
						break;
						
						// Paeth
					case 4:
						{
							// Calculate these
							int p = a + b - c;
							int pa = p - a;
							int pb = p - b;
							int pc = p - c;
							
							// Absolute values
							pa = (pa < 0 ? -pa : pa);
							pb = (pb < 0 ? -pb : pb);
							pc = (pc < 0 ? -pc : pc);
							
							// Perform some checks
							if (pa <= pb && pa <= pc)
								res = x + a;
							else if (pb <= pc)
								res = x + b;
							else
								res = x + c;
						}
						break;
				}
				
				// Set result
				rv[di] = (byte)res;
			}
		}
		
		return rv;
	}
}
