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
	SJME_NVM_MLE_DEFINE(attach,
		SJME_MD(SJME_MD_BRACKET(AudioStream),
			SJME_MD_BRACKET(AudioStream)
			SJME_MD_AUDIO_STREAM_RENDERER
			SJME_MD_I
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MP_L,
			SJME_MP_L
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(decoder,
		SJME_MD(SJME_MD_AUDIO_STREAM_PLAYER, 
			SJME_MD_STRING
			SJME_MD_STRING
			SJME_MD_I
			SJME_MD_I
			SJME_MD_I
			SJME_MD_AB
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MP_L, 
			SJME_MP_L
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I
			SJME_MP_I
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(decoderSupports,
		SJME_MD(SJME_MD_Z, 
			SJME_MD_STRING),
		SJME_MP(SJME_MP_I, 
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(disconnect,
		SJME_MD(SJME_MD_V, 
			SJME_MD_BRACKET(AudioConnection)),
		SJME_MP(SJME_MP_V, 
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(midiPort,
		SJME_MD(SJME_MD_BRACKET(MidiPort),
			SJME_MD_STRING
			SJME_MD_I
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MP_L,
			SJME_MP_L
			SJME_MP_I
			SJME_MP_I
			SJME_MP_I)),
	SJME_NVM_MLE_DEFINE(midiRenderer,
		SJME_MD(SJME_MD_AUDIO_STREAM_RENDERER, 
			SJME_MD_BRACKET(MidiPort)),
		SJME_MP(SJME_MP_L, 
			SJME_MP_L)),
	SJME_NVM_MLE_DEFINE(stream,
		SJME_MD(SJME_MD_BRACKET(AudioStream),
			SJME_MD_I
			SJME_MD_I
			SJME_MD_I),
		SJME_MP(SJME_MP_L,
			SJME_MP_I
			SJME_MP_I
			SJME_MP_I)),
	
	SJME_NVM_MLE_STOP()
};

