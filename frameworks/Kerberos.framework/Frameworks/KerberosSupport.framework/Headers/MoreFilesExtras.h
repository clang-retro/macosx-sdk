/*
 * MoreFilesExtras.h: more File Manager functions (MoreFiles).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published MoreFiles and Kerberos for Macintosh documentation.
 */
#ifndef __MOREFILESEXTRAS__
#define __MOREFILESEXTRAS__

#include <CoreServices/CoreServices.h>

#ifdef __cplusplus
extern "C" {
#endif


/* The access rights of the user (ioACUser). */
enum {
	acUserAccessMask = 0x07,
	acUserFull = 0x00,
	acUserNone = acUserAccessMask,
	acUserDropBox = 0x03,
	acUserBulletinBoard = 0x04
};

/* The deny modes and access modes of HOpenAware and HOpenRFAware. */
enum {
	dmNone = 0x0000,
	dmNoneDenyRd = 0x0010,
	dmNoneDenyWr = 0x0020,
	dmNoneDenyRdWr = 0x0030,
	dmRd = 0x0001,
	dmRdDenyRd = 0x0011,
	dmRdDenyWr = 0x0021,
	dmRdDenyRdWr = 0x0031,
	dmWr = 0x0002,
	dmWrDenyRd = 0x0012,
	dmWrDenyWr = 0x0022,
	dmWrDenyRdWr = 0x0032,
	dmRdWr = 0x0003,
	dmRdWrDenyRd = 0x0013,
	dmRdWrDenyWr = 0x0023,
	dmRdWrDenyRdWr = 0x0033
};

#pragma options align=mac68k

/* A parameter block of any File Manager call. */
union UniversalFMPB {
	ParamBlockRec PB;
	CInfoPBRec ciPB;
	DTPBRec dtPB;
	HParamBlockRec hPB;
	CMovePBRec cmPB;
	WDPBRec wdPB;
	FCBPBRec fcbPB;
	XVolumeParam xPB;
};
typedef union UniversalFMPB UniversalFMPB;
typedef UniversalFMPB *UniversalFMPBPtr;
typedef UniversalFMPB **UniversalFMPBHandle;

/* A user or group entry of a file server. */
struct UGEntry {
	short objType;
	long objID;
	Str31 name;
};
typedef struct UGEntry UGEntry;
typedef UGEntry *UGEntryPtr;
typedef UGEntry **UGEntryHandle;

typedef unsigned char Str8[9];

/* The AFPVolMountInfo record with the fields of its data. */
struct MyAFPVolMountInfo {
	short length;
	VolumeType media;
	short flags;
	char nbpInterval;
	char nbpCount;
	short uamType;
	short zoneNameOffset;
	short serverNameOffset;
	short volNameOffset;
	short userNameOffset;
	short userPasswordOffset;
	short volPasswordOffset;
	Str32 zoneName;
	char filler1;
	Str32 serverName;
	char filler2;
	Str27 volName;
	Str31 userName;
	Str8 userPassword;
	char filler3;
	Str8 volPassword;
	char filler4;
};
typedef struct MyAFPVolMountInfo MyAFPVolMountInfo;
typedef MyAFPVolMountInfo *MyAFPVolMountInfoPtr;
typedef MyAFPVolMountInfo **MyAFPVolMountInfoHandle;

/* The AFPXVolMountInfo record with the fields of its data. */
struct MyAFPXVolMountInfo {
	short length;
	VolumeType media;
	short flags;
	char nbpInterval;
	char nbpCount;
	short uamType;
	short zoneNameOffset;
	short serverNameOffset;
	short volNameOffset;
	short userNameOffset;
	short userPasswordOffset;
	short volPasswordOffset;
	short extendedFlags;
	short uamNameOffset;
	short alternateAddressOffset;
	Str32 zoneName;
	char filler1;
	Str32 serverName;
	char filler2;
	Str27 volName;
	Str31 userName;
	Str8 userPassword;
	char filler3;
	Str8 volPassword;
	char filler4;
	Str32 uamName;
	char filler5;
	char alternateAddress[1];
};
typedef struct MyAFPXVolMountInfo MyAFPXVolMountInfo;
typedef MyAFPXVolMountInfo *MyAFPXVolMountInfoPtr;
typedef MyAFPXVolMountInfo **MyAFPXVolMountInfoHandle;

#pragma options align=reset

/* The fields of a GetVolParmsInfoBuffer. A field that the version of the
   buffer does not have gives 0. */
#define GetVolParmsInfoVersion(volParms) ((volParms).vMVersion)
#define GetVolParmsInfoAttrib(volParms) ((volParms).vMAttrib)
#define GetVolParmsInfoLocalHand(volParms) ((volParms).vMLocalHand)
#define GetVolParmsInfoServerAdr(volParms) ((volParms).vMServerAdr)
#define GetVolParmsInfoVolumeGrade(volParms) (((volParms).vMVersion >= 2) ? (volParms).vMVolumeGrade : 0)
#define GetVolParmsInfoForeignPrivID(volParms) (((volParms).vMVersion >= 2) ? (volParms).vMForeignPrivID : 0)
#define GetVolParmsInfoExtendedAttributes(volParms) (((volParms).vMVersion >= 3) ? (volParms).vMExtendedAttributes : 0)

/* Tell if a volume has an attribute. */
#define hasAccessCntl(volParms) (((volParms).vMAttrib & (1L << bAccessCntl)) != 0)
#define hasBTreeMgr(volParms) (((volParms).vMAttrib & (1L << bHasBTreeMgr)) != 0)
#define hasBlankAccessPrivileges(volParms) (((volParms).vMAttrib & (1L << bHasBlankAccessPrivileges)) != 0)
#define hasCatSearch(volParms) (((volParms).vMAttrib & (1L << bHasCatSearch)) != 0)
#define hasCopyFile(volParms) (((volParms).vMAttrib & (1L << bHasCopyFile)) != 0)
#define hasDesktopMgr(volParms) (((volParms).vMAttrib & (1L << bHasDesktopMgr)) != 0)
#define hasExtFSVol(volParms) (((volParms).vMAttrib & (1L << bHasExtFSVol)) != 0)
#define hasFileIDs(volParms) (((volParms).vMAttrib & (1L << bHasFileIDs)) != 0)
#define hasFolderLock(volParms) (((volParms).vMAttrib & (1L << bHasFolderLock)) != 0)
#define hasLimitFCBs(volParms) (((volParms).vMAttrib & (1L << bLimitFCBs)) != 0)
#define hasLocalWList(volParms) (((volParms).vMAttrib & (1L << bLocalWList)) != 0)
#define hasMoveRename(volParms) (((volParms).vMAttrib & (1L << bHasMoveRename)) != 0)
#define hasNoBootBlks(volParms) (((volParms).vMAttrib & (1L << bNoBootBlks)) != 0)
#define hasNoDeskItems(volParms) (((volParms).vMAttrib & (1L << bNoDeskItems)) != 0)
#define hasNoLclSync(volParms) (((volParms).vMAttrib & (1L << bNoLclSync)) != 0)
#define hasNoMiniFndr(volParms) (((volParms).vMAttrib & (1L << bNoMiniFndr)) != 0)
#define hasNoSwitchTo(volParms) (((volParms).vMAttrib & (1L << bNoSwitchTo)) != 0)
#define hasNoSysDir(volParms) (((volParms).vMAttrib & (1L << bNoSysDir)) != 0)
#define hasNoVNEdit(volParms) (((volParms).vMAttrib & (1L << bNoVNEdit)) != 0)
#define hasOpenDeny(volParms) (((volParms).vMAttrib & (1L << bHasOpenDeny)) != 0)
#define hasPersonalAccessPrivileges(volParms) (((volParms).vMAttrib & (1L << bHasPersonalAccessPrivileges)) != 0)
#define hasShortName(volParms) (((volParms).vMAttrib & (1L << bHasShortName)) != 0)
#define hasTrshOffLine(volParms) (((volParms).vMAttrib & (1L << bTrshOffLine)) != 0)
#define hasUserGroupList(volParms) (((volParms).vMAttrib & (1L << bHasUserGroupList)) != 0)
#define supportsAsyncRequests(volParms) (((volParms).vMAttrib & (1L << bSupportsAsyncRequests)) != 0)
#define supportsTrashVolumeCache(volParms) (((volParms).vMAttrib & (1L << bSupportsTrashVolumeCache)) != 0)
#define volIsEjectable(volParms) ((GetVolParmsInfoExtendedAttributes(volParms) & (1L << bIsEjectable)) != 0)
#define volL2PCanMapFileBlocks(volParms) ((GetVolParmsInfoExtendedAttributes(volParms) & (1L << bL2PCanMapFileBlocks)) != 0)
#define volSupports2TBFiles(volParms) ((GetVolParmsInfoExtendedAttributes(volParms) & (1L << bSupports2TBFiles)) != 0)
#define volSupportsFSCatalogSearch(volParms) ((GetVolParmsInfoExtendedAttributes(volParms) & (1L << bSupportsFSCatalogSearch)) != 0)
#define volSupportsFSExchangeObjects(volParms) ((GetVolParmsInfoExtendedAttributes(volParms) & (1L << bSupportsFSExchangeObjects)) != 0)
#define volSupportsHFSPlusAPIs(volParms) ((GetVolParmsInfoExtendedAttributes(volParms) & (1L << bSupportsHFSPlusAPIs)) != 0)
#define volSupportsLongNames(volParms) ((GetVolParmsInfoExtendedAttributes(volParms) & (1L << bSupportsLongNames)) != 0)
#define volSupportsMultiScriptNames(volParms) ((GetVolParmsInfoExtendedAttributes(volParms) & (1L << bSupportsMultiScriptNames)) != 0)
#define volSupportsNamedForks(volParms) ((GetVolParmsInfoExtendedAttributes(volParms) & (1L << bSupportsNamedForks)) != 0)
#define volSupportsSubtreeIterators(volParms) ((GetVolParmsInfoExtendedAttributes(volParms) & (1L << bSupportsSubtreeIterators)) != 0)

/* Tells if a volume is on a file server. */
#define isNetworkVolume(volParms) ((volParms).vMServerAdr != 0)

/* Tell the access rights of the user (ioACUser). */
#define userIsOwner(ioACUser) (((ioACUser) & kioACUserNotOwnerMask) == 0)
#define userHasFullAccess(ioACUser) (((ioACUser) & (acUserAccessMask)) == (acUserFull))
#define userHasDropBoxAccess(ioACUser) (((ioACUser) & (acUserAccessMask)) == (acUserDropBox))
#define userHasBulletinBoard(ioACUser) (((ioACUser) & (acUserAccessMask)) == (acUserBulletinBoard))
#define userHasNoAccess(ioACUser) (((ioACUser) & (acUserAccessMask)) == (acUserNone))

/* Copies a Pascal string and truncates it to a maximum length. */
extern void TruncPString(StringPtr destination, ConstStr255Param source, short maxLength);

/* Allocates a temporary buffer. The buffer can be smaller than the requested size. */
extern Ptr GetTempBuffer(long buffReqSize, long *buffActSize);

/* Gets the volume information without the volume name. */
extern OSErr GetVolumeInfoNoName(ConstStr255Param pathname, short vRefNum, HParmBlkPtr pb);

/* Gets the extended volume information without the volume name. */
extern OSErr XGetVolumeInfoNoName(ConstStr255Param pathname, short vRefNum, XVolumeParamPtr pb);

/* Gets the catalog information of an item without its name. */
extern OSErr GetCatInfoNoName(short vRefNum, long dirID, ConstStr255Param name, CInfoPBPtr pb);

/* Gets the real volume reference number of a volume. */
extern OSErr DetermineVRefNum(ConstStr255Param pathname, short vRefNum, short *realVRefNum);

/* Gets the name, the reference number, the free bytes and the total bytes of a volume. */
extern OSErr HGetVInfo(short volReference, StringPtr volName, short *vRefNum, unsigned long *freeBytes, unsigned long *totalBytes);

/* Gets the name, the reference number, the free bytes and the total bytes (64-bit) of a volume. */
extern OSErr XGetVInfo(short volReference, StringPtr volName, short *vRefNum, UInt64 *freeBytes, UInt64 *totalBytes);

/* Tells if a volume is locked. */
extern OSErr CheckVolLock(ConstStr255Param pathname, short vRefNum);

/* Gets the file system ID of a volume. */
extern OSErr GetVolFileSystemID(ConstStr255Param pathname, short vRefNum, short *fileSystemID);

/* Unmounts and ejects a volume. */
extern OSErr UnmountAndEject(ConstStr255Param pathname, short vRefNum);

/* Gets the FSSpecs of the mounted volumes. */
extern OSErr OnLine(FSSpecPtr volumes, short reqVolCount, short *actVolCount, short *volIndex);

/* Sets the default volume and directory, and returns the old ones. */
extern OSErr SetDefault(short newVRefNum, long newDirID, short *oldVRefNum, long *oldDirID);

/* Restores the default volume and directory that SetDefault changed. */
extern OSErr RestoreDefault(short oldVRefNum, long oldDirID);

/* Gets the Finder information of a directory. */
extern OSErr GetDInfo(short vRefNum, long dirID, ConstStr255Param name, DInfo *fndrInfo);

/* Gets the Finder information of the directory that an FSSpec identifies. */
extern OSErr FSpGetDInfo(const FSSpec *spec, DInfo *fndrInfo);

/* Sets the Finder information of a directory. */
extern OSErr SetDInfo(short vRefNum, long dirID, ConstStr255Param name, const DInfo *fndrInfo);

/* Sets the Finder information of the directory that an FSSpec identifies. */
extern OSErr FSpSetDInfo(const FSSpec *spec, const DInfo *fndrInfo);

/* Gets the directory ID of an item, and tells if the item is a directory. */
extern OSErr GetDirectoryID(short vRefNum, long dirID, ConstStr255Param name, long *theDirID, Boolean *isDirectory);

/* Gets the directory ID of the item that an FSSpec identifies. */
extern OSErr FSpGetDirectoryID(const FSSpec *spec, long *theDirID, Boolean *isDirectory);

/* Gets the name of a directory. */
extern OSErr GetDirName(short vRefNum, long dirID, unsigned char *name);

/* Gets the access rights of the user to a directory. */
extern OSErr GetIOACUser(short vRefNum, long dirID, ConstStr255Param name, SInt8 *ioACUser);

/* Gets the access rights of the user to the directory that an FSSpec identifies. */
extern OSErr FSpGetIOACUser(const FSSpec *spec, SInt8 *ioACUser);

/* Gets the parent directory ID of an item. */
extern OSErr GetParentID(short vRefNum, long dirID, ConstStr255Param name, long *parID);

/* Gets the last part of a path name. */
extern OSErr GetFilenameFromPathname(ConstStr255Param pathname, unsigned char *filename);

/* Gets the real volume, the parent directory ID and the name of an item, and tells if it is a directory. */
extern OSErr GetObjectLocation(short vRefNum, long dirID, ConstStr255Param pathname, short *realVRefNum, long *realParID, unsigned char *realName, Boolean *isDirectory);

/* Gets the FSSpecs of the files or the directories in a directory. */
extern OSErr GetDirItems(short vRefNum, long dirID, ConstStr255Param name, Boolean getFiles, Boolean getDirectories, FSSpecPtr items, short reqItemCount, short *actItemCount, short *itemIndex);

/* Deletes the contents of a directory. The directory stays. */
extern OSErr DeleteDirectoryContents(short vRefNum, long dirID, ConstStr255Param name);

/* Deletes a directory and its contents. */
extern OSErr DeleteDirectory(short vRefNum, long dirID, ConstStr255Param name);

/* Tells if a file or a directory is locked. */
extern OSErr CheckObjectLock(short vRefNum, long dirID, ConstStr255Param name);

/* Tells if the item that an FSSpec identifies is locked. */
extern OSErr FSpCheckObjectLock(const FSSpec *spec);

/* Gets the size of the data fork and the resource fork of a file. */
extern OSErr GetFileSize(short vRefNum, long dirID, ConstStr255Param fileName, long *dataSize, long *rsrcSize);

/* Gets the size of the forks of the file that an FSSpec identifies. */
extern OSErr FSpGetFileSize(const FSSpec *spec, long *dataSize, long *rsrcSize);

/* Sets the modification date of an item to the current date. */
extern OSErr BumpDate(short vRefNum, long dirID, ConstStr255Param name);

/* Sets the modification date of the item that an FSSpec identifies to the current date. */
extern OSErr FSpBumpDate(const FSSpec *spec);

/* Changes the creator and the file type of a file. */
extern OSErr ChangeCreatorType(short vRefNum, long dirID, ConstStr255Param name, OSType creator, OSType fileType);

/* Changes the creator and the file type of the file that an FSSpec identifies. */
extern OSErr FSpChangeCreatorType(const FSSpec *spec, OSType creator, OSType fileType);

/* Sets or clears Finder flags of an item. */
extern OSErr ChangeFDFlags(short vRefNum, long dirID, ConstStr255Param name, Boolean setBits, unsigned short flagBits);

/* Sets or clears Finder flags of the item that an FSSpec identifies. */
extern OSErr FSpChangeFDFlags(const FSSpec *spec, Boolean setBits, unsigned short flagBits);

/* Makes an item invisible in the Finder. */
extern OSErr SetIsInvisible(short vRefNum, long dirID, ConstStr255Param name);

/* Makes the item that an FSSpec identifies invisible in the Finder. */
extern OSErr FSpSetIsInvisible(const FSSpec *spec);

/* Makes an item visible in the Finder. */
extern OSErr ClearIsInvisible(short vRefNum, long dirID, ConstStr255Param name);

/* Makes the item that an FSSpec identifies visible in the Finder. */
extern OSErr FSpClearIsInvisible(const FSSpec *spec);

/* Locks the name of an item. */
extern OSErr SetNameLocked(short vRefNum, long dirID, ConstStr255Param name);

/* Locks the name of the item that an FSSpec identifies. */
extern OSErr FSpSetNameLocked(const FSSpec *spec);

/* Unlocks the name of an item. */
extern OSErr ClearNameLocked(short vRefNum, long dirID, ConstStr255Param name);

/* Unlocks the name of the item that an FSSpec identifies. */
extern OSErr FSpClearNameLocked(const FSSpec *spec);

/* Makes a file a stationery pad. */
extern OSErr SetIsStationery(short vRefNum, long dirID, ConstStr255Param name);

/* Makes the file that an FSSpec identifies a stationery pad. */
extern OSErr FSpSetIsStationery(const FSSpec *spec);

/* Makes a stationery pad a normal file. */
extern OSErr ClearIsStationery(short vRefNum, long dirID, ConstStr255Param name);

/* Makes the stationery pad that an FSSpec identifies a normal file. */
extern OSErr FSpClearIsStationery(const FSSpec *spec);

/* Sets the custom icon flag of an item. */
extern OSErr SetHasCustomIcon(short vRefNum, long dirID, ConstStr255Param name);

/* Sets the custom icon flag of the item that an FSSpec identifies. */
extern OSErr FSpSetHasCustomIcon(const FSSpec *spec);

/* Clears the custom icon flag of an item. */
extern OSErr ClearHasCustomIcon(short vRefNum, long dirID, ConstStr255Param name);

/* Clears the custom icon flag of the item that an FSSpec identifies. */
extern OSErr FSpClearHasCustomIcon(const FSSpec *spec);

/* Clears the inited flag of an item, so that the Finder places it again. */
extern OSErr ClearHasBeenInited(short vRefNum, long dirID, ConstStr255Param name);

/* Clears the inited flag of the item that an FSSpec identifies. */
extern OSErr FSpClearHasBeenInited(const FSSpec *spec);

/* Copies the File Manager attributes of one item to a different item. */
extern OSErr CopyFileMgrAttributes(short srcVRefNum, long srcDirID, ConstStr255Param srcName, short dstVRefNum, long dstDirID, ConstStr255Param dstName, Boolean copyLockBit);

/* Copies the File Manager attributes of one FSSpec item to a different FSSpec item. */
extern OSErr FSpCopyFileMgrAttributes(const FSSpec *srcSpec, const FSSpec *dstSpec, Boolean copyLockBit);

/* Opens the data fork of a file with deny modes. */
extern OSErr HOpenAware(short vRefNum, long dirID, ConstStr255Param fileName, short denyModes, short *refNum);

/* Opens the data fork of the file that an FSSpec identifies with deny modes. */
extern OSErr FSpOpenAware(const FSSpec *spec, short denyModes, short *refNum);

/* Opens the resource fork of a file with deny modes. */
extern OSErr HOpenRFAware(short vRefNum, long dirID, ConstStr255Param fileName, short denyModes, short *refNum);

/* Opens the resource fork of the file that an FSSpec identifies with deny modes. */
extern OSErr FSpOpenRFAware(const FSSpec *spec, short denyModes, short *refNum);

/* Reads from an open file and does not keep the data in the cache. */
extern OSErr FSReadNoCache(short refNum, long *count, void *buffPtr);

/* Writes to an open file and does not keep the data in the cache. */
extern OSErr FSWriteNoCache(short refNum, long *count, const void *buffPtr);

/* Writes to an open file and then reads the data again to verify it. */
extern OSErr FSWriteVerify(short refNum, long *count, const void *buffPtr);

/* Copies the data of one open fork to a different open fork. */
extern OSErr CopyFork(short srcRefNum, short dstRefNum, void *copyBufferPtr, long copyBufferSize);

/* Gets the volume, the directory ID and the name of an open file. */
extern OSErr GetFileLocation(short refNum, short *vRefNum, long *dirID, StringPtr fileName);

/* Gets the FSSpec of an open file. */
extern OSErr FSpGetFileLocation(short refNum, FSSpec *spec);

/* Copies the access privileges of one directory to a different directory. */
extern OSErr CopyDirectoryAccess(short srcVRefNum, long srcDirID, ConstStr255Param srcName, short dstVRefNum, long dstDirID, ConstStr255Param dstName);

/* Copies the access privileges of one FSSpec directory to a different FSSpec directory. */
extern OSErr FSpCopyDirectoryAccess(const FSSpec *srcSpec, const FSSpec *dstSpec);

/* Moves and renames a file. It works also when the volume cannot do it in one operation. */
extern OSErr HMoveRenameCompat(short vRefNum, long srcDirID, ConstStr255Param srcName, long dstDirID, ConstStr255Param dstpathName, ConstStr255Param copyName);

/* Moves and renames the file that an FSSpec identifies. It works on all volumes. */
extern OSErr FSpMoveRenameCompat(const FSSpec *srcSpec, const FSSpec *dstSpec, ConstStr255Param copyName);

/* Makes an AFPVolMountInfo record for a server volume. */
extern OSErr BuildAFPVolMountInfo(short flags, char nbpInterval, char nbpCount, short uamType, unsigned char *zoneName, unsigned char *serverName, unsigned char *volName, unsigned char *userName, unsigned char *userPassword, unsigned char *volPassword, AFPVolMountInfoPtr *afpInfoPtr);

/* Gets the server, the volume and the user names from an AFPVolMountInfo record. */
extern OSErr RetrieveAFPVolMountInfo(AFPVolMountInfoPtr afpInfoPtr, short *flags, short *uamType, StringPtr zoneName, StringPtr serverName, StringPtr volName, StringPtr userName);

/* Makes an AFPXVolMountInfo record for a server volume. */
extern OSErr BuildAFPXVolMountInfo(short flags, char nbpInterval, char nbpCount, short uamType, unsigned char *zoneName, unsigned char *serverName, unsigned char *volName, unsigned char *userName, unsigned char *userPassword, unsigned char *volPassword, unsigned char *uamName, unsigned long alternateAddressLength, void *alternateAddress, AFPXVolMountInfoPtr *afpXInfoPtr);

/* Gets the names and the alternate address from an AFPXVolMountInfo record. */
extern OSErr RetrieveAFPXVolMountInfo(AFPXVolMountInfoPtr afpXInfoPtr, short *flags, short *uamType, StringPtr zoneName, StringPtr serverName, StringPtr volName, StringPtr userName, StringPtr uamName, unsigned long *alternateAddressLength, AFPAlternateAddress **alternateAddress);

/* Gets the user or group entries of the file server. */
extern OSErr GetUGEntries(short objType, UGEntryPtr entries, long reqEntryCount, long *actEntryCount, long *objID);

#ifdef __cplusplus
}
#endif

#endif /* __MOREFILESEXTRAS__ */
