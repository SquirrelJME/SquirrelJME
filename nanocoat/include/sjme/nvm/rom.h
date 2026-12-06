/* -*- Mode: C; indent-tabs-mode: t; tab-width: 4 -*-
// ---------------------------------------------------------------------------
// SquirrelJME
//     Copyright (C) Stephanie Gawroriski <xer@multiphasicapps.net>
// ---------------------------------------------------------------------------
// SquirrelJME is under the Mozilla Public License Version 2.0.
// See license.mkd for licensing and copyright information.
// -------------------------------------------------------------------------*/

/**
 * ROM related structures, this replicates what is in @c JarPackageShelf.
 * 
 * @file
 * @since 2023/12/12
 */

#ifndef SJME_C_ROM_H
#define SJME_C_ROM_H

#include "sjme/nvm/nvm.h"
#include "sjme/list.h"
#include "sjme/nvm/romInternal.h"
#include "sjme/stream.h"
#include "sjme/seekable.h"
#include "sjme/zip.h"
#include "sjme/nvm/classy.h"

/* Anti-C++. */
#ifdef __cplusplus
	#ifndef SJME_CXX_IS_EXTERNED
		#define SJME_CXX_IS_EXTERNED
		#define SJME_CXX_SQUIRRELJME_ROM_H
extern "C" {
	#endif /* #ifdef SJME_CXX_IS_EXTERNED */
#endif     /* #ifdef __cplusplus */

/*--------------------------------------------------------------------------*/

/**
 * Functions used to access a single library.
 *
 * @since 2023/12/12
 */
typedef struct sjme_nvm_rom_libraryFunctions sjme_nvm_rom_libraryFunctions;

/**
 * Functions used to access a suite, which is an entire ROM.
 *
 * @since 2023/12/12
 */
typedef struct sjme_nvm_rom_suiteFunctions sjme_nvm_rom_suiteFunctions;

struct sjme_nvm_rom_libraryBase
{
	/** Common data. */
	sjme_nvm_commonBase common;
	
	/** Functions used to access library information. */
	const sjme_nvm_rom_libraryFunctions* functions;
	
	/** The allocation pool to use. */
	sjme_alloc_pool allocPool;
	
	/** The handle, may be to a seekable. */
	sjme_pointer handle;
	
	/** The prefix, if applicable. */
	sjme_lpcstr prefix;

	/** The library ID. */
	sjme_jint id;

	/** The library name. */
	sjme_lpcstr name;

	/** Hash of the library name. */
	sjme_jint nameHash;

	/** Cached raw size of the library. */
	sjme_atomic(sjme_jint) rawSize;

	/** Is raw access checked? */
	sjme_jboolean checkedRawAccess;

	/** Is raw access valid. */
	sjme_jboolean validRawAccess;
	
	/** Generally a lock on cached class information. */
	sjme_thread_rwLock rwLock;
	
	/** Class information that has already been loaded for this library. */
	sjme_list(sjme_nvm_class_info)* classInfos;
	
	/** The string pool for this specific library. */
	sjme_nvm_stringPool stringPool;
};

/**
 * Closes the library.
 * 
 * @param inLibrary The library being closed.
 * @return Any resultant error, if any.
 * @since 2024/08/16
 */
typedef sjme_errorCode (*sjme_nvm_rom_libraryCloseFunc)(
	sjme_attrInNotNull sjme_nvm_rom_library inLibrary);

/**
 * Initializes the library.
 *
 * @param inLibrary The input library.
 * @param data Any data passed to init.
 * @return Any resultant error, if any.
 * @since 2023/12/29
 */
typedef sjme_errorCode (*sjme_nvm_rom_libraryInitFunc)(
	sjme_attrInNotNull sjme_nvm_rom_library inLibrary,
	sjme_attrInNullable sjme_pointer data);

/**
 * Returns the path to the library.
 *
 * @param inLibrary The library to get the path of.
 * @param outPath The path of the library.
 * @param outLen The number of bytes for the path.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @throws SJME_ERROR_PATH_NOT_DEFINED If the library does not have a defined
 * path.
 * @since 2026/12/06
 */
typedef sjme_errorCode (*sjme_nvm_rom_libraryPathFunc)(
	sjme_attrInNotNull sjme_nvm_rom_library inLibrary,
	sjme_attrInNotNullBuf(outLen) sjme_lpstr outPath,
	sjme_attrInPositive sjme_jint outLen);

/**
 * Access the direct raw data of a given library.
 *
 * @param inLibrary The library to access in a raw fashion.
 * @param dest The destination buffer.
 * @param srcPos The source position within the file.
 * @param length The number of bytes to read.
 * @return Any resultant error, if any.
 * @since 2023/12/30
 */
typedef sjme_errorCode (*sjme_nvm_rom_libraryRawData)(
	sjme_attrInNotNull sjme_nvm_rom_library inLibrary,
	sjme_attrOutNotNullBuf(length) sjme_pointer dest,
	sjme_attrInPositive sjme_jint srcPos,
	sjme_attrInPositive sjme_jint length);

/**
 * Returns the raw size of the library, also can be used to check if raw
 * access is supported in opaque handlers.
 *
 * @param inLibrary The input library
 * @param outSize The output raw size, if the result is @c -1 then it indicates
 * that this operation is not supported on the given library and it should
 * not try to access resources and otherwise using raw data access.
 * @return Any resultant error code.
 * @since 2023/12/30
 */
typedef sjme_errorCode (*sjme_nvm_rom_libraryRawSizeFunc)(
	sjme_attrInNotNull sjme_nvm_rom_library inLibrary,
	sjme_attrOutNotNull sjme_jint* outSize);

/**
 * Does the given resource exist?
 * 
 * @param inLibrary The library to read the resource from.
 * @param outExists The output of whether the resource exists.
 * @param resourceName The name of the resource.
 * @return Any resultant error code.
 * @since 2024/10/26
 */
typedef sjme_errorCode (*sjme_nvm_rom_libraryResourceExistsFunc)(
	sjme_attrInNotNull sjme_nvm_rom_library inLibrary,
	sjme_attrOutNotNull sjme_jboolean* outExists,
	sjme_attrInNotNull sjme_lpcstr resourceName);

/**
 * Opens the given resource as a stream.
 *
 * @param inLibrary The library to read the resource from.
 * @param outStream The resultant stream for accessing data.
 * @param resourceName The name of the resource.
 * @return Any resultant error code.
 * @since 2023/12/30
 */
typedef sjme_errorCode (*sjme_nvm_rom_libraryResourceStreamFunc)(
	sjme_attrInNotNull sjme_nvm_rom_library inLibrary,
	sjme_attrOutNotNull sjme_stream_input* outStream,
	sjme_attrInNotNull sjme_lpcstr resourceName);

/**
 * Special handling for any closing that needs to be performed for a suite.
 *
 * @param inSuite The suite to be closed.
 * @return Any resultant error, if any.
 * @since 2025/11/09
 */
typedef sjme_errorCode (*sjme_nvm_rom_suiteCloseFunc)(
	sjme_attrInNotNull sjme_nvm_rom_suite inSuite);

/**
 * Obtains the default launch parameters from the given suite.
 * 
 * @param allocPool The pool to allocate within.
 * @param inSuite The suite to get the launch parameters from.
 * @param outTarget The target class and libraries to run.
 * @return Any resultant error, if any.
 * @since 2024/08/16
 */
typedef sjme_errorCode (*sjme_nvm_rom_suiteDefaultLaunchFunc)(
	sjme_attrInNotNull sjme_alloc_pool allocPool,
	sjme_attrInNotNull sjme_nvm_rom_suite inSuite,
	sjme_attrOutNotNull sjme_nvm_rom_suiteRunTarget* outTarget);

/**
 * Function used to initialize the suite.
 *
 * @param inSuite The input suite.
 * @param data Any data passed to init.
 * @return Any error state.
 * @since 2023/12/15
 */
typedef sjme_errorCode (*sjme_nvm_rom_suiteInitFunc)(
	sjme_attrInNotNull sjme_nvm_rom_suite inSuite,
	sjme_attrInNullable sjme_pointer data);

/**
 * Returns the ID of the library for the given suite.
 *
 * @param inSuite The current suite being accessed.
 * @param inLibrary The library to get the ID of.
 * @param outId The output library ID, cannot be zero.
 * @return Any resultant error code.
 * @since 2023/12/18
 */
typedef sjme_errorCode (*sjme_nvm_rom_suiteLibraryIdFunc)(
	sjme_attrInNotNull sjme_nvm_rom_suite inSuite,
	sjme_attrInNotNull sjme_nvm_rom_library inLibrary,
	sjme_attrOutNotNull sjme_jint* outId);

/**
 * Determines the list of libraries within the suite.
 *
 * @param inSuite The suite the request is being made in.
 * @param outLibraries The output library list.
 * @return Any resultant error code.
 * @since 2023/12/21
 */
typedef sjme_errorCode (*sjme_nvm_rom_suiteListLibrariesFunc)(
	sjme_attrInNotNull sjme_nvm_rom_suite inSuite,
	sjme_attrOutNotNull sjme_list(sjme_nvm_rom_library)** outLibraries);

typedef sjme_errorCode (*sjme_nvm_rom_suiteLoadLibraryFunc)(sjme_jint todo);

struct sjme_nvm_rom_libraryFunctions
{
	/** Closes the library. */
	sjme_nvm_rom_libraryCloseFunc close;
	
	/** Initializes the library, implementation specific. */
	sjme_nvm_rom_libraryInitFunc init;

	/** Function to get the path of a library. */
	sjme_nvm_rom_libraryPathFunc path;

	/** Access of raw bytes of the input library. */
	sjme_nvm_rom_libraryRawData rawData;

	/** The size of this library. */
	sjme_nvm_rom_libraryRawSizeFunc rawSize;
	
	/** Does the given resource exist? */
	sjme_nvm_rom_libraryResourceExistsFunc resourceExists;

	/** Access a resource as a stream. */
	sjme_nvm_rom_libraryResourceStreamFunc resourceStream;
};

struct sjme_nvm_rom_suiteFunctions
{
	/** Close the suite. */
	sjme_nvm_rom_suiteCloseFunc close;
	
	/** Optional default launch parameters. */
	sjme_nvm_rom_suiteDefaultLaunchFunc defaultLaunch;
	
	/** Initialize suite. */
	sjme_nvm_rom_suiteInitFunc init;

	/** Returns the ID of the given library. */
	sjme_nvm_rom_suiteLibraryIdFunc libraryId;

	/** Lists the libraries in the suite. */
	sjme_nvm_rom_suiteListLibrariesFunc list;

	/** Loads a single library. */
	sjme_nvm_rom_suiteLoadLibraryFunc loadLibrary;
};

struct sjme_nvm_rom_suiteBase
{
	/** Common data. */
	sjme_nvm_commonBase common;
	
	/** Functions. */
	const sjme_nvm_rom_suiteFunctions* functions;
	
	/** The allocation pool to use. */
	sjme_alloc_pool allocPool;
	
	/** The handle, may be to a seekable. */
	sjme_pointer handle;
	
	/** Libraries that exist within the suite. */
	sjme_list(sjme_nvm_rom_library)* libraries;

	/** The clutter level to use. */
	sjme_nvm_bootClutterLevel clutterLevel;

	/** Any extra data as needed. */
	sjme_pointer extra;

	/** Should extra be freed if not @code NULL @endcode? */
	sjme_jboolean freeExtra;
};

/**
 * Attempts to load a class from the given library, caching it accordingly.
 * 
 * @param inLibrary The input library.
 * @param outClassInfo The resultant parsed classed.
 * @param fileName The name of the file.
 * @return Any resultant error, if any.
 * @since 2024/10/25 
 */
sjme_errorCode sjme_nvm_rom_libraryCacheClass(
	sjme_attrInNotNull sjme_nvm_rom_library inLibrary,
	sjme_attrOutNotNull sjme_nvm_class_info* outClassInfo,
	sjme_attrInNotNull sjme_lpcstr fileName);

/**
 * Initializes a library from a Zip that is already loaded.
 *
 * @param pool The pool to use for allocations.
 * @param outLibrary The resultant library.
 * @param libName The library name.
 * @param prefix Optional prefix when accessing Zip contents.
 * @param zip The Zip to access as a library.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2024/08/16
 */
sjme_errorCode sjme_nvm_rom_libraryFromZip(
	sjme_attrInNotNull sjme_alloc_pool pool,
	sjme_attrOutNotNull sjme_nvm_rom_library* outLibrary,
	sjme_attrInNotNull sjme_lpcstr libName,
	sjme_attrInNullable sjme_lpcstr prefix,
	sjme_attrInNotNull sjme_zip zip);

/**
 * Initializes a library from a Zip that is on the disk, this will load the
 * Zip.
 *
 * @param pool The pool to use for allocations.
 * @param outLibrary The resultant library.
 * @param nal The Native abstraction layer to use for file access.
 * @param zipPath The path to the Zip/Jar.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2026/10/14
 */
sjme_errorCode sjme_nvm_rom_libraryFromZipFile(
	sjme_attrInNotNull sjme_alloc_pool pool,
	sjme_attrOutNotNull sjme_nvm_rom_library* outLibrary,
	sjme_attrInNotNull const sjme_nal* nal,
	sjme_attrInNotNull sjme_path* zipPath);

/**
 * Initializes a library from a Zip that is in memory, this will load the Zip.
 *
 * @param pool The pool to use for allocations.
 * @param outLibrary The resultant library.
 * @param libName The library name.
 * @param base The base address where the Zip is.
 * @param length The length of the Zip.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INDEX_OUT_OF_BOUNDS ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2024/01/01
 */
sjme_errorCode sjme_nvm_rom_libraryFromZipMemory(
	sjme_attrInNotNull sjme_alloc_pool pool,
	sjme_attrOutNotNull sjme_nvm_rom_library* outLibrary,
	sjme_attrInNotNull sjme_lpcstr libName,
	sjme_attrInNotNull sjme_cpointer base,
	sjme_attrInPositive sjme_jint length);

/**
 * Initializes a library from a Zip that is a given seekable, this will load
 * the Zip.
 *
 * @param pool The pool to use for allocations.
 * @param outLibrary The resultant library.
 * @param libName The library name.
 * @param seekable The seekable to access the Zip through.
 * @return Any resultant error, if any.
 * @since 2024/01/01
 */
sjme_errorCode sjme_nvm_rom_libraryFromZipSeekable(
	sjme_attrInNotNull sjme_alloc_pool pool,
	sjme_attrOutNotNull sjme_nvm_rom_library* outLibrary,
	sjme_attrInNotNull sjme_lpcstr libName,
	sjme_attrInNotNull sjme_seekable seekable);

/**
 * Calculates the hash of the given library.
 *
 * @param library The library to calculate the hash of.
 * @param outHash The output hash.
 * @return On any resultant error.
 * @throws SJME_ERROR_ILLEGAL_STATE ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2023/12/27
 */
sjme_errorCode sjme_nvm_rom_libraryHash(
	sjme_attrInNotNull sjme_nvm_rom_library library,
	sjme_attrOutNotNull sjme_jint* outHash);

/**
 * Makes a virtual library from the given functions.
 *
 * @param allocPool The pool to allocate within.
 * @param outLibrary The output library.
 * @param libName The library name.
 * @param data Any data to forward to the initializer.
 * @param inFunctions The functions which define how to access the library.
 * @param copyFrontEnd Input front end initialization, is optional.
 * @return Any error code.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2023/12/29
 */
sjme_errorCode sjme_nvm_rom_libraryNew(
	sjme_attrInNotNull sjme_alloc_pool allocPool,
	sjme_attrOutNotNull sjme_nvm_rom_library* outLibrary,
	sjme_attrInNotNull sjme_lpcstr libName,
	sjme_attrInNullable sjme_pointer data,
	sjme_attrInNotNull const sjme_nvm_rom_libraryFunctions* inFunctions,
	sjme_attrInNullable const sjme_frontEnd* copyFrontEnd);

/**
 * Returns the path of the library, or a name that represents it.
 * 
 * @param library The library to get the path of.
 * @param outBuf The output buffer.
 * @param outLen The buffer length.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT If the buffer length is zero or
 * negative.
 * @throws SJME_ERROR_NULL_ARGUMENTS On null arguments.
 * @since 2026/12/06
 */
sjme_errorCode sjme_nvm_rom_libraryPath(
	sjme_attrInNotNull sjme_nvm_rom_library library,
	sjme_attrInOutNotNullBuf(outLen) sjme_lpstr outBuf,
	sjme_attrInPositive sjme_jint outLen);
	
/**
 * Reads from a library directly to access its raw bytes.
 *
 * @param library The library to access.
 * @param destPtr The destination buffer.
 * @param srcPos The source position.
 * @param length The number of bytes to read.
 * @return Any resultant error if any.
 * @since 2023/12/30
 */
sjme_errorCode sjme_nvm_rom_libraryRawRead(
	sjme_attrInNotNull sjme_nvm_rom_library library,
	sjme_attrOutNotNullBuf(length) sjme_pointer destPtr,
	sjme_attrInPositive sjme_jint srcPos,
	sjme_attrInPositive sjme_jint length);

/**
 * Reads from a library directly to access its raw bytes, this variant of
 * the function provides more control over offsets so that it can more easily
 * be used with iterators and such.
 *
 * @param library The library to access.
 * @param destPtr The destination buffer.
 * @param destOffset The offset into the destination.
 * @param srcPos The source position.
 * @param srcOffset The source offset.
 * @param length The number of bytes to read.
 * @return Any resultant error if any.
 * @throws SJME_ERROR_INDEX_OUT_OF_BOUNDS ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @throws SJME_ERROR_UNSUPPORTED_OPERATION ...?
 * @since 2023/12/30
 */
sjme_errorCode sjme_nvm_rom_libraryRawReadIter(
	sjme_attrInNotNull sjme_nvm_rom_library library,
	sjme_attrOutNotNullBuf(length) void* destPtr,
	sjme_attrInPositive sjme_jint destOffset,
	sjme_attrInPositive sjme_jint srcPos,
	sjme_attrInPositive sjme_jint srcOffset,
	sjme_attrInPositive sjme_jint length);

/**
 * Returns the raw size of the library.
 *
 * @param library The library to get the raw size of.
 * @param outSize The resultant size.
 * @return Any resultant error code.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @throws SJME_ERROR_UNSUPPORTED_OPERATION ...?
 * @since 2023/12/30
 */
sjme_errorCode sjme_nvm_rom_libraryRawSize(
	sjme_attrInNotNull sjme_nvm_rom_library library,
	sjme_attrOutNotNull sjme_jint* outSize);

/**
 * Obtains the given resource as a stream.
 *
 * @param inLibrary The library to get the resource from.
 * @param outStream The resultant stream.
 * @param rcName The name of the resource to obtain.
 * @return On any errors, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @throws SJME_ERROR_RESOURCE_NOT_FOUND ...?
 * @since 2023/12/31
 */
sjme_errorCode sjme_nvm_rom_libraryResourceAsStream(
	sjme_attrInNotNull sjme_nvm_rom_library inLibrary,
	sjme_attrOutNotNull sjme_stream_input* outStream,
	sjme_attrInNotNull sjme_lpcstr rcName);

/**
 * Checks if the given resource exists.
 * 
 * @param inLibrary The input library. 
 * @param outExists If this exists or not.
 * @param rcName The resource name.
 * @return Any resultant error, if any.
 * @since 2024/10/26
 */
sjme_errorCode sjme_nvm_rom_libraryResourceExists(
	sjme_attrInNotNull sjme_nvm_rom_library inLibrary,
	sjme_attrOutNotNull sjme_jboolean* outExists,
	sjme_attrInNotNull sjme_lpcstr rcName);

/**
 * Resolves the class path library by their ID.
 *
 * @param inSuite The suite to look within.
 * @param inIds The IDs to obtain.
 * @param outLibs The output libraries.
 * @return Any resultant error state.
 * @throws SJME_ERROR_ILLEGAL_STATE ...?
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_LIBRARY_NOT_FOUND ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2023/12/18
 */
sjme_errorCode sjme_nvm_rom_resolveClassPathById(
	sjme_attrInNotNull sjme_nvm_rom_suite inSuite,
	sjme_attrInNotNull const sjme_list(sjme_jint)* inIds,
	sjme_attrOutNotNull sjme_list(sjme_nvm_rom_library)** outLibs);

/**
 * Resolves the class path library by their name.
 *
 * @param inSuite The suite to look within.
 * @param inNames The names to obtain.
 * @param outLibs The output libraries.
 * @return Any resultant error state.
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_LIBRARY_NOT_FOUND ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2023/12/18
 */
sjme_errorCode sjme_nvm_rom_resolveClassPathByName(
	sjme_attrInNotNull sjme_nvm_rom_suite inSuite,
	sjme_attrInNotNull const sjme_list(sjme_lpcstr)* inNames,
	sjme_attrOutNotNull sjme_list(sjme_nvm_rom_library)** outLibs);

/**
 * Resolves a single library by its index in the given suite.
 *
 * @param inSuite The suite to look in.
 * @param inId The ID of the library.
 * @param outLib The resultant library.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_ILLEGAL_STATE ...?
 * @throws SJME_ERROR_LIBRARY_NOT_FOUND ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2026/06/17
 */
sjme_errorCode sjme_nvm_rom_resolveLibraryById(
	sjme_attrInNotNull sjme_nvm_rom_suite inSuite,
	sjme_attrInValue sjme_jint inId,
	sjme_attrOutNotNull sjme_nvm_rom_library* outLib);

/**
 * Resolves a single library by name in the given suite.
 *
 * @param inSuite The suite to look in.
 * @param inName The name of the library to lookup.
 * @param outLib The resultant library.
 * @return Any resultant error, if any.
 * @since 2026/06/17
 */
sjme_errorCode sjme_nvm_rom_resolveLibraryByName(
	sjme_attrInNotNull sjme_nvm_rom_suite inSuite,
	sjme_attrInNotNull sjme_lpcstr inName,
	sjme_attrOutNotNull sjme_nvm_rom_library* outLib);

/**
 * Obtains the default launch parameters from the given suite.
 * 
 * @param allocPool The pool to allocate within.
 * @param inSuite The suite to get the launch parameters from.
 * @param outTarget The target classes and libraries to run.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @throws SJME_ERROR_UNSUPPORTED_OPERATION ...?
 * @since 2024/08/16
 */
sjme_errorCode sjme_nvm_rom_suiteDefaultLaunch(
	sjme_attrInNotNull sjme_alloc_pool allocPool,
	sjme_attrInNotNull sjme_nvm_rom_suite inSuite,
	sjme_attrOutNotNull sjme_nvm_rom_suiteRunTarget* outTarget);

/**
 * Combines multiple suites into one.
 *
 * @param pool The pool to allocate within.
 * @param outSuite The output suite.
 * @param inSuites The input suites.
 * @param numInSuites The number of input suites.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_INVALID_ARGUMENT ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @throws SJME_ERROR_UNKNOWN ...?
 * @since 2024/08/16
 */
sjme_errorCode sjme_nvm_rom_suiteFromMerge(
	sjme_attrInNotNull sjme_alloc_pool pool,
	sjme_attrOutNotNull sjme_nvm_rom_suite* outSuite,
	sjme_attrInNotNull sjme_nvm_rom_suite* inSuites,
	sjme_attrInPositive sjme_jint numInSuites);

/**
 * Loads a suite with a single library from the given Zip file.
 *
 * @param pool The allocation pool to use.
 * @param outSuite The resultant suite.
 * @param nal The native abstraction layer to use.
 * @param zipPath The path to the Zip/Jar file.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_FILE_NOT_FOUND ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2026/10/14
 */
sjme_errorCode sjme_nvm_rom_suiteFromZipFileSingle(
	sjme_attrInNotNull sjme_alloc_pool pool,
	sjme_attrOutNotNull sjme_nvm_rom_suite* outSuite,
	sjme_attrInNotNull const sjme_nal* nal,
	sjme_attrInNotNull sjme_path* zipPath);

/**
 * Initializes a suite from a Zip.
 *
 * @param pool The pool to use for allocations.
 * @param outSuite The resultant suite.
 * @param seekable The seekable to access the Zip through.
 * @param clutterLevel The clutter level to use for the ROM by default.
 * @return Any resultant error, if any.
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2024/08/11
 */
sjme_errorCode sjme_nvm_rom_suiteFromZipSeekable(
	sjme_attrInNotNull sjme_alloc_pool pool,
	sjme_attrOutNotNull sjme_nvm_rom_suite* outSuite,
	sjme_attrInNotNull sjme_seekable seekable,
	sjme_attrInValue sjme_nvm_bootClutterLevel clutterLevel);

/**
 * Initializes a suite that wraps a single Zip file.
 *
 * @param pool The pool to use for allocations.
 * @param outSuite The resultant suite.
 * @param seekable The seekable to access the Zip through.
 * @param suitePath The path of the suite, if this is @code NULL @endcode then
 * this will be set to @code suiteName @endcode.
 * @param suiteName The name of the suite.
 * @return Any resultant error, if any.
 * @since 2026/10/11
 */
sjme_errorCode sjme_nvm_rom_suiteFromZipSeekableSingle(
	sjme_attrInNotNull sjme_alloc_pool pool,
	sjme_attrOutNotNull sjme_nvm_rom_suite* outSuite,
	sjme_attrInNotNull sjme_seekable seekable,
	sjme_attrInNullable sjme_lpcstr suitePath,
	sjme_attrInNotNull sjme_lpcstr suiteName);

/**
 * Returns all the libraries which are available within this suite.
 *
 * @param inSuite The input suite.
 * @param outLibs The resultant libraries.
 * @return Any resultant error state.
 * @throws SJME_ERROR_ILLEGAL_STATE ...?
 * @throws SJME_ERROR_LIBRARY_NOT_FOUND ...?
 * @throws SJME_ERROR_NULL_ARGUMENTS ...?
 * @since 2023/12/20
 */
sjme_errorCode sjme_nvm_rom_suiteLibraries(
	sjme_attrInNotNull sjme_nvm_rom_suite inSuite,
	sjme_attrOutNotNull sjme_list(sjme_nvm_rom_library)** outLibs);

/**
 * Makes a virtual suite from the given functions.
 *
 * @param pool The pool to allocate within.
 * @param outSuite The output suite.
 * @param data Any data to pass to the initializer.
 * @param inFunctions The functions which define how to access the suite.
 * @param clutterLevel The clutter level to use.
 * @param copyFrontEnd Input front end initialization, is optional.
 * @return Any error code.
 * @since 2023/12/15
 */
sjme_errorCode sjme_nvm_rom_suiteNew(
	sjme_attrInNotNull sjme_alloc_pool pool,
	sjme_attrOutNotNull sjme_nvm_rom_suite* outSuite,
	sjme_attrInNullable sjme_pointer data,
	sjme_attrInNotNull const sjme_nvm_rom_suiteFunctions* inFunctions,
	sjme_attrInValue sjme_nvm_bootClutterLevel clutterLevel,
	sjme_attrInNullable const sjme_frontEnd* copyFrontEnd);

/*--------------------------------------------------------------------------*/

/* Anti-C++. */
#ifdef __cplusplus
	#ifdef SJME_CXX_SQUIRRELJME_ROM_H
}
		#undef SJME_CXX_SQUIRRELJME_ROM_H
		#undef SJME_CXX_IS_EXTERNED
	#endif /* #ifdef SJME_CXX_SQUIRRELJME_ROM_H */
#endif     /* #ifdef __cplusplus */

#endif /* SQUIRRELJME_ROM_H */
