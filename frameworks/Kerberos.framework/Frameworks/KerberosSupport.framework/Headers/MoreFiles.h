/*
 * MoreFiles.h: File Manager functions with simpler arguments (MoreFiles).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __MOREFILES__
#define __MOREFILES__

#include <CoreServices/CoreServices.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Gets the volume attributes (the GetVolParmsInfoBuffer) of a volume. */
extern OSErr HGetVolParms(ConstStr255Param volName, short vRefNum, GetVolParmsInfoBuffer *volParmsInfo, long *infoSize);

/* Creates a file without Finder information. */
extern OSErr HCreateMinimum(short vRefNum, long dirID, ConstStr255Param fileName);

/* Creates the file that an FSSpec identifies without Finder information. */
extern OSErr FSpCreateMinimum(const FSSpec *spec);

/* Exchanges the data of two files in the same volume. */
extern OSErr ExchangeFiles(short vRefNum, long srcDirID, ConstStr255Param srcName, long dstDirID, ConstStr255Param dstName);

/* Gets the parent directory ID and the name of the file that a file ID identifies. */
extern OSErr ResolveFileIDRef(ConstStr255Param volName, short vRefNum, long fileID, long *parID, StringPtr fileName);

/* Makes an FSSpec for the file that a file ID identifies. */
extern OSErr FSpResolveFileIDRef(ConstStr255Param volName, short vRefNum, long fileID, FSSpecPtr spec);

/* Creates a file ID reference for a file. */
extern OSErr CreateFileIDRef(short vRefNum, long parID, ConstStr255Param fileName, long *fileID);

/* Creates a file ID reference for the file that an FSSpec identifies. */
extern OSErr FSpCreateFileIDRef(const FSSpec *spec, long *fileID);

/* Deletes a file ID reference. */
extern OSErr DeleteFileIDRef(ConstStr255Param volName, short vRefNum, long fileID);

/* Writes the data of an open file to the volume. */
extern OSErr FlushFile(short refNum);

/* Locks a range of bytes in an open file. */
extern OSErr LockRange(short refNum, long rangeLength, long rangeStart);

/* Unlocks a range of bytes in an open file. */
extern OSErr UnlockRange(short refNum, long rangeLength, long rangeStart);

/* Gets the access privileges of a file or a directory on a foreign file system. */
extern OSErr GetForeignPrivs(short vRefNum, long dirID, ConstStr255Param name, void *foreignPrivBuffer, long *foreignPrivSize, long *foreignPrivInfo1, long *foreignPrivInfo2, long *foreignPrivInfo3, long *foreignPrivInfo4);

/* Gets the foreign access privileges of the item that an FSSpec identifies. */
extern OSErr FSpGetForeignPrivs(const FSSpec *spec, void *foreignPrivBuffer, long *foreignPrivSize, long *foreignPrivInfo1, long *foreignPrivInfo2, long *foreignPrivInfo3, long *foreignPrivInfo4);

/* Sets the access privileges of a file or a directory on a foreign file system. */
extern OSErr SetForeignPrivs(short vRefNum, long dirID, ConstStr255Param name, const void *foreignPrivBuffer, long *foreignPrivSize, long foreignPrivInfo1, long foreignPrivInfo2, long foreignPrivInfo3, long foreignPrivInfo4);

/* Sets the foreign access privileges of the item that an FSSpec identifies. */
extern OSErr FSpSetForeignPrivs(const FSSpec *spec, const void *foreignPrivBuffer, long *foreignPrivSize, long foreignPrivInfo1, long foreignPrivInfo2, long foreignPrivInfo3, long foreignPrivInfo4);

/* Gets the login method and the user name of a server volume. */
extern OSErr HGetLogInInfo(ConstStr255Param volName, short vRefNum, short *loginMethod, StringPtr userName);

/* Gets the owner, the group and the access rights of a directory. */
extern OSErr HGetDirAccess(short vRefNum, long dirID, ConstStr255Param name, long *ownerID, long *groupID, long *accessRights);

/* Gets the owner, the group and the access rights of the directory that an FSSpec identifies. */
extern OSErr FSpGetDirAccess(const FSSpec *spec, long *ownerID, long *groupID, long *accessRights);

/* Sets the owner, the group and the access rights of a directory. */
extern OSErr HSetDirAccess(short vRefNum, long dirID, ConstStr255Param name, long ownerID, long groupID, long accessRights);

/* Sets the owner, the group and the access rights of the directory that an FSSpec identifies. */
extern OSErr FSpSetDirAccess(const FSSpec *spec, long ownerID, long groupID, long accessRights);

/* Gets the user or group name of an ID. */
extern OSErr HMapID(ConstStr255Param volName, short vRefNum, long ugID, short objType, StringPtr name);

/* Gets the user or group ID of a name. */
extern OSErr HMapName(ConstStr255Param volName, short vRefNum, ConstStr255Param name, short objType, long *ugID);

/* Copies a file on a file server. The server does the copy. */
extern OSErr HCopyFile(short srcVRefNum, long srcDirID, ConstStr255Param srcName, short dstVRefNum, long dstDirID, ConstStr255Param dstPathname, ConstStr255Param copyName);

/* Copies the file that an FSSpec identifies on a file server. */
extern OSErr FSpCopyFile(const FSSpec *srcSpec, const FSSpec *dstSpec, ConstStr255Param copyName);

/* Moves a file to a different directory and renames it in one operation. */
extern OSErr HMoveRename(short vRefNum, long srcDirID, ConstStr255Param srcName, long dstDirID, ConstStr255Param dstpathName, ConstStr255Param copyName);

/* Moves the file that an FSSpec identifies and renames it in one operation. */
extern OSErr FSpMoveRename(const FSSpec *srcSpec, const FSSpec *dstSpec, ConstStr255Param copyName);

/* Gets the size of the mounting information of a volume. */
extern OSErr GetVolMountInfoSize(ConstStr255Param volName, short vRefNum, short *size);

/* Gets the mounting information of a volume. */
extern OSErr GetVolMountInfo(ConstStr255Param volName, short vRefNum, void *volMountInfo);

/* Mounts a volume from its mounting information. */
extern OSErr VolumeMount(const void *volMountInfo, short *vRefNum);

/* Makes a directory a share point. */
extern OSErr Share(short vRefNum, long dirID, ConstStr255Param name);

/* Makes the directory that an FSSpec identifies a share point. */
extern OSErr FSpShare(const FSSpec *spec);

/* Removes a share point. */
extern OSErr Unshare(short vRefNum, long dirID, ConstStr255Param name);

/* Removes the share point that an FSSpec identifies. */
extern OSErr FSpUnshare(const FSSpec *spec);

/* Gets the next user or group entry of the file server. */
extern OSErr GetUGEntry(short objType, StringPtr objName, long *objID);

#ifdef __cplusplus
}
#endif

#endif /* __MOREFILES__ */
