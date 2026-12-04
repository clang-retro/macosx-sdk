/*
 * Search.h: catalog searches (MoreFiles).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __SEARCH__
#define __SEARCH__

#include <CoreServices/CoreServices.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Searches a directory and its subdirectories with the criteria of a CSParam block. */
extern OSErr IndexedSearch(CSParamPtr pb, long dirID);

/* Does a catalog search. It works also when the volume cannot do PBCatSearch. */
extern OSErr PBCatSearchSyncCompat(CSParamPtr paramBlock);

/* Finds the files with a name on a volume. */
extern OSErr NameFileSearch(ConstStr255Param volName, short vRefNum, ConstStr255Param fileName, FSSpecPtr matches, long reqMatchCount, long *actMatchCount, Boolean newSearch, Boolean partial);

/* Finds the files with a creator and a file type on a volume. */
extern OSErr CreatorTypeFileSearch(ConstStr255Param volName, short vRefNum, OSType creator, OSType fileType, FSSpecPtr matches, long reqMatchCount, long *actMatchCount, Boolean newSearch);

#ifdef __cplusplus
}
#endif

#endif /* __SEARCH__ */
