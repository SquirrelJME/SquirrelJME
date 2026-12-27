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
	SJME_NVM_MLE_DEFINE(archiveClose,
		SJME_MD(SJME_MD_V,
			SJME_MD_BRACKET(NativeArchive)),
		SJME_MP(SJME_MP_V,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(archiveEntry,
		SJME_MD(SJME_MD_BRACKET(NativeArchiveEntry),
			SJME_MD_BRACKET(NativeArchive)
			SJME_MD_STRING),
		SJME_MP(SJME_MP_L,
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(archiveOpenZip,
		SJME_MD(SJME_MD_BRACKET(NativeArchive),
			SJME_MD_A(SJME_MD_B)
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MP_L,
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(entryIsDirectory,
		SJME_MD(SJME_MD_Z,
			SJME_MD_BRACKET(NativeArchiveEntry)),
		SJME_MP(SJME_MP_I,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(entryOpen,
		SJME_MD(SJME_MD_L("java/io/InputStream"),
			SJME_MD_BRACKET(NativeArchiveEntry)),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(entryUncompressedSize,
		SJME_MD(SJME_MD_J,
			SJME_MD_BRACKET(NativeArchiveEntry)),
		SJME_MP(SJME_MP_J,
			SJME_MP_L)),

	SJME_NVM_MLE_STOP()
};
