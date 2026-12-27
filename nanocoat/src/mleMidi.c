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
	#define SJME_NVM_MLE_SHELF MidiShelf
#pragma endregion(mleInfo)

#pragma region(dataReceive)
SJME_NVM_MLE_FUNCTION_DECL(dataReceive)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(dataReceive)

#pragma region(dataTransmit)
SJME_NVM_MLE_FUNCTION_DECL(dataTransmit)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(dataTransmit)

#pragma region(deviceName)
SJME_NVM_MLE_FUNCTION_DECL(deviceName)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(deviceName)

#pragma region(devices)
SJME_NVM_MLE_FUNCTION_DECL(devices)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(devices)

#pragma region(ports)
SJME_NVM_MLE_FUNCTION_DECL(ports)
{
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
#pragma endregion(ports)

SJME_NVM_MLE_SHELF_DECLARE(MidiShelf) =
{
	SJME_NVM_MLE_DEFINE(dataReceive,
		SJME_MD(SJME_MD_I,
			SJME_MD_BRACKET(MidiPort)
			SJME_MD_A(SJME_MD_B)
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MP_I,
			SJME_MP_L
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(dataTransmit,
		SJME_MD(SJME_MD_V,
			SJME_MD_BRACKET(MidiPort)
			SJME_MD_A(SJME_MD_B)
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MP_V,
			SJME_MP_L
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(deviceName,
		SJME_MD(SJME_MD_STRING,
			SJME_MD_BRACKET(MidiDevice)),
		SJME_MP(SJME_MP_L,
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(devices,
		SJME_MD(SJME_MD_A(SJME_MD_BRACKET(MidiDevice)),
			SJME_MDMP___NO_ARGS__),
		SJME_MP(SJME_MP_L,
			SJME_MDMP___NO_ARGS__)),
	SJME_NVM_MLE_DEFINE(ports,
		SJME_MD(SJME_MD_A(SJME_MD_BRACKET(MidiPort)),
			SJME_MD_BRACKET(MidiDevice)
			SJME_MD_Z),
		SJME_MP(SJME_MP_L,
			SJME_MP_L
			SJME_MP_I)),
	
	SJME_NVM_MLE_STOP()
};
