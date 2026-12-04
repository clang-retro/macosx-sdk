/*
 * FileCopy.h: copy a file (MoreFiles).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __FILECOPY__
#define __FILECOPY__

#include <CoreServices/CoreServices.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Copies a file to a different directory. The copy can have a different name. */
extern OSErr FileCopy(short srcVRefNum, long srcDirID, ConstStr255Param srcName, short dstVRefNum, long dstDirID, ConstStr255Param dstPathname, ConstStr255Param copyName, void *copyBufferPtr, long copyBufferSize, Boolean preflight);

/* Copies the file that an FSSpec identifies to a different directory. */
extern OSErr FSpFileCopy(const FSSpec *srcSpec, const FSSpec *dstSpec, ConstStr255Param copyName, void *copyBufferPtr, long copyBufferSize, Boolean preflight);

#ifdef __cplusplus
}
#endif

#endif /* __FILECOPY__ */
