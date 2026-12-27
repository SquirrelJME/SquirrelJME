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
	#define SJME_NVM_MLE_SHELF TaskShelf
#pragma endregion(mleInfo)

#pragma region(active)
SJME_NVM_MLE_FUNCTION_DECL(active)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(active)

#pragma region(current)
SJME_NVM_MLE_FUNCTION_DECL(current)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(current)

#pragma region(equals)
SJME_NVM_MLE_FUNCTION_DECL(equals)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(equals)

#pragma region(exitCode)
SJME_NVM_MLE_FUNCTION_DECL(exitCode)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(exitCode)

#pragma region(getTrace)
SJME_NVM_MLE_FUNCTION_DECL(getTrace)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(getTrace)

#pragma region(read)
SJME_NVM_MLE_FUNCTION_DECL(read)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(read)

#pragma region(start)
SJME_NVM_MLE_FUNCTION_DECL(start)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(start)

#pragma region(status)
SJME_NVM_MLE_FUNCTION_DECL(status)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(status)

SJME_NVM_MLE_SHELF_DECLARE(TaskShelf) =
{
	SJME_NVM_MLE_DEFINE(active,
		SJME_MD(SJME_MD_A(SJME_MD_BRACKET(Task)),
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L,
			SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(current,
		SJME_MD(SJME_MD_BRACKET(Task),
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L,
			SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(equals,
		SJME_MD(SJME_MD_Z,
			SJME_MD_BRACKET(Task)
			SJME_MD_BRACKET(Task)),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(exitCode,
		SJME_MD(SJME_MD_I,
			SJME_MD_BRACKET(Task)),
		SJME_MP(SJME_MP_I,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(getTrace,
		SJME_MD(SJME_MD_A(SJME_MD_BRACKET(TracePoint)),
			SJME_MD_BRACKET(Task)
			SJME_MD_A(SJME_MD_STRING)),
		SJME_MP(SJME_MP_L,
			SJME_MP_L
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(read,
		SJME_MD(SJME_MD_I,
			SJME_MD_BRACKET(Task)
			SJME_MD_I
			SJME_MD_A(SJME_MD_B)
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_I
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(start,
		SJME_MD(SJME_MD_BRACKET(Task),
			SJME_MD_A(SJME_MD_BRACKET(JarPackage))
			SJME_MD_STRING
			SJME_MD_A(SJME_MD_STRING)
			SJME_MD_A(SJME_MD_STRING)
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MP_L,
			SJME_MP_L
			SJME_MP_L
			SJME_MP_L
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(status,
		SJME_MD(SJME_MD_I,
			SJME_MD_BRACKET(Task)),
		SJME_MP(SJME_MP_I,
			SJME_MP_L)),

	SJME_NVM_MLE_STOP()
};
