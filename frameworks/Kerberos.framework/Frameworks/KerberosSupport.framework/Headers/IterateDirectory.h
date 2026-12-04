/*
 * IterateDirectory.h: call a function for each item in a directory tree (MoreFiles).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __ITERATEDIRECTORY__
#define __ITERATEDIRECTORY__

#include <CoreServices/CoreServices.h>

#ifdef __cplusplus
extern "C" {
#endif


/* The function that IterateDirectory calls for each item. It sets
   quitFlag to true to stop the iteration. */
typedef void (*IterateFilterProcPtr)(const CInfoPBRec * const cpbPtr,
	Boolean *quitFlag, void *yourDataPtr);

#define CallIterateFilterProc(userRoutine, cpbPtr, quitFlag, yourDataPtr) \
	(*(userRoutine))((cpbPtr), (quitFlag), (yourDataPtr))

/* Calls a filter function for each item in a directory and in its subdirectories. */
extern OSErr IterateDirectory(short vRefNum, long dirID, ConstStr255Param name, unsigned short maxLevels, IterateFilterProcPtr iterateFilter, void *yourDataPtr);

/* Calls a filter function for each item in the directory that an FSSpec identifies. */
extern OSErr FSpIterateDirectory(const FSSpec *spec, unsigned short maxLevels, IterateFilterProcPtr iterateFilter, void *yourDataPtr);

#ifdef __cplusplus
}
#endif

#endif /* __ITERATEDIRECTORY__ */
