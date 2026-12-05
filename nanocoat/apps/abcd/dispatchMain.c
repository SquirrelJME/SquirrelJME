/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

#include "sjme/config.h"
#include "sjme/debug.h"
#include "dispatch.h"

int main(int argc, char** argv)
{
	sjme_errorCode error;
	const sjme_nal* nal;
	
	/* Always use the default NAL. */
	nal = &sjme_nal_default;
	
	/* Forward to the main dispatcher. */
	if (sjme_error_is(error = sjme_abcd_main(nal,
		(sjme_jint)argc, (sjme_lpcstr*)argv)))
	{
		sjme_emitB("Command failed: %d", (int)error);
		return EXIT_FAILURE;
	}
	
	/* Success! */
	return EXIT_SUCCESS;
}
