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
	#define SJME_NVM_MLE_SHELF AudioStreamShelf
#pragma endregion(mleInfo)

#pragma region(attach)
SJME_NVM_MLE_FUNCTION_DECL(attach)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(attach)

#pragma region(decoder)
SJME_NVM_MLE_FUNCTION_DECL(decoder)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(decoder)

#pragma region(decoderSupports)
SJME_NVM_MLE_FUNCTION_DECL(decoderSupports)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(decoderSupports)

#pragma region(disconnect)
SJME_NVM_MLE_FUNCTION_DECL(disconnect)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(disconnect)

#pragma region(midiPort)
SJME_NVM_MLE_FUNCTION_DECL(midiPort)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(midiPort)

#pragma region(midiRenderer)
SJME_NVM_MLE_FUNCTION_DECL(midiRenderer)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(midiRenderer)

#pragma region(stream)
SJME_NVM_MLE_FUNCTION_DECL(stream)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(stream)

SJME_NVM_MLE_SHELF_DECLARE(AudioStreamShelf) =
{
	SJME_NVM_MLE_STOP()
};

