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
	#define SJME_NVM_MLE_SHELF MathAccelShelf
#pragma endregion(mleInfo)

#pragma region(accel)
SJME_NVM_MLE_FUNCTION_DECL(accel)
{
	/* No accelerations supported currently. */
	argR->t = SJME_JAVA_TYPE_ID_INTEGER;
	argR->v.i = 0;
	return SJME_ERROR_NONE;
}
#pragma endregion(accel)

#pragma region(acos)
SJME_NVM_MLE_FUNCTION_DECL(acos)
{
	/* Not supported. */
	return sjme_error_mleCall(inFrame, SJME_ERROR_NOT_IMPLEMENTED);
}
#pragma endregion(acos)

#pragma region(asin)
SJME_NVM_MLE_FUNCTION_DECL(asin)
{
	/* Not supported. */
	return sjme_error_mleCall(inFrame, SJME_ERROR_NOT_IMPLEMENTED);
}
#pragma endregion(asin)

#pragma region(atan)
SJME_NVM_MLE_FUNCTION_DECL(atan)
{
	/* Not supported. */
	return sjme_error_mleCall(inFrame, SJME_ERROR_NOT_IMPLEMENTED);
}
#pragma endregion(atan)

#pragma region(atan2)
SJME_NVM_MLE_FUNCTION_DECL(atan2)
{
	/* Not supported. */
	return sjme_error_mleCall(inFrame, SJME_ERROR_NOT_IMPLEMENTED);
}
#pragma endregion(atan2)

#pragma region(ceil)
SJME_NVM_MLE_FUNCTION_DECL(ceil)
{
	/* Not supported. */
	return sjme_error_mleCall(inFrame, SJME_ERROR_NOT_IMPLEMENTED);
}
#pragma endregion(ceil)

#pragma region(cos)
SJME_NVM_MLE_FUNCTION_DECL(cos)
{
	/* Not supported. */
	return sjme_error_mleCall(inFrame, SJME_ERROR_NOT_IMPLEMENTED);
}
#pragma endregion(cos)

#pragma region(exp)
SJME_NVM_MLE_FUNCTION_DECL(exp)
{
	/* Not supported. */
	return sjme_error_mleCall(inFrame, SJME_ERROR_NOT_IMPLEMENTED);
}
#pragma endregion(exp)

#pragma region(floor)
SJME_NVM_MLE_FUNCTION_DECL(floor)
{
	/* Not supported. */
	return sjme_error_mleCall(inFrame, SJME_ERROR_NOT_IMPLEMENTED);
}
#pragma endregion(floor)

#pragma region(log)
SJME_NVM_MLE_FUNCTION_DECL(log)
{
	/* Not supported. */
	return sjme_error_mleCall(inFrame, SJME_ERROR_NOT_IMPLEMENTED);
}
#pragma endregion(log)

#pragma region(pow)
SJME_NVM_MLE_FUNCTION_DECL(pow)
{
	/* Not supported. */
	return sjme_error_mleCall(inFrame, SJME_ERROR_NOT_IMPLEMENTED);
}
#pragma endregion(pow)

#pragma region(round)
SJME_NVM_MLE_FUNCTION_DECL(round)
{
	/* Not supported. */
	return sjme_error_mleCall(inFrame, SJME_ERROR_NOT_IMPLEMENTED);
}
#pragma endregion(round)

#pragma region(signum)
SJME_NVM_MLE_FUNCTION_DECL(signum)
{
	/* Not supported. */
	return sjme_error_mleCall(inFrame, SJME_ERROR_NOT_IMPLEMENTED);
}
#pragma endregion(signum)

#pragma region(sin)
SJME_NVM_MLE_FUNCTION_DECL(sin)
{
	/* Not supported. */
	return sjme_error_mleCall(inFrame, SJME_ERROR_NOT_IMPLEMENTED);
}
#pragma endregion(sin)

#pragma region(sqrt)
SJME_NVM_MLE_FUNCTION_DECL(sqrt)
{
	/* Not supported. */
	return sjme_error_mleCall(inFrame, SJME_ERROR_NOT_IMPLEMENTED);
}
#pragma endregion(sqrt)

#pragma region(tan)
SJME_NVM_MLE_FUNCTION_DECL(tan)
{
	/* Not supported. */
	return sjme_error_mleCall(inFrame, SJME_ERROR_NOT_IMPLEMENTED);
}
#pragma endregion(tan)

SJME_NVM_MLE_SHELF_DECLARE(MathAccelShelf) =
{
	SJME_NVM_MLE_DEFINE(accel,
		SJME_MD(SJME_MD_I,
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_I,
			SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(acos,
		SJME_MD(SJME_MD_D,
			SJME_MD_D),
		SJME_MP(SJME_MP_D,
			SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(asin,
		SJME_MD(SJME_MD_D,
			SJME_MD_D),
		SJME_MP(SJME_MP_D,
			SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(atan,
		SJME_MD(SJME_MD_D,
			SJME_MD_D),
		SJME_MP(SJME_MP_D,
			SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(atan2,
		SJME_MD(SJME_MD_D,
			SJME_MD_D
			SJME_MD_D),
		SJME_MP(SJME_MP_D,
			SJME_MP_D
			SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(ceil,
		SJME_MD(SJME_MD_D,
			SJME_MD_D),
		SJME_MP(SJME_MP_D,
			SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(cos,
		SJME_MD(SJME_MD_D,
			SJME_MD_D),
		SJME_MP(SJME_MP_D,
			SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(exp,
		SJME_MD(SJME_MD_D,
			SJME_MD_D),
		SJME_MP(SJME_MP_D,
			SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(floor,
		SJME_MD(SJME_MD_D,
			SJME_MD_D),
		SJME_MP(SJME_MP_D,
			SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(log,
		SJME_MD(SJME_MD_D,
			SJME_MD_D),
		SJME_MP(SJME_MP_D,
			SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(pow,
		SJME_MD(SJME_MD_D,
			SJME_MD_D
			SJME_MD_D),
		SJME_MP(SJME_MP_D,
			SJME_MP_D
			SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(round,
		SJME_MD(SJME_MD_J,
			SJME_MD_D),
		SJME_MP(SJME_MP_J,
			SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(signum,
		SJME_MD(SJME_MD_D,
			SJME_MD_D),
		SJME_MP(SJME_MP_D,
			SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(sin,
		SJME_MD(SJME_MD_D,
			SJME_MD_D),
		SJME_MP(SJME_MP_D,
			SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(sqrt,
		SJME_MD(SJME_MD_D,
			SJME_MD_D),
		SJME_MP(SJME_MP_D,
			SJME_MP_D)),
	SJME_NVM_MLE_DEFINE(tan,
		SJME_MD(SJME_MD_D,
			SJME_MD_D),
		SJME_MP(SJME_MP_D,
			SJME_MP_D)),
	
	SJME_NVM_MLE_STOP()
};
