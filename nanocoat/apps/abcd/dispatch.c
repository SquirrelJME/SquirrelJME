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
#include "sjme/path.h"
#include "dispatch.h"

/** Alternative name for invalid tokens. */
#define SJME_DISPATCH_ALT(altName, command) \
	{ \
		altName, \
		sjme_abcd_command_main(command), \
		sjme_abcd_command_help(command) \
	}

/** Dispatch which uses the same name. */
#define SJME_DISPATCH(command) \
	SJME_DISPATCH_ALT(#command, command)

static const sjme_dispatch_info sjme_abcd_dispatch[] =
{
	SJME_DISPATCH(cat),
	SJME_DISPATCH(ant),
	SJME_DISPATCH(cat),
	SJME_DISPATCH_ALT("device-address", device_address),
	SJME_DISPATCH_ALT("device-manager", device_manager),
	SJME_DISPATCH(doja),
	SJME_DISPATCH(doja_g),
	SJME_DISPATCH(eclipse),
	SJME_DISPATCH(emulator),
	SJME_DISPATCH(gterm),
	SJME_DISPATCH(iconv),
	SJME_DISPATCH(jadtool),
	SJME_DISPATCH(jar),
	SJME_DISPATCH(jar2prc),
	SJME_DISPATCH(jasmin),
	SJME_DISPATCH(javac),
	SJME_DISPATCH(javadoc),
	SJME_DISPATCH(javap),
	SJME_DISPATCH(jdb),
	SJME_DISPATCH(mekeytool),
	SJME_DISPATCH(midp),
	SJME_DISPATCH(netbeans),
	SJME_DISPATCH(preverify),
	SJME_DISPATCH(star),
	SJME_DISPATCH(touch),
	SJME_DISPATCH(wscompile),
	SJME_DISPATCH(zip),
	
	/* End. */
	{NULL, NULL, NULL},
};

static sjme_errorCode sjme_abcd_byArgZero(
	const sjme_dispatch_info** outTarget,
	sjme_attrInNotNull const sjme_nal* nal, 
	sjme_attrInPositive sjme_jint argc,
	sjme_attrInNotNull sjme_lpcstr* argv)
{
	sjme_errorCode error;
	sjme_path path;
	const sjme_path_style* pathStyle;
	sjme_lpcstr baseName;
	
	if (outTarget == NULL || nal == NULL || argv == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	if (argc <= 0)
		return SJME_ERROR_INVALID_ARGUMENT;
	
	if (nal->pathStyle == NULL)
		return SJME_ERROR_NOT_IMPLEMENTED;
	
	/* Which path style is used by the system? */
	pathStyle = NULL;
	if (sjme_error_is(error = nal->pathStyle(&pathStyle)) ||
		pathStyle == NULL)
		return sjme_error_default(error);
	
	/* Parse the first argument path. */
	memset(&path, 0, sizeof(path));
	if (sjme_error_is(error = sjme_path_parseYP(pathStyle, &path, argv[0])))
	{
		/* If this is not a valid path, then this is unlikely to be an */
		/* actual command. */
		if (error == SJME_ERROR_PATH_TOO_DEEP ||
			error == SJME_ERROR_PATH_TOO_LONG ||
			error == SJME_ERROR_PATH_NOT_VALID)
			return SJME_ERROR_NOT_MATCHED;
		
		return sjme_error_default(error);
	}
	
	/* We only care about the base name. */
	baseName = sjme_path_getBaseNameR(&path);
	if (baseName == NULL)
		return SJME_ERROR_NOT_MATCHED;
	
	/* Go through and find anything that matches. */
	return sjme_abcd_byName(&sjme_abcd_dispatch[0],
		pathStyle->nameCompare, baseName, outTarget);
}

sjme_errorCode sjme_abcd_byName(
	sjme_attrInNotNull const sjme_dispatch_info* dispatchInfo,
	sjme_attrInNotNull sjme_path_nameCompareFunc compareFunc,
	sjme_attrInNotNull sjme_lpcstr againstName,
	sjme_attrOutNotNull const sjme_dispatch_info** outTarget)
{
	const sjme_dispatch_info* check;
	
	if (dispatchInfo == NULL || compareFunc == NULL || againstName == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Go through and find anything that matches. */
	for (check = dispatchInfo; check->name != NULL; check++)
		if (0 == compareFunc(againstName, check->name))
		{
			*outTarget = check;
			return SJME_ERROR_NONE;
		}
	
	/* Not found. */
	return SJME_ERROR_NOT_MATCHED;
}

sjme_errorCode sjme_abcd_main(
	sjme_attrInNotNull const sjme_nal* nal, 
	sjme_attrInPositive sjme_jint argc,
	sjme_attrInNotNull sjme_lpcstr* argv)
{
	sjme_errorCode error;
	const sjme_dispatch_info* target;
	sjme_jint i, skip;
	
	if (argc < 0 || argv == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Passed arguments cannot be null either. */
	for (i = 0; i < argc; i++)
		if (argv[i] == NULL)
			return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Fallback to default NAL if unspecified. */
	if (nal == NULL)
		nal = &sjme_nal_default;
	
	/* Default to no argument skip. */
	skip = 0;
	
	/* Try to find a dispatch target based on the first command argument, */
	/* that is the executable is renamed or symlinked to the command that */
	/* should run. */
	target = NULL;
	if (sjme_error_is(error = sjme_abcd_byArgZero(&target, nal, argc, argv)) ||
		target == NULL)
	{
		/* Some other error? */
		if (error != SJME_ERROR_NOT_MATCHED)
			return sjme_error_default(error);
		
		/* Make sure it is cleared. */
		target = NULL;
	}
	
	/* Do we still need to find the command? */
	if (target == NULL)
	{
		/* Missing second level command? */
		if (argc < 2 || argv[1] == NULL || argv[1][0] == '\0')
		{
			error = SJME_ERROR_INVALID_ARGUMENT;
			goto fail_noArg;
		}
		
		/* Look at argv[1]. */
		if (sjme_error_is(error = sjme_abcd_byName(&sjme_abcd_dispatch[0],
			strcasecmp, argv[1], &target)) || target == NULL)
			goto fail_locate;
		
		/* We do skip the first argument. */
		skip = 1;
	}
	
	/* Sanity check. */
	if (target == NULL || target->main == NULL)
		goto fail_sanity;
	
	/* Forward to dispatch handler. */
	return target->main(nal, argc - skip, &argv[skip]);
	
fail_sanity:
fail_locate:
fail_noArg:
	/* Print usage before failing, if an invalid arg. */
	if (error == SJME_ERROR_INVALID_ARGUMENT ||
		error == SJME_ERROR_NOT_MATCHED)
		sjme_abcd_printHelp(nal, &sjme_abcd_dispatch[0]);
	
	return sjme_error_default(error);
}

sjme_errorCode sjme_abcd_printHelp(
	sjme_attrInNullable const sjme_nal* nal,
	sjme_attrInNotNull const sjme_dispatch_info* dispatchInfo)
{
	if (dispatchInfo == NULL)
		return SJME_ERROR_NULL_ARGUMENTS;
	
	/* Use default NAL? */
	if (nal == NULL)
		nal = &sjme_nal_default;
	
	sjme_todo("Impl?");
	return sjme_error_notImplemented(0);
}
