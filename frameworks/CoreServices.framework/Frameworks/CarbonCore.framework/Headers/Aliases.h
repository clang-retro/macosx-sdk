/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/Aliases*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __ALIASES__
#define __ALIASES__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/Files.h>
#include <CoreFoundation/CFString.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct FSAliasInfo FSAliasInfo;
typedef struct AliasRecord AliasRecord;
typedef struct FolderDesc FolderDesc;
typedef struct FolderRouting FolderRouting;

typedef Boolean (*FSAliasFilterProcPtr)(const FSRef *ref, Boolean *quitFlag, Ptr myDataPtr);
typedef FSAliasFilterProcPtr FSAliasFilterUPP;

typedef UInt32 FSAliasInfoBitmap;

enum {
    kFSAliasInfoNone = 0,
    kFSAliasInfoVolumeCreateDate = 1,
    kFSAliasInfoTargetCreateDate = 2,
    kFSAliasInfoFinderInfo = 4,
    kFSAliasInfoIsDirectory = 8,
    kFSAliasInfoIDs = 16,
    kFSAliasInfoFSInfo = 32,
    kFSAliasInfoVolumeFlags = 64,
};

struct FSAliasInfo {
    UTCDateTime volumeCreateDate;
    UTCDateTime targetCreateDate;
    OSType fileType;
    OSType fileCreator;
    UInt32 parentDirID;
    UInt32 nodeID;
    UInt16 filesystemID;
    UInt16 signature;
    Boolean volumeIsBootVolume;
    Boolean volumeIsAutomounted;
    Boolean volumeIsEjectable;
    Boolean volumeHasPersistentFileIDs;
    Boolean isDirectory;
};

typedef FSAliasInfo *FSAliasInfoPtr;

typedef AliasRecord *AliasPtr;

typedef AliasPtr *AliasHandle;

