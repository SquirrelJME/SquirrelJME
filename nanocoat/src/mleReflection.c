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
	#define SJME_NVM_MLE_SHELF ReferenceShelf
#pragma endregion(mleInfo)

#pragma region(invokeMain)
SJME_NVM_MLE_FUNCTION_DECL(invokeMain)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(invokeMain)

SJME_NVM_MLE_SHELF_DECLARE(ReflectionShelf) =
{
	SJME_NVM_MLE_DEFINE(invokeMain,
		SJME_MD(SJME_MD_V,
			SJME_MD_CLASS
			SJME_MD_A(SJME_MD_STRING)),
		SJME_MP(SJME_MP_V,
			SJME_MP_L
			SJME_MP_L)),

	SJME_NVM_MLE_STOP()
};
