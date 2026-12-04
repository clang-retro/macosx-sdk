/*
 * MoreDesktopMgr.h: desktop database functions (MoreFiles).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __MOREDESKTOPMGR__
#define __MOREDESKTOPMGR__

#include <CoreServices/CoreServices.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Opens the desktop database of a volume. */
extern OSErr DTOpen(ConstStr255Param volName, short vRefNum, short *dtRefNum, Boolean *newDTDatabase);

/* Finds an application with a creator. It can also search the catalog. */
extern OSErr DTXGetAPPL(ConstStr255Param volName, short vRefNum, OSType creator, Boolean searchCatalog, short *applVRefNum, long *applParID, unsigned char *applName);

/* Finds an application extension with a creator. It can also search the catalog. */
extern OSErr DTXGetappe(ConstStr255Param volName, short vRefNum, OSType creator, Boolean searchCatalog, short *applVRefNum, long *applParID, unsigned char *applName);

/* Finds an application with a creator and returns its FSSpec. It can also search the catalog. */
extern OSErr FSpDTXGetAPPL(ConstStr255Param volName, short vRefNum, OSType creator, Boolean searchCatalog, FSSpec *spec);

/* Finds an application extension with a creator and returns its FSSpec. It can also search the catalog. */
extern OSErr FSpDTXGetappe(ConstStr255Param volName, short vRefNum, OSType creator, Boolean searchCatalog, FSSpec *spec);

/* Finds an application with a creator in the desktop database. */
extern OSErr DTGetAPPL(ConstStr255Param volName, short vRefNum, OSType creator, short *applVRefNum, long *applParID, unsigned char *applName);

/* Finds an application with a creator in the desktop database and returns its FSSpec. */
extern OSErr FSpDTGetAPPL(ConstStr255Param volName, short vRefNum, OSType creator, FSSpec *spec);

/* Gets an icon of a file type and a creator from the desktop database. */
extern OSErr DTGetIcon(ConstStr255Param volName, short vRefNum, short iconType, OSType fileCreator, OSType fileType, Handle *iconHandle);

/* Sets the Finder comment of a file or a directory. */
extern OSErr DTSetComment(short vRefNum, long dirID, ConstStr255Param name, ConstStr255Param comment);

/* Sets the Finder comment of the item that an FSSpec identifies. */
extern OSErr FSpDTSetComment(const FSSpec *spec, ConstStr255Param comment);

/* Gets the Finder comment of a file or a directory. */
extern OSErr DTGetComment(short vRefNum, long dirID, ConstStr255Param name, unsigned char *comment);

/* Gets the Finder comment of the item that an FSSpec identifies. */
extern OSErr FSpDTGetComment(const FSSpec *spec, unsigned char *comment);

/* Copies the Finder comment of one item to a different item. */
extern OSErr DTCopyComment(short srcVRefNum, long srcDirID, ConstStr255Param srcName, short dstVRefNum, long dstDirID, ConstStr255Param dstName);

/* Copies the Finder comment of one FSSpec item to a different FSSpec item. */
extern OSErr FSpDTCopyComment(const FSSpec *srcSpec, const FSSpec *dstSpec);

#ifdef __cplusplus
}
#endif

#endif /* __MOREDESKTOPMGR__ */
