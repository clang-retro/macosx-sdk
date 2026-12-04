/*
 * FSpCompat.h: FSSpec functions that also work without the FSSpec calls of the File Manager (MoreFiles).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __FSPCOMPAT__
#define __FSPCOMPAT__

#include <CoreServices/CoreServices.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Makes an FSSpec from a volume, a directory ID and a name. */
extern OSErr FSMakeFSSpecCompat(short vRefNum, long dirID, ConstStr255Param fileName, FSSpec *spec);

/* Opens the data fork of a file. */
extern OSErr FSpOpenDFCompat(const FSSpec *spec, char permission, short *refNum);

/* Opens the resource fork of a file. */
extern OSErr FSpOpenRFCompat(const FSSpec *spec, char permission, short *refNum);

/* Creates a file with a creator and a file type. */
extern OSErr FSpCreateCompat(const FSSpec *spec, OSType creator, OSType fileType, ScriptCode scriptTag);

/* Creates a directory and returns its directory ID. */
extern OSErr FSpDirCreateCompat(const FSSpec *spec, ScriptCode scriptTag, long *createdDirID);

/* Deletes a file or an empty directory. */
extern OSErr FSpDeleteCompat(const FSSpec *spec);

/* Gets the Finder information of a file. */
extern OSErr FSpGetFInfoCompat(const FSSpec *spec, FInfo *fndrInfo);

/* Sets the Finder information of a file. */
extern OSErr FSpSetFInfoCompat(const FSSpec *spec, const FInfo *fndrInfo);

/* Locks a file. */
extern OSErr FSpSetFLockCompat(const FSSpec *spec);

/* Unlocks a file. */
extern OSErr FSpRstFLockCompat(const FSSpec *spec);

/* Renames a file or a directory. */
extern OSErr FSpRenameCompat(const FSSpec *spec, ConstStr255Param newName);

/* Moves a file or a directory to a different directory on the same volume. */
extern OSErr FSpCatMoveCompat(const FSSpec *source, const FSSpec *dest);

/* Exchanges the data of two files. */
extern OSErr FSpExchangeFilesCompat(const FSSpec *source, const FSSpec *dest);

/* Opens the resource fork of a file and returns its resource file reference. */
extern short FSpOpenResFileCompat(const FSSpec *spec, SignedByte permission);

/* Creates a file with an empty resource fork. */
extern void FSpCreateResFileCompat(const FSSpec *spec, OSType creator, OSType fileType, ScriptCode scriptTag);

#ifdef __cplusplus
}
#endif

#endif /* __FSPCOMPAT__ */
