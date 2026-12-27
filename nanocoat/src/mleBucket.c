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
	#define SJME_NVM_MLE_SHELF BucketShelf
#pragma endregion(mleInfo)

#pragma region(bucket)
SJME_NVM_MLE_FUNCTION_DECL(bucket)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(bucket)

#pragma region(delete)
SJME_NVM_MLE_FUNCTION_DECL(delete)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(delete)

#pragma region(exists)
SJME_NVM_MLE_FUNCTION_DECL(exists)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(exists)

#pragma region(lastModifiedTime)
SJME_NVM_MLE_FUNCTION_DECL(lastModifiedTime)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(lastModifiedTime)

#pragma region(length)
SJME_NVM_MLE_FUNCTION_DECL(length)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(length)

#pragma region(listBase)
SJME_NVM_MLE_FUNCTION_DECL_ALT(list, base)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(listBase)

#pragma region(listFull)
SJME_NVM_MLE_FUNCTION_DECL_ALT(list, full)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(listFull)

#pragma region(path)
SJME_NVM_MLE_FUNCTION_DECL(path)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(path)

#pragma region(read)
SJME_NVM_MLE_FUNCTION_DECL(read)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(read)

#pragma region(write)
SJME_NVM_MLE_FUNCTION_DECL(write)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(write)

SJME_NVM_MLE_SHELF_DECLARE(BucketShelf) =
{
	SJME_NVM_MLE_DEFINE(bucket,
		SJME_MD(SJME_MD_BRACKET(Bucket),
			SJME_MD_I),
		SJME_MP(SJME_MP_L,
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(delete,
		SJME_MD(SJME_MD_Z,
			SJME_MD_BRACKET(Bucket)
			SJME_MD_STRING),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(exists,
		SJME_MD(SJME_MD_Z,
			SJME_MD_BRACKET(Bucket)
			SJME_MD_STRING),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(lastModifiedTime,
		SJME_MD(SJME_MD_J,
			SJME_MD_BRACKET(Bucket)
			SJME_MD_STRING),
		SJME_MP(SJME_MP_J,
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(length,
		SJME_MD(SJME_MD_J,
			SJME_MD_BRACKET(Bucket)
			SJME_MD_STRING),
		SJME_MP(SJME_MP_J,
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE_ALT(list, base,
		SJME_MD(SJME_MD_A(SJME_MD_STRING),
			SJME_MD_BRACKET(Bucket)),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE_ALT(list, full,
		SJME_MD(SJME_MD_A(SJME_MD_STRING),
			SJME_MD_BRACKET(Bucket)
			SJME_MD_Z
			SJME_MD_STRING
			SJME_MD_STRING
			SJME_MD_STRING),
		SJME_MP(SJME_MP_L,
			SJME_MP_L
			SJME_MP_I
			SJME_MP_L
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(path,
		SJME_MD(SJME_MD_STRING,
			SJME_MD_BRACKET(Bucket)),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(read,
		SJME_MD(SJME_MD_I,
			SJME_MD_BRACKET(Bucket)
			SJME_MD_STRING
			SJME_MD_I
			SJME_MD_A(SJME_MD_B)
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L
			SJME_MP_I
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(write,
		SJME_MD(SJME_MD_V,
			SJME_MD_BRACKET(Bucket)
			SJME_MD_STRING
			SJME_MD_I
			SJME_MD_A(SJME_MD_B)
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
			SJME_MP_I)),
	SJME_NVM_MLE_STOP()
};
