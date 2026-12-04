/*
 * DirectoryCopy.h: copy a directory and its contents (MoreFiles).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __DIRECTORYCOPY__
#define __DIRECTORYCOPY__

#include <CoreServices/CoreServices.h>

#ifdef __cplusplus
extern "C" {
#endif


/* The operations that can fail in a directory copy. */
enum {
	getNextItemOp = 1,
	copyDirCommentOp = 2,
	copyDirAccessPrivsOp = 3,
	copyDirFMAttributesOp = 4,
	dirCreateOp = 5,
	fileCopyOp = 6
};

/* The function that a directory copy calls when an operation fails. It
   returns true to stop the copy. */
typedef Boolean (*CopyErrProcPtr)(OSErr error, short failedOperation,
	short srcVRefNum, long srcDirID, ConstStr255Param srcName,
	short dstVRefNum, long dstDirID, ConstStr255Param dstName);

/* The function that selects the items to copy. It returns true to copy
   the item. */
typedef Boolean (*CopyFilterProcPtr)(const CInfoPBRec * const cpbPtr);

#define CallCopyErrProc(userRoutine, error, failedOperation, srcVRefNum, srcDirID, srcName, dstVRefNum, dstDirID, dstName) \
	(*(userRoutine))((error), (failedOperation), (srcVRefNum), (srcDirID), (srcName), (dstVRefNum), (dstDirID), (dstName))
#define CallCopyFilterProc(userRoutine, cpbPtr) \
	(*(userRoutine))((cpbPtr))

/* Copies a directory and its contents to a different directory. A filter function selects the items to copy. */
extern OSErr FilteredDirectoryCopy(short srcVRefNum, long srcDirID, ConstStr255Param srcName, short dstVRefNum, long dstDirID, ConstStr255Param dstName, ConstStr255Param copyName, void *copyBufferPtr, long copyBufferSize, Boolean preflight, CopyErrProcPtr copyErrHandler, CopyFilterProcPtr copyFilterProc);

/* Copies the directory that an FSSpec identifies. A filter function selects the items to copy. */
extern OSErr FSpFilteredDirectoryCopy(const FSSpec *srcSpec, const FSSpec *dstSpec, ConstStr255Param copyName, void *copyBufferPtr, long copyBufferSize, Boolean preflight, CopyErrProcPtr copyErrHandler, CopyFilterProcPtr copyFilterProc);

/* Copies a directory and all its contents to a different directory. */
extern OSErr DirectoryCopy(short srcVRefNum, long srcDirID, ConstStr255Param srcName, short dstVRefNum, long dstDirID, ConstStr255Param dstName, ConstStr255Param copyName, void *copyBufferPtr, long copyBufferSize, Boolean preflight, CopyErrProcPtr copyErrHandler);

/* Copies the directory that an FSSpec identifies, with all its contents. */
extern OSErr FSpDirectoryCopy(const FSSpec *srcSpec, const FSSpec *dstSpec, ConstStr255Param copyName, void *copyBufferPtr, long copyBufferSize, Boolean preflight, CopyErrProcPtr copyErrHandler);

#ifdef __cplusplus
}
#endif

#endif /* __DIRECTORYCOPY__ */
