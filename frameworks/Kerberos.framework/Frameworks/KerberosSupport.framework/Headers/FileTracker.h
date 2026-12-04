/*
 * FileTracker.h: keep references to files (FSSpecs) of a shared library.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __FILETRACKER__
#define __FILETRACKER__

#include <CoreServices/CoreServices.h>

#ifdef __cplusplus
extern "C" {
#endif


#pragma options align=mac68k

/* A reference to a file that the file tracker keeps. */
typedef struct {
	UInt32 fileRef;
} ShlibFileRef;

/* Makes a file reference that is not valid. */
#define InvalidateShlibFileRef(ref) ((ref).fileRef = 0xFFFFFFFF)
/* Tells if a file reference is valid. */
#define ValidShlibFileRef(ref) ((ref).fileRef != 0xFFFFFFFF)

/* Keeps an FSSpec and returns a reference to it. */
extern OSErr Shlib_MemorizeFSSpec(const FSSpec *inFileSpec, ShlibFileRef *outFileRef);

/* Gets the FSSpec that a reference identifies. */
extern OSErr Shlib_RecoverFSSpec(ShlibFileRef inFileRef, FSSpec *outFileSpec);

/* Releases the FSSpec that a reference identifies. */
extern OSErr Shlib_ForgetFSSpec(ShlibFileRef inFileRef);

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __FILETRACKER__ */
