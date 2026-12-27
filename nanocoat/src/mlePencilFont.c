/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

#include "sjme/config.h"
#include "sjme/nvm/mle.h"
#include "sjme/nvm/mleShelves.h"

#pragma region(mleInfo)
	#define SJME_NVM_MLE_SHELF PencilFontShelf
#pragma endregion(mleInfo)

#pragma region(equals)
SJME_NVM_MLE_FUNCTION_DECL(equals)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(equals)

#pragma region(metricCharDirection)
SJME_NVM_MLE_FUNCTION_DECL(metricCharDirection)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(metricCharDirection)

#pragma region(metricCharValid)
SJME_NVM_MLE_FUNCTION_DECL(metricCharValid)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(metricCharValid)

#pragma region(metricFontFace)
SJME_NVM_MLE_FUNCTION_DECL(metricFontFace)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(metricFontFace)

#pragma region(metricFontName)
SJME_NVM_MLE_FUNCTION_DECL(metricFontName)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(metricFontName)

#pragma region(metricFontStyle)
SJME_NVM_MLE_FUNCTION_DECL(metricFontStyle)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(metricFontStyle)

#pragma region(metricPixelAscent)
SJME_NVM_MLE_FUNCTION_DECL(metricPixelAscent)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(metricPixelAscent)

#pragma region(metricPixelBaseline)
SJME_NVM_MLE_FUNCTION_DECL(metricPixelBaseline)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(metricPixelBaseline)

#pragma region(metricPixelDescent)
SJME_NVM_MLE_FUNCTION_DECL(metricPixelDescent)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(metricPixelDescent)

#pragma region(metricPixelLeading)
SJME_NVM_MLE_FUNCTION_DECL(metricPixelLeading)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(metricPixelLeading)

#pragma region(metricPixelSize)
SJME_NVM_MLE_FUNCTION_DECL(metricPixelSize)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(metricPixelSize)

#pragma region(pixelCharWidth)
SJME_NVM_MLE_FUNCTION_DECL(pixelCharWidth)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(pixelCharWidth)

#pragma region(renderBitmap)
SJME_NVM_MLE_FUNCTION_DECL(renderBitmap)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(renderBitmap)

#pragma region(renderChar)
SJME_NVM_MLE_FUNCTION_DECL(renderChar)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(renderChar)

SJME_NVM_MLE_SHELF_DECLARE(PencilFontShelf) =
{
	SJME_NVM_MLE_DEFINE(equals,
		SJME_MD(SJME_MD_Z,
			SJME_MD_BRACKET(PencilFont)
			SJME_MD_A(SJME_MD_I)
			SJME_MD_BRACKET(PencilFont)
			SJME_MD_A(SJME_MD_I)),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(metricCharDirection,
		SJME_MD(SJME_MD_I,
			SJME_MD_BRACKET(PencilFont)
			SJME_MD_I),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(metricCharValid,
		SJME_MD(SJME_MD_Z,
			SJME_MD_BRACKET(PencilFont)
			SJME_MD_I),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(metricFontFace,
		SJME_MD(SJME_MD_I,
			SJME_MD_BRACKET(PencilFont)),
		SJME_MP(SJME_MP_I,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(metricFontName,
		SJME_MD(SJME_MD_STRING,
			SJME_MD_BRACKET(PencilFont)),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(metricFontStyle,
		SJME_MD(SJME_MD_I,
			SJME_MD_BRACKET(PencilFont)),
		SJME_MP(SJME_MP_I,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(metricPixelAscent,
		SJME_MD(SJME_MD_I,
			SJME_MD_BRACKET(PencilFont)
			SJME_MD_A(SJME_MD_I)
			SJME_MD_Z),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(metricPixelBaseline,
		SJME_MD(SJME_MD_I,
			SJME_MD_BRACKET(PencilFont)
			SJME_MD_A(SJME_MD_I)),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(metricPixelDescent,
		SJME_MD(SJME_MD_I,
			SJME_MD_BRACKET(PencilFont)
			SJME_MD_A(SJME_MD_I)
			SJME_MD_Z),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(metricPixelLeading,
		SJME_MD(SJME_MD_I,
			SJME_MD_BRACKET(PencilFont)
			SJME_MD_A(SJME_MD_I)),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(metricPixelSize,
		SJME_MD(SJME_MD_I,
			SJME_MD_BRACKET(PencilFont)
			SJME_MD_A(SJME_MD_I)
			SJME_MD_I),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(pixelCharWidth,
		SJME_MD(SJME_MD_I,
			SJME_MD_BRACKET(PencilFont)
			SJME_MD_A(SJME_MD_I)
			SJME_MD_I),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(renderBitmap,
		SJME_MD(SJME_MD_V,
			SJME_MD_BRACKET(PencilFont)
			SJME_MD_A(SJME_MD_I)
			SJME_MD_I
			SJME_MD_A(SJME_MD_B)
			SJME_MD_I
			SJME_MD_I
			SJME_MD_I
			SJME_MD_I
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MP_V,
			SJME_MP_L
			SJME_MP_L
			SJME_MP_I
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I
			SJME_MP_I
			SJME_MP_I
			SJME_MP_I
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(renderChar,
		SJME_MD(SJME_MD_V,
			SJME_MD_BRACKET(PencilFont)
			SJME_MD_A(SJME_MD_I)
			SJME_MD_I
			SJME_MD_BRACKET(Pencil)
			SJME_MD_I
			SJME_MD_I
			SJME_MD_A(SJME_MD_I)),
		SJME_MP(SJME_MP_V,
			SJME_MP_L
			SJME_MP_L
			SJME_MP_I
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I
			SJME_MP_L)),
	
	SJME_NVM_MLE_STOP()
};
