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
	#define SJME_NVM_MLE_SHELF MathShelf
#pragma endregion(mleInfo)

#pragma region(doublePack)
SJME_NVM_MLE_FUNCTION_DECL(doublePack)
{
	/* Combine to double. */
	argR->t = SJME_JAVA_TYPE_ID_DOUBLE;
	argR->v.d.bits.lo = argV[0].v.i;
	argR->v.d.bits.hi = argV[1].v.i;
	return SJME_ERROR_NONE;
}
#pragma endregion(doublePack)

#pragma region(doubleUnpackHigh)
SJME_NVM_MLE_FUNCTION_DECL(doubleUnpackHigh)
{
	/* Only take the high part. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = argV[0].v.d.bits.hi;
	return SJME_ERROR_NONE;
}
#pragma endregion(doubleUnpackHigh)

#pragma region(doubleUnpackLow)
SJME_NVM_MLE_FUNCTION_DECL(doubleUnpackLow)
{
	/* Only take the low part. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = argV[0].v.d.bits.lo;
	return SJME_ERROR_NONE;
}
#pragma endregion(doubleUnpackLow)

#pragma region(longPack)
SJME_NVM_MLE_FUNCTION_DECL(longPack)
{
	/* Combine to long. */
	argR->t = SJME_JAVA_TYPE_ID_LONG;
	argR->v.j.part.lo = argV[0].v.i;
	argR->v.j.part.hi = argV[1].v.i;
	return SJME_ERROR_NONE;
}
#pragma endregion(longPack)

#pragma region(longUnpackHigh)
SJME_NVM_MLE_FUNCTION_DECL(longUnpackHigh)
{
	/* Only take the high part. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = argV[0].v.j.part.hi;
	return SJME_ERROR_NONE;
}
#pragma endregion(longUnpackHigh)

#pragma region(longUnpackLow)
SJME_NVM_MLE_FUNCTION_DECL(longUnpackLow)
{
	/* Only take the low part. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = argV[0].v.j.part.lo;
	return SJME_ERROR_NONE;
}
#pragma endregion(longUnpackLow)

#pragma region(rawDoubleToLong)
SJME_NVM_MLE_FUNCTION_DECL(rawDoubleToLong)
{
	/* Directly remap bits. */
	argR->t = SJME_JAVA_TYPE_ID_LONG;
	argR->v.j.full = argV[0].v.d.longBits;
	return SJME_ERROR_NONE;
}
#pragma endregion(rawDoubleToLong)

#pragma region(rawFloatToInt)
SJME_NVM_MLE_FUNCTION_DECL(rawFloatToInt)
{
	/* Directly remap bits. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = argV[0].v.f.bits;
	return SJME_ERROR_NONE;
}
#pragma endregion(rawFloatToInt)

#pragma region(rawIntToFloat)
SJME_NVM_MLE_FUNCTION_DECL(rawIntToFloat)
{
	/* Directly remap bits. */
	argR->t = SJME_JAVA_TYPE_ID_FLOAT;
	argR->v.f.bits = argV[0].v.i;
	return SJME_ERROR_NONE;
}
#pragma endregion(rawIntToFloat)

#pragma region(rawLongToDouble)
SJME_NVM_MLE_FUNCTION_DECL(rawLongToDouble)
{
	/* Directly remap bits. */
	argR->t = SJME_JAVA_TYPE_ID_DOUBLE;
	argR->v.d.longBits = argV[0].v.j.full;
	return SJME_ERROR_NONE;
}
#pragma endregion(rawLongToDouble)

SJME_NVM_MLE_SHELF_DECLARE(MathShelf) =
{
	SJME_NVM_MLE_DEFINE(doublePack,
		SJME_MD(SJME_MD_D, SJME_MD_I SJME_MD_I),
		SJME_MP(SJME_MP_D, SJME_MP_I SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(doubleUnpackHigh,
		SJME_MD(SJME_MD_I, SJME_MD_D),
		SJME_MP(SJME_MP_I, SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(doubleUnpackLow,
		SJME_MD(SJME_MD_I, SJME_MD_D),
		SJME_MP(SJME_MP_I, SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(longPack,
		SJME_MD(SJME_MD_J, SJME_MD_I SJME_MD_I),
		SJME_MP(SJME_MP_J, SJME_MP_I SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(longUnpackHigh,
		SJME_MD(SJME_MD_I, SJME_MD_J),
		SJME_MP(SJME_MP_I, SJME_MP_J)),
	SJME_NVM_MLE_DEFINE(longUnpackLow,
		SJME_MD(SJME_MD_I, SJME_MD_J),
		SJME_MP(SJME_MP_I, SJME_MP_J)),
	SJME_NVM_MLE_DEFINE(rawDoubleToLong,
		SJME_MD(SJME_MD_J, SJME_MD_D),
		SJME_MP(SJME_MP_J, SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(rawFloatToInt,
		SJME_MD(SJME_MD_I, SJME_MD_F),
		SJME_MP(SJME_MP_I, SJME_MP_F)),
	SJME_NVM_MLE_DEFINE(rawIntToFloat,
		SJME_MD(SJME_MD_F, SJME_MD_I),
		SJME_MP(SJME_MP_F, SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(rawLongToDouble,
		SJME_MD(SJME_MD_D, SJME_MD_J),
		SJME_MP(SJME_MP_D, SJME_MP_J)),
	SJME_NVM_MLE_STOP()
};
