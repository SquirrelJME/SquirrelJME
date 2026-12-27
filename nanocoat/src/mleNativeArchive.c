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
	#define SJME_NVM_MLE_SHELF NativeArchiveShelf
#pragma endregion(mleInfo)

#pragma region(archiveClose)
SJME_NVM_MLE_FUNCTION_DECL(archiveClose)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(archiveClose)

#pragma region(archiveEntry)
SJME_NVM_MLE_FUNCTION_DECL(archiveEntry)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(archiveEntry)

#pragma region(archiveOpenZip)
SJME_NVM_MLE_FUNCTION_DECL(archiveOpenZip)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(archiveOpenZip)

#pragma region(entryIsDirectory)
SJME_NVM_MLE_FUNCTION_DECL(entryIsDirectory)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(entryIsDirectory)

#pragma region(entryOpen)
SJME_NVM_MLE_FUNCTION_DECL(entryOpen)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(entryOpen)

#pragma region(entryUncompressedSize)
SJME_NVM_MLE_FUNCTION_DECL(entryUncompressedSize)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(entryUncompressedSize)

SJME_NVM_MLE_SHELF_DECLARE(NativeArchiveShelf) =
{
	SJME_NVM_MLE_STOP()
};
