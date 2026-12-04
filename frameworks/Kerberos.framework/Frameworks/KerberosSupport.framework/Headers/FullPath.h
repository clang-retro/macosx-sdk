/*
 * FullPath.h: convert between FSSpecs and full paths (MoreFiles).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __FULLPATH__
#define __FULLPATH__

#include <CoreServices/CoreServices.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Gets the full path of a file or a directory in a handle. */
extern OSErr GetFullPath(short vRefNum, long dirID, ConstStr255Param name, short *fullPathLength, Handle *fullPath);

/* Gets the full path of the item that an FSSpec identifies in a handle. */
extern OSErr FSpGetFullPath(const FSSpec *spec, short *fullPathLength, Handle *fullPath);

/* Makes an FSSpec from a full path. */
extern OSErr FSpLocationFromFullPath(short fullPathLength, const void *fullPath, FSSpec *spec);

/* Gets the volume, the parent directory ID and the name of the item at a full path. */
extern OSErr LocationFromFullPath(short fullPathLength, const void *fullPath, short *vRefNum, long *parID, unsigned char *name);

#ifdef __cplusplus
}
#endif

#endif /* __FULLPATH__ */