extern OSErr FSMatchAlias(const FSRef *fromFile, unsigned long rulesMask, AliasHandle alias, short *aliasCount, FSRef *aliasList, Boolean *needsUpdate, FSAliasFilterProcPtr aliasFilter, void *yourDataPtr) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr FSMatchAliasNoUI(const FSRef *fromFile, unsigned long rulesMask, AliasHandle alias, short *aliasCount, FSRef *aliasList, Boolean *needsUpdate, FSAliasFilterProcPtr aliasFilter, void *yourDataPtr) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef Boolean (*AliasFilterProcPtr)(CInfoPBPtr cpbPtr, Boolean *quitFlag, Ptr myDataPtr);
typedef AliasFilterProcPtr AliasFilterUPP;
extern AliasFilterUPP NewAliasFilterUPP(AliasFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeAliasFilterUPP(AliasFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeAliasFilterUPP(CInfoPBPtr cpbPtr, Boolean *quitFlag, Ptr myDataPtr, AliasFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr MatchAliasNoUI(const FSSpec *fromFile, unsigned long rulesMask, AliasHandle alias, short *aliasCount, FSSpecArrayPtr aliasList, Boolean *needsUpdate, AliasFilterUPP aliasFilter, void *yourDataPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ResolveAliasFileWithMountFlagsNoUI(FSSpec *theSpec, Boolean resolveAliasChains, Boolean *targetIsFolder, Boolean *wasAliased, unsigned long mountFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSType GetAliasUserType(AliasHandle alias) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void SetAliasUserType(AliasHandle alias, OSType userType) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Size GetAliasSize(AliasHandle alias) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSType GetAliasUserTypeFromPtr(const AliasRecord *alias) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void SetAliasUserTypeWithPtr(AliasPtr alias, OSType userType) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Size GetAliasSizeFromPtr(const AliasRecord *alias) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr FSNewAliasUnicode(const FSRef *fromFile, const FSRef *targetParentRef, UniCharCount targetNameLength, const UniChar *targetName, AliasHandle *inAlias, Boolean *isDirectory) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr FSNewAliasMinimalUnicode(const FSRef *targetParentRef, UniCharCount targetNameLength, const UniChar *targetName, AliasHandle *inAlias, Boolean *isDirectory) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSCopyAliasInfo(AliasHandle inAlias, HFSUniStr255 *targetName, HFSUniStr255 *volumeName, CFStringRef *pathString, FSAliasInfoBitmap *whichInfo, FSAliasInfo *info) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr FSDetermineIfRefIsEnclosedByFolder(FSVolumeRefNum domainOrVRefNum, OSType folderType, const FSRef *inRef, Boolean *outResult) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSErr DetermineIfPathIsEnclosedByFolder(FSVolumeRefNum domainOrVRefNum, OSType folderType, const UInt8 *utf8Path, Boolean pathIsRealPath, Boolean *outResult) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSNewAliasFromPath(const char *fromFilePath, const char *targetPath, OptionBits flags, AliasHandle *inAlias, Boolean *isDirectory) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus FSMatchAliasBulk(const FSRef *fromFile, unsigned long rulesMask, AliasHandle inAlias, short *aliasCount, FSRef *aliasList, Boolean *needsUpdate, FSAliasFilterProcPtr aliasFilter, void *yourDataPtr) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1010
extern OSErr ResolveSymlink(FSSpec *theSpec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

struct AliasRecord {
    OSType userType;
    unsigned short aliasSize;
};

typedef SInt16 AliasTypeInfo;

enum {
    kSystemFolderType = 'macs',
    kDesktopFolderType = 'desk',
    kTrashFolderType = 'trsh',
    kWhereToEmptyTrashFolderType = 'empt',
    kPrintMonitorDocsFolderType = 'prnt',
    kStartupFolderType = 'strt',
    kAppleMenuFolderType = 'amnu',
    kControlPanelFolderType = 'ctrl',
    kExtensionFolderType = 'extn',
    kPreferencesFolderType = 'pref',
    kTemporaryFolderType = 'temp',
    kFontFolderType = 'font',
};

extern OSErr FindFolder(SInt16 vRefNum, OSType folderType, Boolean createFolder, SInt16 *foundVRefNum, SInt32 *foundDirID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewAlias(FSSpecPtr fromFile, FSSpecPtr target, AliasHandle *alias) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewAliasMinimal(FSSpecPtr target, AliasHandle *alias) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewAliasMinimalFromFullPath(SInt16 fullpathLength, Ptr fullpath, Str32 zoneName, Str31 serverName, AliasHandle *alias) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UpdateAlias(FSSpecPtr fromFile, FSSpecPtr target, AliasHandle alias, Boolean *wasChanged) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ResolveAlias(FSSpecPtr fromFile, AliasHandle alias, FSSpecPtr target, Boolean *wasAliased) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ResolveAliasFile(FSSpecPtr theSpec, Boolean resolveAliasChains, Boolean *targetIsFolder, Boolean *wasAliased) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr MatchAlias(FSSpecPtr fromFile, SInt32 rulesMask, AliasHandle alias, SInt16 *aliasCount, FSSpecArrayPtr aliasList, Boolean *needsUpdate, AliasFilterUPP aliasFilter, Ptr yourDataPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetAliasInfo(AliasHandle alias, AliasTypeInfo index, Str63 theString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FollowFinderAlias(const FSSpec *fromFile, AliasHandle alias, Boolean logon, FSSpec *target, Boolean *wasChanged) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr IsAliasFile(const FSSpec *fileFSSpec, Boolean *aliasFileFlag, Boolean *folderFlag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ResolveAliasFileWithMountFlags(FSSpec *theSpec, Boolean resolveAliasChains, Boolean *targetIsFolder, Boolean *wasAliased, UInt32 mountFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSNewAlias(const FSRef *fromFile, const FSRef *target, AliasHandle *inAlias) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSNewAliasMinimal(const FSRef *target, AliasHandle *inAlias) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSIsAliasFile(const FSRef *fileRef, Boolean *aliasFileFlag, Boolean *folderFlag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSResolveAliasWithMountFlags(const FSRef *fromFile, AliasHandle inAlias, FSRef *target, Boolean *wasChanged, UInt32 mountFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSResolveAlias(const FSRef *fromFile, AliasHandle alias, FSRef *target, Boolean *wasChanged) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSResolveAliasFileWithMountFlags(FSRef *theRef, Boolean resolveAliasChains, Boolean *targetIsFolder, Boolean *wasAliased, UInt32 mountFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSResolveAliasFile(FSRef *theRef, Boolean resolveAliasChains, Boolean *targetIsFolder, Boolean *wasAliased) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSFollowFinderAlias(FSRef *fromFile, AliasHandle alias, Boolean logon, FSRef *target, Boolean *wasChanged) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSUpdateAlias(const FSRef *fromFile, const FSRef *target, AliasHandle alias, Boolean *wasChanged) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSFindFolder(SInt16 vRefNum, OSType folderType, Boolean createFolder, FSRef *foundRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSType FolderType;

typedef OSType FolderClass;

typedef OSType FolderLocation;

typedef UInt32 FolderDescFlags;

typedef UInt32 RoutingFlags;

enum {
    kCreateFolderAtBoot = 2,
    kCreateFolderAtBootBit = 1,
    kFolderCreatedInvisible = 4,
    kFolderCreatedInvisibleBit = 2,
    kFolderCreatedNameLocked = 8,
    kFolderCreatedNameLockedBit = 3,
    kFolderCreatedAdminPrivs = 16,
    kFolderCreatedAdminPrivsBit = 4,
    kFolderInUserFolder = 32,
    kFolderInUserFolderBit = 5,
    kFolderTrackedByAlias = 64,
    kFolderTrackedByAliasBit = 6,
    kFolderInRemoteUserFolderIfAvailable = 128,
    kFolderInRemoteUserFolderIfAvailableBit = 7,
    kFolderNeverMatchedInIdentifyFolder = 256,
    kFolderNeverMatchedInIdentifyFolderBit = 8,
    kFolderMustStayOnSameVolume = 512,
    kFolderMustStayOnSameVolumeBit = 9,
    kFolderManagerFolderInMacOS9FolderIfMacOSXIsInstalledMask = 1024,
    kFolderManagerFolderInMacOS9FolderIfMacOSXIsInstalledBit = 10,
    kFolderInLocalOrRemoteUserFolder = 160,
    kRelativeFolder = 'relf',
    kSpecialFolder = 'spcf',
    kBlessedFolder = 'blsf',
    kRootFolder = 'rotf',
    kCurrentUserFolderLocation = 'cusf',
    kFindFolderExtendedFlagsDoNotFollowAliasesBit = 0,
    kFindFolderExtendedFlagsDoNotUseUserFolderBit = 1,
    kFindFolderExtendedFlagsUseOtherUserRecord = 16777216,
    kFolderManagerNotificationMessageUserLogIn = 'log+',
    kFolderManagerNotificationMessagePreUserLogIn = 'logj',
    kFolderManagerNotificationMessageUserLogOut = 'log-',
    kFolderManagerNotificationMessagePostUserLogOut = 'logp',
    kFolderManagerNotificationDiscardCachedData = 'dche',
    kFolderManagerNotificationMessageLoginStartup = 'stup',
    kDoNotRemoveWhenCurrentApplicationQuitsBit = 0,
    kDoNotRemoveWheCurrentApplicationQuitsBit = 0,
    kStopIfAnyNotificationProcReturnsErrorBit = 31,
};

struct FolderDesc {
    Size descSize;
    FolderType foldType;
    FolderDescFlags flags;
    FolderClass foldClass;
    FolderType foldLocation;
    OSType badgeSignature;
    OSType badgeType;
    UInt32 reserved;
    Str63 name;
};

struct FolderRouting {
    Size descSize;
    OSType fileType;
    FolderType routeFromFolder;
    FolderType routeToFolder;
    RoutingFlags flags;
};

typedef OSStatus (*FolderManagerNotificationProcPtr)(OSType message, void *arg, void *userRefCon);
typedef FolderManagerNotificationProcPtr FolderManagerNotificationUPP;
extern FolderManagerNotificationUPP NewFolderManagerNotificationUPP(FolderManagerNotificationProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeFolderManagerNotificationUPP(FolderManagerNotificationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeFolderManagerNotificationUPP(OSType message, void *arg, void *userRefCon, FolderManagerNotificationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FindFolderExtended(SInt16 vol, OSType foldType, Boolean createFolder, UInt32 flags, void *data, SInt16 *vRefNum, SInt32 *dirID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSFindFolderExtended(SInt16 vol, OSType foldType, Boolean createFolder, UInt32 flags, void *data, FSRef *foundRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ReleaseFolder(SInt16 vRefNum, OSType folderType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetFolderName(SInt16 vRefNum, OSType foldType, SInt16 *foundVRefNum, StringPtr name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddFolderDescriptor(FolderType foldType, FolderDescFlags flags, FolderClass foldClass, FolderLocation foldLocation, OSType badgeSignature, OSType badgeType, ConstStr63Param name, Boolean replaceFlag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetFolderDescriptor(FolderType foldType, Size descSize, FolderDesc *foldDesc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetFolderTypes(UInt32 requestedTypeCount, UInt32 *totalTypeCount, FolderType *theTypes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RemoveFolderDescriptor(FolderType foldType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr InvalidateFolderDescriptorCache(SInt16 vRefNum, SInt32 dirID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr IdentifyFolder(SInt16 vRefNum, SInt32 dirID, FolderType *foldType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddFolderRouting(OSType fileType, FolderType routeFromFolder, FolderType routeToFolder, RoutingFlags flags, Boolean replaceFlag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RemoveFolderRouting(OSType fileType, FolderType routeFromFolder) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FindFolderRouting(OSType fileType, FolderType routeFromFolder, FolderType *routeToFolder, RoutingFlags *flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetFolderRoutings(UInt32 requestedRoutingCount, UInt32 *totalRoutingCount, Size routingSize, FolderRouting *theRoutings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FolderManagerRegisterNotificationProc(FolderManagerNotificationUPP notificationProc, void *refCon, UInt32 options) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FolderManagerUnregisterNotificationProc(FolderManagerNotificationUPP notificationProc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ResolveAliasWithMountFlags(const FSSpec *fromFile, AliasHandle alias, FSSpec *target, Boolean *wasChanged, UInt32 mountFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kOnSystemDisk = -32768,
    kOnAppropriateDisk = -32767,
    kCreateFolder = 1,
    kDontCreateFolder = 0,
};

enum {
    kResolveAliasFileNoUI = 1,
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ALIASES__ */
