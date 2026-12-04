/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/Files*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __FILES__
#define __FILES__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/OSUtils.h>
#include <CarbonCore/TextCommon.h>
#include <CoreFoundation/CoreFoundation.h>
#include <sys/types.h>
#include <sys/acl.h>
#if !defined(__has_include) || __has_include(<DiskArbitration/DADisk.h>)
#include <DiskArbitration/DADisk.h>
#else
typedef struct __DADisk *DADiskRef;
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct FSFileOperationClientContext FSFileOperationClientContext;
typedef struct XCInfoPBRec XCInfoPBRec;
typedef struct XVolumeParam XVolumeParam;
typedef struct FSRangeLockParam FSRangeLockParam;
typedef struct FSRefForkIOParam FSRefForkIOParam;
typedef struct FSPermissionInfo FSPermissionInfo;
typedef struct CSParam CSParam;
typedef struct VolMountInfoHeader VolMountInfoHeader;
typedef struct AFPVolMountInfo AFPVolMountInfo;
typedef struct AFPXVolMountInfo AFPXVolMountInfo;
typedef struct AFPTagData AFPTagData;
typedef struct AFPAlternateAddress AFPAlternateAddress;
typedef struct FInfo FInfo;
typedef struct FXInfo FXInfo;
typedef struct DInfo DInfo;
typedef struct DXInfo DXInfo;
typedef struct IOParam IOParam;
typedef struct FileParam FileParam;
typedef struct VolumeParam VolumeParam;
typedef struct CntrlParam CntrlParam;
typedef union ParamBlockRec ParamBlockRec;
typedef struct HIoParam HIoParam;
typedef struct HFileParam HFileParam;
typedef struct HVolumeParam HVolumeParam;
typedef union HParamBlockRec HParamBlockRec;
typedef struct HFileInfo HFileInfo;
typedef struct DirInfo DirInfo;
typedef union CInfoPBRec CInfoPBRec;
typedef struct CMovePBRec CMovePBRec;
typedef struct WDPBRec WDPBRec;
typedef struct FCBPBRec FCBPBRec;
typedef struct VCB VCB;
typedef struct DrvQEl DrvQEl;
typedef struct FSSpec FSSpec;
typedef struct GetVolParmsInfoBuffer GetVolParmsInfoBuffer;
typedef struct CatPositionRec CatPositionRec;
typedef struct HFSUniStr255 HFSUniStr255;
typedef struct FSRef FSRef;
typedef struct UTCDateTime UTCDateTime;
typedef struct FSCatalogInfo FSCatalogInfo;
typedef struct FSRefParam FSRefParam;
typedef struct FSSearchParams FSSearchParams;
typedef struct FSCatalogBulkParam FSCatalogBulkParam;
typedef struct FSForkIOParam FSForkIOParam;
typedef struct FSForkInfo FSForkInfo;
typedef struct FSForkCBInfoParam FSForkCBInfoParam;
typedef struct FSVolumeInfo FSVolumeInfo;
typedef struct FSVolumeInfoParam FSVolumeInfoParam;

extern OSStatus FSPathMakeRef(const UInt8 *path, FSRef *ref, Boolean *isDirectory) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kFSPathMakeRefDefaultOptions = 0,
    kFSPathMakeRefDoNotFollowLeafSymlink = 1,
};

extern OSStatus FSPathMakeRefWithOptions(const UInt8 *path, OptionBits options, FSRef *ref, Boolean *isDirectory) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSRefMakePath(const FSRef *ref, UInt8 *path, UInt32 maxPathSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CFStringRef FSCreateStringFromHFSUniStr(CFAllocatorRef alloc, const HFSUniStr255 *uniStr) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSGetHFSUniStrFromString(CFStringRef theString, HFSUniStr255 *uniStr) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSLockRange(SInt16 forkRefNum, UInt16 positionMode, SInt64 positionOffset, UInt64 requestCount, UInt64 *rangeStart) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSUnlockRange(SInt16 forkRefNum, UInt16 positionMode, SInt64 positionOffset, UInt64 requestCount, UInt64 *rangeStart) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef struct OpaqueFSVolumeOperation *FSVolumeOperation;

typedef UInt32 FSMountStatus;

typedef UInt32 FSEjectStatus;

typedef UInt32 FSUnmountStatus;

enum {
    kAsyncMountInProgress = 1,
    kAsyncMountComplete = 2,
    kAsyncUnmountInProgress = 1,
    kAsyncUnmountComplete = 2,
    kAsyncEjectInProgress = 1,
    kAsyncEjectComplete = 2,
};

enum {
    kFSMountServerMarkDoNotDisplay = 1 << 0,
    kFSMountServerMountOnMountDir = 1 << 2,
    kFSEjectVolumeForceEject = 1 << 0,
    kFSUnmountVolumeForceUnmount = 1 << 0,
};

typedef SInt16 FSVolumeRefNum;

typedef void (*FSVolumeMountProcPtr)(FSVolumeOperation volumeOp, void *clientData, OSStatus err, FSVolumeRefNum mountedVolumeRefNum);
typedef FSVolumeMountProcPtr FSVolumeMountUPP;
extern FSVolumeMountUPP NewFSVolumeMountUPP(FSVolumeMountProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void DisposeFSVolumeMountUPP(FSVolumeMountUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void InvokeFSVolumeMountUPP(FSVolumeOperation volumeOp, void *clientData, OSStatus err, FSVolumeRefNum mountedVolumeRefNum, FSVolumeMountUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef void (*FSVolumeUnmountProcPtr)(FSVolumeOperation volumeOp, void *clientData, OSStatus err, FSVolumeRefNum volumeRefNum, pid_t dissenter);
typedef FSVolumeUnmountProcPtr FSVolumeUnmountUPP;
extern FSVolumeUnmountUPP NewFSVolumeUnmountUPP(FSVolumeUnmountProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void DisposeFSVolumeUnmountUPP(FSVolumeUnmountUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void InvokeFSVolumeUnmountUPP(FSVolumeOperation volumeOp, void *clientData, OSStatus err, FSVolumeRefNum volumeRefNum, pid_t dissenter, FSVolumeUnmountUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef void (*FSVolumeEjectProcPtr)(FSVolumeOperation volumeOp, void *clientData, OSStatus err, FSVolumeRefNum volumeRefNum, pid_t dissenter);
typedef FSVolumeEjectProcPtr FSVolumeEjectUPP;
extern FSVolumeEjectUPP NewFSVolumeEjectUPP(FSVolumeEjectProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void DisposeFSVolumeEjectUPP(FSVolumeEjectUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void InvokeFSVolumeEjectUPP(FSVolumeOperation volumeOp, void *clientData, OSStatus err, FSVolumeRefNum volumeRefNum, pid_t dissenter, FSVolumeEjectUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSCreateVolumeOperation(FSVolumeOperation *volumeOp) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSDisposeVolumeOperation(FSVolumeOperation volumeOp) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSMountLocalVolumeSync(CFStringRef diskID, CFURLRef mountDir, FSVolumeRefNum *mountedVolumeRefNum, OptionBits flags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSMountLocalVolumeAsync(CFStringRef diskID, CFURLRef mountDir, FSVolumeOperation volumeOp, void *clientData, OptionBits flags, FSVolumeMountUPP callback, CFRunLoopRef runloop, CFStringRef runloopMode) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSMountServerVolumeSync(CFURLRef url, CFURLRef mountDir, CFStringRef user, CFStringRef password, FSVolumeRefNum *mountedVolumeRefNum, OptionBits flags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSMountServerVolumeAsync(CFURLRef url, CFURLRef mountDir, CFStringRef user, CFStringRef password, FSVolumeOperation volumeOp, void *clientData, OptionBits flags, FSVolumeMountUPP callback, CFRunLoopRef runloop, CFStringRef runloopMode) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSGetAsyncMountStatus(FSVolumeOperation volumeOp, FSMountStatus *status, OSStatus *volumeOpStatus, FSVolumeRefNum *mountedVolumeRefNum, void **clientData) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSUnmountVolumeSync(FSVolumeRefNum vRefNum, OptionBits flags, pid_t *dissenter) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSUnmountVolumeAsync(FSVolumeRefNum vRefNum, OptionBits flags, FSVolumeOperation volumeOp, void *clientData, FSVolumeUnmountUPP callback, CFRunLoopRef runloop, CFStringRef runloopMode) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSGetAsyncUnmountStatus(FSVolumeOperation volumeOp, FSUnmountStatus *status, OSStatus *volumeOpStatus, FSVolumeRefNum *volumeRefNum, pid_t *dissenter, void **clientData) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSCancelVolumeOperation(FSVolumeOperation volumeOp) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSEjectVolumeSync(FSVolumeRefNum vRefNum, OptionBits flags, pid_t *dissenter) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSEjectVolumeAsync(FSVolumeRefNum vRefNum, OptionBits flags, FSVolumeOperation volumeOp, void *clientData, FSVolumeEjectUPP callback, CFRunLoopRef runloop, CFStringRef runloopMode) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSGetAsyncEjectStatus(FSVolumeOperation volumeOp, FSEjectStatus *status, OSStatus *volumeOpStatus, FSVolumeRefNum *volumeRefNum, pid_t *dissenter, void **clientData) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSCopyDiskIDForVolume(FSVolumeRefNum vRefNum, CFStringRef *diskID) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FSCopyURLForVolume(FSVolumeRefNum vRefNum, CFURLRef *url) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus FSGetVolumeForDiskID(CFStringRef diskID, FSVolumeRefNum *vRefNum) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef struct __FSFileOperation *FSFileOperationRef;

typedef UInt32 FSFileOperationStage;

enum {
    kFSOperationStageUndefined = 0,
    kFSOperationStagePreflighting = 1,
    kFSOperationStageRunning = 2,
    kFSOperationStageComplete = 3,
};

enum {
    kFSFileOperationDefaultOptions = 0,
    kFSFileOperationOverwrite = 1,
    kFSFileOperationSkipSourcePermissionErrors = 2,
    kFSFileOperationDoNotMoveAcrossVolumes = 4,
    kFSFileOperationSkipPreflight = 8,
};

#pragma options align=power
struct FSFileOperationClientContext {
    CFIndex version;
    void *info;
    CFAllocatorRetainCallBack retain;
    CFAllocatorReleaseCallBack release;
    CFAllocatorCopyDescriptionCallBack copyDescription;
};
#pragma options align=reset

typedef void (*FSFileOperationStatusProcPtr)(FSFileOperationRef fileOp, const FSRef *currentItem, FSFileOperationStage stage, OSStatus error, CFDictionaryRef statusDictionary, void *info);

typedef void (*FSPathFileOperationStatusProcPtr)(FSFileOperationRef fileOp, const char *currentItem, FSFileOperationStage stage, OSStatus error, CFDictionaryRef statusDictionary, void *info);

extern const CFStringRef kFSOperationTotalBytesKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kFSOperationBytesCompleteKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kFSOperationBytesRemainingKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kFSOperationTotalObjectsKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kFSOperationObjectsCompleteKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kFSOperationObjectsRemainingKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kFSOperationTotalUserVisibleObjectsKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kFSOperationUserVisibleObjectsCompleteKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kFSOperationUserVisibleObjectsRemainingKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kFSOperationThroughputKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFTypeID FSFileOperationGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern FSFileOperationRef FSFileOperationCreate(CFAllocatorRef alloc) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSFileOperationScheduleWithRunLoop(FSFileOperationRef fileOp, CFRunLoopRef runLoop, CFStringRef runLoopMode) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSFileOperationUnscheduleFromRunLoop(FSFileOperationRef fileOp, CFRunLoopRef runLoop, CFStringRef runLoopMode) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSCopyObjectAsync(FSFileOperationRef fileOp, const FSRef *source, const FSRef *destDir, CFStringRef destName, OptionBits flags, FSFileOperationStatusProcPtr callback, CFTimeInterval statusChangeInterval, FSFileOperationClientContext *clientContext) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSMoveObjectAsync(FSFileOperationRef fileOp, const FSRef *source, const FSRef *destDir, CFStringRef destName, OptionBits flags, FSFileOperationStatusProcPtr callback, CFTimeInterval statusChangeInterval, FSFileOperationClientContext *clientContext) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSPathCopyObjectAsync(FSFileOperationRef fileOp, const char *sourcePath, const char *destDirPath, CFStringRef destName, OptionBits flags, FSPathFileOperationStatusProcPtr callback, CFTimeInterval statusChangeInterval, FSFileOperationClientContext *clientContext) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSPathMoveObjectAsync(FSFileOperationRef fileOp, const char *sourcePath, const char *destDirPath, CFStringRef destName, OptionBits flags, FSPathFileOperationStatusProcPtr callback, CFTimeInterval statusChangeInterval, FSFileOperationClientContext *clientContext) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSFileOperationCancel(FSFileOperationRef fileOp) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSFileOperationCopyStatus(FSFileOperationRef fileOp, FSRef *currentItem, FSFileOperationStage *stage, OSStatus *error, CFDictionaryRef *statusDictionary, void **info) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSPathFileOperationCopyStatus(FSFileOperationRef fileOp, char **currentItem, FSFileOperationStage *stage, OSStatus *error, CFDictionaryRef *statusDictionary, void **info) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSCopyObjectSync(const FSRef *source, const FSRef *destDir, CFStringRef destName, FSRef *target, OptionBits options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSMoveObjectSync(const FSRef *source, const FSRef *destDir, CFStringRef destName, FSRef *target, OptionBits options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSPathCopyObjectSync(const char *sourcePath, const char *destDirPath, CFStringRef destName, char **targetPath, OptionBits options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSPathMoveObjectSync(const char *sourcePath, const char *destDirPath, CFStringRef destName, char **targetPath, OptionBits options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef struct __FSFileSecurity *FSFileSecurityRef;

extern CFTypeID FSFileSecurityGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern FSFileSecurityRef FSFileSecurityCreate(CFAllocatorRef alloc) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern FSFileSecurityRef FSFileSecurityRefCreateCopy(CFAllocatorRef alloc, FSFileSecurityRef fileSec) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSFileSecurityGetOwnerUUID(FSFileSecurityRef fileSec, CFUUIDBytes *owner) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSFileSecuritySetOwnerUUID(FSFileSecurityRef fileSec, const CFUUIDBytes *owner) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSFileSecurityGetGroupUUID(FSFileSecurityRef fileSec, CFUUIDBytes *group) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSFileSecuritySetGroupUUID(FSFileSecurityRef fileSec, const CFUUIDBytes *group) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSFileSecurityCopyAccessControlList(FSFileSecurityRef fileSec, acl_t *accessControlList) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSFileSecuritySetAccessControlList(FSFileSecurityRef fileSec, acl_t accessControlList) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSFileSecurityGetOwner(FSFileSecurityRef fileSec, UInt32 *owner) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSFileSecuritySetOwner(FSFileSecurityRef fileSec, UInt32 owner) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSFileSecurityGetGroup(FSFileSecurityRef fileSec, UInt32 *group) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSFileSecuritySetGroup(FSFileSecurityRef fileSec, UInt32 group) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSFileSecurityGetMode(FSFileSecurityRef fileSec, UInt16 *mode) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSFileSecuritySetMode(FSFileSecurityRef fileSec, UInt16 mode) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef UInt32 FSCatalogInfoBitmap;

extern OSErr FSCreateFileAndOpenForkUnicode(const FSRef *parentRef, UniCharCount nameLength, const UniChar *name, FSCatalogInfoBitmap whichInfo, const FSCatalogInfo *catalogInfo, UniCharCount forkNameLength, const UniChar *forkName, SInt8 permissions, SInt16 *forkRefNum, FSRef *newRef) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean FSIsFSRefValid(const FSRef *ref) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSMoveObjectToTrashSync(const FSRef *source, FSRef *target, OptionBits options) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus FSMoveObjectToTrashAsync(FSFileOperationRef fileOp, const FSRef *source, OptionBits flags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus FSPathMoveObjectToTrashSync(const char *sourcePath, char **targetPath, OptionBits options) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus FSPathMoveObjectToTrashAsync(FSFileOperationRef fileOp, const char *sourcePath, OptionBits flags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

enum {
    kFSReplaceObjectDefaultOptions = 0,
    kFSReplaceObjectReplaceMetadata = 1,
    kFSReplaceObjectSaveOriginalAsABackup = 2,
    kFSReplaceObjectReplacePermissionInfo = 4,
    kFSReplaceObjectPreservePermissionInfo = 8,
    kFSReplaceObjectDoNotCheckObjectWriteAccess = 16,
};

extern OSStatus FSReplaceObject(const FSRef *originalObject, const FSRef *replacementObject, CFStringRef newName, CFStringRef temporaryName, const FSRef *temporaryDirectory, OptionBits flags, FSRef *resultObject) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus FSPathReplaceObject(const char *originalObjectPath, const char *replacementObjectPath, CFStringRef newName, CFStringRef temporaryName, const char *temporaryDirectoryPath, OptionBits flags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus FSGetTemporaryDirectoryForReplaceObject(const FSRef *originalObject, FSRef *temporaryDirectory, OptionBits flags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus FSPathGetTemporaryDirectoryForReplaceObject(const char *originalObjectPath, char *temporaryDirectoryPath, UInt32 maxPathSize, OptionBits flags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSErr FSUnlinkObject(const FSRef *ref) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

typedef FSRefParam *FSRefParamPtr;

extern OSErr PBUnlinkObjectSync(FSRefParamPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void PBUnlinkObjectAsync(FSRefParamPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

typedef FSRef *FSRefPtr;

extern OSErr FSResolveNodeID(FSVolumeRefNum volume, UInt32 nodeID, FSRefPtr newRef) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSErr PBFSResolveNodeIDSync(FSRefParamPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern void PBFSResolveNodeIDAsync(FSRefParamPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus FSFlushVolume(FSVolumeRefNum vRefNum) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus FSGetVolumeParms(FSVolumeRefNum volume, GetVolParmsInfoBuffer *buffer, ByteCount bufferSize) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus FSGetVolumeMountInfoSize(FSVolumeRefNum volume, ByteCount *size) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus FSGetVolumeMountInfo(FSVolumeRefNum volume, BytePtr buffer, ByteCount bufferSize, ByteCount *actualSize) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus FSVolumeMount(BytePtr buffer, FSVolumeRefNum *mountedVolume) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSCopyDADiskForVolume(FSVolumeRefNum vRefNum, DADiskRef *disk) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus FSGetVolumeForDADisk(DADiskRef disk, FSVolumeRefNum *vRefNum) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef ParamBlockRec *ParmBlkPtr;

typedef void (*IOCompletionProcPtr)(ParmBlkPtr paramBlock);
typedef IOCompletionProcPtr IOCompletionUPP;
extern IOCompletionUPP NewIOCompletionUPP(IOCompletionProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeIOCompletionUPP(IOCompletionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeIOCompletionUPP(ParmBlkPtr paramBlock, IOCompletionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct XCInfoPBRec {
    QElemPtr qLink;
    short qType;
    short ioTrap;
    Ptr ioCmdAddr;
    IOCompletionUPP ioCompletion;
    volatile OSErr ioResult;
    StringPtr ioNamePtr;
    short ioVRefNum;
    long filler1;
    StringPtr ioShortNamePtr;
    short filler2;
    short ioPDType;
    long ioPDAuxType;
    long filler3[2];
    long ioDirID;
};
#endif

typedef XCInfoPBRec *XCInfoPBPtr;

extern OSErr PBGetXCatInfoSync(XCInfoPBPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetXCatInfoAsync(XCInfoPBPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct XVolumeParam {
    QElemPtr qLink;
    short qType;
    short ioTrap;
    Ptr ioCmdAddr;
    IOCompletionUPP ioCompletion;
    volatile OSErr ioResult;
    StringPtr ioNamePtr;
    short ioVRefNum;
    UInt32 ioXVersion;
    short ioVolIndex;
    UInt32 ioVCrDate;
    UInt32 ioVLsMod;
    short ioVAtrb;
    unsigned short ioVNmFls;
    unsigned short ioVBitMap;
    unsigned short ioAllocPtr;
    unsigned short ioVNmAlBlks;
    UInt32 ioVAlBlkSiz;
    UInt32 ioVClpSiz;
    unsigned short ioAlBlSt;
    UInt32 ioVNxtCNID;
    unsigned short ioVFrBlk;
    unsigned short ioVSigWord;
    short ioVDrvInfo;
    short ioVDRefNum;
    short ioVFSID;
    UInt32 ioVBkUp;
    short ioVSeqNum;
    UInt32 ioVWrCnt;
    UInt32 ioVFilCnt;
    UInt32 ioVDirCnt;
    long ioVFndrInfo[8];
    UInt64 ioVTotalBytes;
    UInt64 ioVFreeBytes;
};
#endif

typedef XVolumeParam *XVolumeParamPtr;

extern OSErr PBXGetVolInfoSync(XVolumeParamPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBXGetVolInfoAsync(XVolumeParamPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct FSRangeLockParam {
    QElemPtr qLink;
    short qType;
    short ioTrap;
    Ptr ioCmdAddr;
    IOCompletionUPP ioCompletion;
    volatile OSErr ioResult;
    SInt16 forkRefNum;
    UInt64 requestCount;
    UInt16 positionMode;
    SInt64 positionOffset;
    UInt64 rangeStart;
};

typedef FSRangeLockParam *FSRangeLockParamPtr;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern OSStatus PBXLockRangeSync(FSRangeLockParamPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern OSStatus PBXLockRangeAsync(FSRangeLockParamPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern OSStatus PBXUnlockRangeSync(FSRangeLockParamPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern OSStatus PBXUnlockRangeAsync(FSRangeLockParamPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
#endif

struct FSRefForkIOParam {
    QElemPtr qLink;
    short qType;
    short ioTrap;
    Ptr ioCmdAddr;
    IOCompletionUPP ioCompletion;
    volatile OSErr ioResult;
    const FSRef *parentRef;
    UniCharCount nameLength;
    const UniChar *name;
    FSCatalogInfoBitmap whichInfo;
    const FSCatalogInfo *catInfo;
    UniCharCount forkNameLength;
    const UniChar *forkName;
    SInt8 permissions;
    UInt8 reserved1;
    SInt16 forkRefNum;
    FSRef *newRef;
};

typedef FSRefForkIOParam *FSRefForkIOParamPtr;

extern OSStatus PBCreateFileAndOpenForkUnicodeSync(FSRefForkIOParamPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void PBCreateFileAndOpenForkUnicodeAsync(FSRefForkIOParamPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

struct FSPermissionInfo {
    UInt32 userID;
    UInt32 groupID;
    UInt8 reserved1;
    UInt8 userAccess;
    UInt16 mode;
    FSFileSecurityRef fileSec;
};

extern FSFileSecurityRef FSFileSecurityCreateWithFSPermissionInfo(CFAllocatorRef inAllocator, const FSPermissionInfo *inPermissions) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef CInfoPBRec *CInfoPBPtr;

struct CatPositionRec {
    SInt32 initialize;
    SInt16 priv[6];
};

typedef FSSpec *FSSpecPtr;

struct CSParam {
    QElemPtr qLink;
    short qType;
    short ioTrap;
    Ptr ioCmdAddr;
    IOCompletionUPP ioCompletion;
    volatile OSErr ioResult;
    StringPtr ioNamePtr;
    short ioVRefNum;
    FSSpecPtr ioMatchPtr;
    long ioReqMatchCount;
    long ioActMatchCount;
    long ioSearchBits;
    CInfoPBPtr ioSearchInfo1;
    CInfoPBPtr ioSearchInfo2;
    long ioSearchTime;
    CatPositionRec ioCatPosition;
    Ptr ioOptBuffer;
    long ioOptBufSize;
};

typedef CSParam *CSParamPtr;

typedef OSType VolumeType;

struct VolMountInfoHeader {
    short length;
    VolumeType media;
};

typedef VolMountInfoHeader *VolMountInfoPtr;

struct AFPVolMountInfo {
    short length;
    VolumeType media;
    short flags;
    SInt8 nbpInterval;
    SInt8 nbpCount;
    short uamType;
    short zoneNameOffset;
    short serverNameOffset;
    short volNameOffset;
    short userNameOffset;
    short userPasswordOffset;
    short volPasswordOffset;
    char AFPData[144];
};

typedef AFPVolMountInfo *AFPVolMountInfoPtr;

struct AFPXVolMountInfo {
    short length;
    VolumeType media;
    short flags;
    SInt8 nbpInterval;
    SInt8 nbpCount;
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
    char AFPData[176];
};

typedef AFPXVolMountInfo *AFPXVolMountInfoPtr;

struct AFPTagData {
    UInt8 fLength;
    UInt8 fType;
    UInt8 fData[1];
};

struct AFPAlternateAddress {
    UInt8 fVersion;
    UInt8 fAddressCount;
    UInt8 fAddressList[1];
};

enum {
    AppleShareMediaType = 1634103405,
    kAFPExtendedFlagsAlternateAddressMask = 1,
    kAFPTagTypeIP = 1,
    kAFPTagTypeIPPort = 2,
    kAFPTagTypeDDP = 3,
    kAFPTagTypeDNS = 4,
    kAFPTagLengthIP = 6,
    kAFPTagLengthIPPort = 8,
    kAFPTagLengthDDP = 6,
};

enum {
    bLimitFCBs = 31,
    bLocalWList = 30,
    bNoMiniFndr = 29,
    bNoVNEdit = 28,
    bNoLclSync = 27,
    bTrshOffLine = 26,
    bNoSwitchTo = 25,
    bNoDeskItems = 20,
    bNoBootBlks = 19,
    bAccessCntl = 18,
    bNoSysDir = 17,
    bHasOpenDeny = 15,
    bHasCopyFile = 14,
    bHasMoveRename = 13,
    bHasShortName = 11,
    bHasFolderLock = 10,
    bHasPersonalAccessPrivileges = 9,
    bHasUserGroupList = 8,
    bHasCatSearch = 7,
    bHasFileIDs = 6,
    bHasBTreeMgr = 5,
    bHasBlankAccessPrivileges = 4,
    bSupportsAsyncRequests = 3,
    bSupportsTrashVolumeCache = 2,
};

enum {
    bIsEjectable = 0,
    bSupportsHFSPlusAPIs = 1,
    bSupportsFSCatalogSearch = 2,
    bSupportsFSExchangeObjects = 3,
    bSupports2TBFiles = 4,
    bSupportsLongNames = 5,
    bSupportsMultiScriptNames = 6,
    bSupportsNamedForks = 7,
    bSupportsSubtreeIterators = 8,
    bL2PCanMapFileBlocks = 9,
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus PBFSCopyFileSync(FSRefParamPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus PBFSCopyFileAsync(FSRefParamPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus PBFlushVolumeSync(FSRefParamPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus PBFlushVolumeAsync(FSRefParamPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

enum {
    fOnDesk = 1,
    fHasBundle = 8192,
    fInvisible = 16384,
    fTrash = -3,
    fDesktop = -2,
    fDisk = 0,
};

enum {
    fsCurPerm = 0,
    fsRdPerm = 1,
    fsWrPerm = 2,
    fsRdWrPerm = 3,
    fsRdWrShPerm = 4,
    fsRdDenyPerm = 16,
    fsWrDenyPerm = 32,
};

enum {
    fsAtMark = 0,
    fsFromStart = 1,
    fsFromLEOF = 2,
    fsFromMark = 3,
    rdVerify = 64,
};

enum {
    ioDirMask = 16,
};

enum {
    wrgVolTypeErr = -123,
};

struct FInfo {
    OSType fdType;
    OSType fdCreator;
    UInt16 fdFlags;
    Point fdLocation;
    UInt16 fdFldr;
};

struct FXInfo {
    UInt16 fdIconID;
    UInt16 fdUnused[4];
    UInt16 fdComment;
    SInt32 fdPutAway;
};

struct DInfo {
    Rect frRect;
    UInt16 frFlags;
    Point frLocation;
    UInt16 frView;
};

struct DXInfo {
    Point frScroll;
    SInt32 frOpenChain;
    UInt16 frUnused;
    UInt16 frComment;
    SInt32 frPutAway;
};

typedef enum {
    ioParamType,
    fileParamType,
    volumeParamType,
    cntrlParamType,
} ParamBlkType;

typedef Ptr IOMiscType;

#if !__LP64__
struct IOParam {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    SInt16 ioVRefNum;
    SInt16 ioRefNum;
    SignedByte ioVersNum;
    SignedByte ioPermssn;
    IOMiscType ioMisc;
    Ptr ioBuffer;
    SInt32 ioReqCount;
    SInt32 ioActCount;
    SInt16 ioPosMode;
    SInt32 ioPosOffset;
};
#endif

#if !__LP64__
struct FileParam {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    SInt16 ioVRefNum;
    SInt16 ioFRefNum;
    SignedByte ioFVersNum;
    SignedByte filler1;
    SInt16 ioFDirIndex;
    SignedByte ioFlAttrib;
    SignedByte ioFlVersNum;
    FInfo ioFlFndrInfo;
    SInt32 ioFlNum;
    SInt16 ioFlStBlk;
    SInt32 ioFlLgLen;
    SInt32 ioFlPyLen;
    SInt16 ioFlRStBlk;
    SInt32 ioFlRLgLen;
    SInt32 ioFlRPyLen;
    UInt32 ioFlCrDat;
    UInt32 ioFlMdDat;
};
#endif

#if !__LP64__
struct VolumeParam {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    SInt16 ioVRefNum;
    SInt32 filler2;
    SInt16 ioVolIndex;
    UInt32 ioVCrDate;
    UInt32 ioVLsBkUp;
    UInt16 ioVAtrb;
    UInt16 ioVNmFls;
    UInt16 ioVDirSt;
    UInt16 ioVBlLn;
    UInt16 ioVNmAlBlks;
    SInt32 ioVAlBlkSiz;
    SInt32 ioVClpSiz;
    UInt16 ioAlBlSt;
    SInt32 ioVNxtFNum;
    UInt16 ioVFrBlk;
};
#endif

#if !__LP64__
struct CntrlParam {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    SInt16 ioVRefNum;
    SInt16 ioCRefNum;
    SInt16 csCode;
    SInt16 csParam[11];
};
#endif

#if !__LP64__
union ParamBlockRec {
    IOParam ioParam;
    FileParam fileParam;
    VolumeParam volumeParam;
    CntrlParam cntrlParam;
};
#endif

#if !__LP64__
struct HIoParam {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    SInt16 ioVRefNum;
    SInt16 ioRefNum;
    SignedByte ioVersNum;
    SignedByte ioPermssn;
    IOMiscType ioMisc;
    Ptr ioBuffer;
    SInt32 ioReqCount;
    SInt32 ioActCount;
    SInt16 ioPosMode;
    SInt32 ioPosOffset;
};
#endif

#if !__LP64__
struct HFileParam {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    SInt16 ioVRefNum;
    SInt16 ioFRefNum;
    SignedByte ioFVersNum;
    SignedByte filler1;
    SInt16 ioFDirIndex;
    SignedByte ioFlAttrib;
    SignedByte ioFlVersNum;
    FInfo ioFlFndrInfo;
    SInt32 ioDirID;
    SInt16 ioFlStBlk;
    SInt32 ioFlLgLen;
    SInt32 ioFlPyLen;
    SInt16 ioFlRStBlk;
    SInt32 ioFlRLgLen;
    SInt32 ioFlRPyLen;
    UInt32 ioFlCrDat;
    UInt32 ioFlMdDat;
};
#endif

#if !__LP64__
struct HVolumeParam {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    SInt16 ioVRefNum;
    SInt32 pfiller2;
    SInt16 ioVolIndex;
    UInt32 ioVCrDate;
    UInt32 ioVLsMod;
    SInt16 ioVAtrb;
    UInt16 ioVNmFls;
    UInt16 ioVBitMap;
    UInt16 ioVAllocPtr;
    UInt16 ioVNmAlBlks;
    SInt32 ioVAlBlkSiz;
    SInt32 ioVClpSiz;
    UInt16 ioAlBlSt;
    SInt32 ioVNxtCNID;
    UInt16 ioVFrBlk;
    UInt16 ioVSigWord;
    SInt16 ioVDrvInfo;
    SInt16 ioVDRefNum;
    SInt16 ioVFSID;
    SInt32 ioVBkUp;
    UInt16 ioVSeqNum;
    SInt32 ioVWrCnt;
    SInt32 ioVFilCnt;
    SInt32 ioVDirCnt;
    SInt32 ioVFndrInfo[8];
};
#endif

#if !__LP64__
union HParamBlockRec {
    HIoParam ioParam;
    HFileParam fileParam;
    HVolumeParam volumeParam;
};
#endif

typedef HParamBlockRec *HParmBlkPtr;

typedef enum {
    hfileInfo,
    dirInfo,
} CInfoType;

#if !__LP64__
struct HFileInfo {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    SInt16 ioVRefNum;
    SInt16 ioFRefNum;
    SignedByte ioFVersNum;
    SignedByte filler1;
    SInt16 ioFDirIndex;
    SignedByte ioFlAttrib;
    SignedByte ioACUser;
    FInfo ioFlFndrInfo;
    SInt32 ioDirID;
    SInt16 ioFlStBlk;
    SInt32 ioFlLgLen;
    SInt32 ioFlPyLen;
    SInt16 ioFlRStBlk;
    SInt32 ioFlRLgLen;
    SInt32 ioFlRPyLen;
    UInt32 ioFlCrDat;
    UInt32 ioFlMdDat;
    UInt32 ioFlBkDat;
    FXInfo ioFlXFndrInfo;
    SInt32 ioFlParID;
    SInt32 ioFlClpSiz;
};
#endif

#if !__LP64__
struct DirInfo {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    SInt16 ioVRefNum;
    SInt16 ioFRefNum;
    SignedByte ioFVersNum;
    SignedByte filler1;
    SInt16 ioFDirIndex;
    SignedByte ioFlAttrib;
    SignedByte ioACUser;
    DInfo ioDrUsrWds;
    SInt32 ioDrDirID;
    UInt16 ioDrNmFls;
    UInt16 filler3[9];
    UInt32 ioDrCrDat;
    UInt32 ioDrMdDat;
    UInt32 ioDrBkDat;
    DXInfo ioDrFndrInfo;
    SInt32 ioDrParID;
};
#endif

#if !__LP64__
union CInfoPBRec {
    HFileInfo hFileInfo;
    DirInfo dirInfo;
};
#endif

#if !__LP64__
struct CMovePBRec {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    SInt16 ioVRefNum;
    SInt32 filler1;
    StringPtr ioNewName;
    SInt32 filler2;
    SInt32 ioNewDirID;
    SInt32 filler3[2];
    SInt32 ioDirID;
};
#endif

typedef CMovePBRec *CMovePBPtr;

#if !__LP64__
struct WDPBRec {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    SInt16 ioVRefNum;
    UInt16 filler1;
    SInt16 ioWDIndex;
    SInt32 ioWDProcID;
    SInt16 ioWDVRefNum;
    SInt16 filler2[7];
    SInt32 ioWDDirID;
};
#endif

typedef WDPBRec *WDPBPtr;

#if !__LP64__
struct FCBPBRec {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    SInt16 ioVRefNum;
    SInt16 ioRefNum;
    UInt16 filler;
    SInt16 ioFCBIndx;
    SInt16 ioFCBobnoxiousfiller;
    SInt32 ioFCBFlNm;
    UInt16 ioFCBFlags;
    SInt16 ioFCBStBlk;
    SInt32 ioFCBEOF;
    SInt32 ioFCBPLen;
    SInt32 ioFCBCrPs;
    SInt16 ioFCBVRefNum;
    SInt32 ioFCBClpSiz;
    SInt32 ioFCBParID;
};
#endif

typedef FCBPBRec *FCBPBPtr;

#if !__LP64__
struct VCB {
    QElemPtr qLink;
    SInt16 qType;
    UInt16 vcbFlags;
    UInt16 vcbSigWord;
    UInt32 vcbCrDate;
    UInt32 vcbLsMod;
    UInt16 vcbAtrb;
    UInt16 vcbNmFls;
    UInt16 vcbVBMSt;
    UInt16 vcbAllocPtr;
    UInt16 vcbNmAlBlks;
    SInt32 vcbAlBlkSiz;
    SInt32 vcbClpSiz;
    UInt16 vcbAlBlSt;
    SInt32 vcbNxtCNID;
    UInt16 vcbFreeBks;
    Byte vcbVN[28];
    SInt16 vcbDrvNum;
    SInt16 vcbDRefNum;
    SInt16 vcbFSID;
    SInt16 vcbVRefNum;
    Ptr vcbMAdr;
    Ptr vcbBufAdr;
    UInt16 vcbMLen;
    SInt16 vcbDirIndex;
    UInt16 vcbDirBlk;
    SInt32 vcbVolBkUp;
    UInt16 vcbVSeqNum;
    SInt32 vcbWrCnt;
    SInt32 vcbXTClpSiz;
    SInt32 vcbCTClpSiz;
    UInt16 vcbNmRtDirs;
    SInt32 vcbFilCnt;
    SInt32 vcbDirCnt;
    SInt32 vcbFndrInfo[8];
    UInt16 vcbVCSize;
    UInt16 vcbVBMCSiz;
    UInt16 vcbCtlCSiz;
    UInt16 vcbXTAlBlks;
    UInt16 vcbCTAlBlks;
    SInt16 vcbXTRef;
    SInt16 vcbCTRef;
    Ptr vcbCtlBuf;
    SInt32 vcbDirIDM;
    UInt16 vcbOffsM;
};
#endif

typedef VCB *VCBPtr;

#if !__LP64__
struct DrvQEl {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 dQDrive;
    SInt16 dQRefNum;
    SInt16 dQFSID;
    UInt16 dQDrvSz;
    UInt16 dQDrvSz2;
};
#endif

struct FSSpec {
    SInt16 vRefNum;
    SInt32 parID;
    Str63 name;
};

typedef FSSpecPtr FSSpecArrayPtr;

typedef const FSSpec *ConstFSSpecPtr;

extern OSErr FSRead(SInt16 rn, SInt32 *count, void *buffp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSWrite(SInt16 rn, SInt32 *count, const void *buffp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetFPos(SInt16 rn, SInt32 *filep) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetFPos(SInt16 rn, SInt16 posmode, SInt32 possoff) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetEOF(SInt16 rn, SInt32 *eof) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetEOF(SInt16 rn, SInt32 eof) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr Allocate(SInt16 rn, SInt32 *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AllocContig(SInt16 rn, SInt32 *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSClose(SInt16 rn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HGetFInfo(SInt16 vref, SInt32 dirid, ConstStringPtr name, FInfo *fndrinfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetVRefNum(SInt16 prn, SInt16 *vrn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FlushVol(ConstStringPtr voln, SInt16 vrn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UnmountVol(ConstStringPtr voln, SInt16 vrn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr Eject(ConstStringPtr voln, SInt16 vrn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBAllocContigSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBAllocContigAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHOpenSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHOpenAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBCloseSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBCloseAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBReadSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBReadAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBWriteSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBWriteAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetVInfoSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHGetVInfoSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHGetVInfoAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHCreateSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHCreateAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHDeleteSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHDeleteAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHOpenRFSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHOpenRFAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHRenameSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHRenameAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHGetFInfoSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHGetFInfoAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHSetFInfoSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHSetFInfoAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBUnmountVol(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBAllocateSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBAllocateAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetEOFSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetEOFAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBSetEOFSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBSetEOFAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBFlushVolSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBFlushVolAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHGetVolSync(WDPBPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHGetVolAsync(WDPBPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHSetVolSync(WDPBPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHSetVolAsync(WDPBPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetFPosSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetFPosAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHSetFLockSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHSetFLockAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHRstFLockSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHRstFLockAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBSetFPosSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBSetFPosAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBFlushFileSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBFlushFileAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBCatMoveSync(CMovePBPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBCatMoveAsync(CMovePBPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDirCreateSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDirCreateAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetFCBInfoSync(FCBPBPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetFCBInfoAsync(FCBPBPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetCatInfoSync(CInfoPBPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetCatInfoAsync(CInfoPBPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBSetCatInfoSync(CInfoPBPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBSetCatInfoAsync(CInfoPBPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBSetVInfoSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBSetVInfoAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBLockRangeSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBLockRangeAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBUnlockRangeSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBUnlockRangeAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBCreateFileIDRefSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBCreateFileIDRefAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDeleteFileIDRefSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDeleteFileIDRefAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBResolveFileIDRefSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBResolveFileIDRefAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBExchangeFilesSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBExchangeFilesAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBCatSearchSync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBCatSearchAsync(ParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHOpenDFSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHOpenDFAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct GetVolParmsInfoBuffer {
    SInt16 vMVersion;
    SInt32 vMAttrib;
    Handle vMLocalHand;
    SInt32 vMServerAdr;
    SInt32 vMVolumeGrade;
    SInt16 vMForeignPrivID;
    SInt32 vMExtendedAttributes;
    void *vMDeviceID;
    UniCharCount vMMaxNameLength;
};

enum {
    bHasExtFSVol = 16,
    bHasDesktopMgr = 12,
};

extern OSErr PBHGetVolParmsSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHGetVolParmsAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHGetLogInInfoSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHGetLogInInfoAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHGetDirAccessSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHGetDirAccessAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHSetDirAccessSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHSetDirAccessAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHMapIDSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHMapIDAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHMapNameSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHMapNameAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHCopyFileSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHCopyFileAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHMoveRenameSync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHMoveRenameAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHOpenDenySync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHOpenDenyAsync(HParmBlkPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSMakeFSSpec(SInt16 vRefNum, SInt32 dir_id, ConstStringPtr file_name, FSSpecPtr spec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSpExchangeFiles(FSSpecPtr src, FSSpecPtr dst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSpOpenDF(FSSpecPtr spec, SignedByte perms, SInt16 *refNum_out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSpOpenRF(FSSpecPtr spec, SignedByte perms, SInt16 *refNum_out) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSpCreate(FSSpecPtr spec, OSType creator, OSType file_type, ScriptCode script) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSpDirCreate(FSSpecPtr spec, ScriptCode script, SInt32 *created_dir_id) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSpDelete(FSSpecPtr spec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSpGetFInfo(FSSpecPtr spec, FInfo *fndr_info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSpSetFInfo(FSSpecPtr spec, FInfo *fndr_info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSpSetFLock(FSSpecPtr spec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSpRstFLock(FSSpecPtr spec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSpRename(FSSpecPtr spec, ConstStringPtr new_name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSpCatMove(FSSpecPtr src, FSSpecPtr dst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FSpCreateResFile(FSSpecPtr spec, OSType creator, OSType file_type, ScriptCode script) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 FSpOpenResFile(FSSpecPtr spec, SignedByte perms) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 HOpenResFile(SInt16 vref, SInt32 dirid, ConstStringPtr file_name, SignedByte perm) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HCreateResFile(SInt16 vrefnum, SInt32 parid, ConstStringPtr name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HCreate(SInt16 vref, SInt32 dirid, ConstStringPtr name, OSType creator, OSType type) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HOpenRF(SInt16 vref, SInt32 dirid, ConstStringPtr name, SignedByte perm, SInt16 *refp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HOpen(SInt16 vref, SInt32 dirid, ConstStringPtr name, SignedByte perm, SInt16 *refp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HOpenDF(SInt16 vref, SInt32 dirid, ConstStringPtr name, SignedByte perm, SInt16 *refp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HRename(SInt16 vref, SInt32 dirid, ConstStringPtr src, ConstStringPtr dst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HDelete(SInt16 vref, SInt32 dirid, ConstStringPtr name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBMakeFSSpecSync(HParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBMakeFSSpecAsync(HParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBShareSync(HParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBShareAsync(HParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBUnshareSync(HParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBUnshareAsync(HParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetUGEntrySync(HParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetUGEntryAsync(HParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetForeignPrivsSync(HParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetForeignPrivsAsync(HParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBSetForeignPrivsSync(HParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBSetForeignPrivsAsync(HParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHOpenRFDenySync(HParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBHOpenRFDenyAsync(HParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetVolMountInfoSize(ParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetVolMountInfo(ParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBVolumeMount(ParmBlkPtr paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HGetVol(StringPtr volName, SInt16 *vRefNum, SInt32 *dirID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HSetVol(ConstStr63Param volName, SInt16 vRefNum, SInt32 dirID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DirCreate(SInt16 vRefNum, SInt32 parentDirID, ConstStr255Param directoryName, SInt32 *createdDirID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HSetFInfo(SInt16 vRefNum, SInt32 dirID, ConstStr255Param fileName, const FInfo *fndrInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HSetFLock(SInt16 vRefNum, SInt32 dirID, ConstStr255Param fileName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HRstFLock(SInt16 vRefNum, SInt32 dirID, ConstStr255Param fileName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CatMove(SInt16 vRefNum, SInt32 dirID, ConstStr255Param oldName, SInt32 newDirID, ConstStr255Param newName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct HFSUniStr255 {
    UInt16 length;
    UniChar unicode[255];
};

typedef const HFSUniStr255 *ConstHFSUniStr255Param;

struct FSRef {
    UInt8 hidden[80];
};

struct UTCDateTime {
    UInt16 highSeconds;
    UInt32 lowSeconds;
    UInt16 fraction;
};

typedef UTCDateTime *UTCDateTimePtr;

typedef UTCDateTimePtr *UTCDateTimeHandle;

typedef UTCDateTime LocalDateTime;

enum {
    kFSCatInfoNone = 0,
    kFSCatInfoTextEncoding = 1,
    kFSCatInfoNodeFlags = 2,
    kFSCatInfoVolume = 4,
    kFSCatInfoParentDirID = 8,
    kFSCatInfoNodeID = 16,
    kFSCatInfoCreateDate = 32,
    kFSCatInfoContentMod = 64,
    kFSCatInfoAttrMod = 128,
    kFSCatInfoAccessDate = 256,
    kFSCatInfoBackupDate = 512,
    kFSCatInfoPermissions = 1024,
    kFSCatInfoFinderInfo = 2048,
    kFSCatInfoFinderXInfo = 4096,
    kFSCatInfoValence = 8192,
    kFSCatInfoDataSizes = 16384,
    kFSCatInfoRsrcSizes = 32768,
    kFSCatInfoSharingFlags = 65536,
    kFSCatInfoUserPrivs = 131072,
    kFSCatInfoAllDates = 992,
    kFSCatInfoGettableInfo = 262143,
    kFSCatInfoSettableInfo = 8163,
};
#define kFSCatInfoReserved 0xFFFC0000U

enum {
    kFSNodeLockedBit = 0,
    kFSNodeLockedMask = 1,
    kFSNodeResOpenBit = 2,
    kFSNodeResOpenMask = 4,
    kFSNodeDataOpenBit = 3,
    kFSNodeDataOpenMask = 8,
    kFSNodeIsDirectoryBit = 4,
    kFSNodeIsDirectoryMask = 16,
    kFSNodeCopyProtectBit = 6,
    kFSNodeCopyProtectMask = 64,
    kFSNodeForkOpenBit = 7,
    kFSNodeForkOpenMask = 128,
};

enum {
    kFSNodeInSharedBit = 2,
    kFSNodeInSharedMask = 4,
    kFSNodeIsMountedBit = 3,
    kFSNodeIsMountedMask = 8,
    kFSNodeIsSharePointBit = 5,
    kFSNodeIsSharePointMask = 32,
};

enum {
    kFSInvalidVolumeRefNum = 0,
    kFSIterateFlat = 0,
    kFSIterateSubtree = 1,
    kFSIterateDelete = 2,
};
#define kFSIterateReserved 0xFFFFFFFCU

struct FSCatalogInfo {
    UInt16 nodeFlags;
    FSVolumeRefNum volume;
    UInt32 parentDirID;
    UInt32 nodeID;
    UInt8 sharingFlags;
    UInt8 userPrivileges;
    UInt8 reserved1;
    UInt8 reserved2;
    UTCDateTime createDate;
    UTCDateTime contentModDate;
    UTCDateTime attributeModDate;
    UTCDateTime accessDate;
    UTCDateTime backupDate;
#if __LP64__
    UInt32 permissions[5];
#else
    UInt32 permissions[4];
#endif
    UInt8 finderInfo[16];
    UInt8 extFinderInfo[16];
    UInt64 dataLogicalSize;
    UInt64 dataPhysicalSize;
    UInt64 rsrcLogicalSize;
    UInt64 rsrcPhysicalSize;
    UInt32 valence;
    TextEncoding textEncodingHint;
};

typedef FSCatalogInfo *FSCatalogInfoPtr;

struct FSRefParam {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    IOCompletionUPP ioCompletion;
    OSErr ioResult;
    ConstStringPtr ioNamePtr;
    SInt16 ioVRefNum;
    SInt16 reserved1;
    UInt8 reserved2;
    UInt8 reserved3;
    const FSRef *ref;
    FSCatalogInfoBitmap whichInfo;
    FSCatalogInfo *catInfo;
    UniCharCount nameLength;
    const UniChar *name;
    SInt32 ioDirID;
    FSSpec *spec;
    FSRef *parentRef;
    FSRef *newRef;
    TextEncoding textEncodingHint;
    HFSUniStr255 *outName;
};

typedef struct OpaqueFSIterator *FSIterator;

typedef UInt32 FSIteratorFlags;

struct FSSearchParams {
    Duration searchTime;
    OptionBits searchBits;
    UniCharCount searchNameLength;
    const UniChar *searchName;
    FSCatalogInfo *searchInfo1;
    FSCatalogInfo *searchInfo2;
};

typedef FSSearchParams *FSSearchParamsPtr;

struct FSCatalogBulkParam {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    IOCompletionUPP ioCompletion;
    OSErr ioResult;
    Boolean containerChanged;
    UInt8 reserved;
    FSIteratorFlags iteratorFlags;
    FSIterator iterator;
    const FSRef *container;
    ItemCount maximumItems;
    ItemCount actualItems;
    FSCatalogInfoBitmap whichInfo;
    FSCatalogInfo *catalogInfo;
    FSRef *refs;
    FSSpec *specs;
    HFSUniStr255 *names;
    const FSSearchParams *searchParams;
};

typedef FSCatalogBulkParam *FSCatalogBulkParamPtr;

typedef UInt16 FSAllocationFlags;

enum {
    kFSAllocDefaultFlags = 0,
    kFSAllocAllOrNothingMask = 1,
    kFSAllocContiguousMask = 2,
    kFSAllocNoRoundUpMask = 4,
    kFSAllocReservedMask = 65528,
};

struct FSForkIOParam {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    IOCompletionUPP ioCompletion;
    OSErr ioResult;
    void *reserved1;
    SInt16 reserved2;
#if __LP64__
    int forkRefNum;
#else
    SInt16 forkRefNum;
#endif
    UInt8 reserved3;
    SInt8 permissions;
    const FSRef *ref;
    Ptr buffer;
    UInt32 requestCount;
    UInt32 actualCount;
    UInt16 positionMode;
    SInt64 positionOffset;
    FSAllocationFlags allocationFlags;
    UInt64 allocationAmount;
    UniCharCount forkNameLength;
    const UniChar *forkName;
    CatPositionRec forkIterator;
    HFSUniStr255 *outForkName;
};

typedef FSForkIOParam *FSForkIOParamPtr;

struct FSForkInfo {
    SInt8 flags;
    SInt8 permissions;
    FSVolumeRefNum volume;
    UInt32 reserved2;
    UInt32 nodeID;
    UInt32 forkID;
    UInt64 currentPosition;
    UInt64 logicalEOF;
    UInt64 physicalEOF;
    UInt64 process;
};

typedef FSForkInfo *FSForkInfoPtr;

struct FSForkCBInfoParam {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    IOCompletionUPP ioCompletion;
    OSErr ioResult;
#if __LP64__
    int desiredRefNum;
#else
    SInt16 desiredRefNum;
#endif
    SInt16 volumeRefNum;
#if __LP64__
    int iterator;
#else
    SInt16 iterator;
#endif
    SInt16 actualRefNum;
    FSRef *ref;
    FSForkInfo *forkInfo;
    HFSUniStr255 *forkName;
};

typedef FSForkCBInfoParam *FSForkCBInfoParamPtr;

typedef UInt32 FSVolumeInfoBitmap;

enum {
    kFSVolInfoNone = 0,
    kFSVolInfoCreateDate = 1,
    kFSVolInfoModDate = 2,
    kFSVolInfoBackupDate = 4,
    kFSVolInfoCheckedDate = 8,
    kFSVolInfoFileCount = 16,
    kFSVolInfoDirCount = 32,
    kFSVolInfoSizes = 64,
    kFSVolInfoBlocks = 128,
    kFSVolInfoNextAlloc = 256,
    kFSVolInfoRsrcClump = 512,
    kFSVolInfoDataClump = 1024,
    kFSVolInfoNextID = 2048,
    kFSVolInfoFinderInfo = 4096,
    kFSVolInfoFlags = 8192,
    kFSVolInfoFSInfo = 16384,
    kFSVolInfoDriveInfo = 32768,
    kFSVolInfoGettableInfo = 65535,
    kFSVolInfoSettableInfo = 12292,
};

enum {
    kFSVolFlagDefaultVolumeBit = 5,
    kFSVolFlagDefaultVolumeMask = 32,
    kFSVolFlagFilesOpenBit = 6,
    kFSVolFlagFilesOpenMask = 64,
    kFSVolFlagHardwareLockedBit = 7,
    kFSVolFlagHardwareLockedMask = 128,
    kFSVolFlagSoftwareLockedBit = 15,
    kFSVolFlagSoftwareLockedMask = 32768,
};

struct FSVolumeInfo {
    UTCDateTime createDate;
    UTCDateTime modifyDate;
    UTCDateTime backupDate;
    UTCDateTime checkedDate;
    UInt32 fileCount;
    UInt32 folderCount;
    UInt64 totalBytes;
    UInt64 freeBytes;
    UInt32 blockSize;
    UInt32 totalBlocks;
    UInt32 freeBlocks;
    UInt32 nextAllocation;
    UInt32 rsrcClumpSize;
    UInt32 dataClumpSize;
    UInt32 nextCatalogID;
    UInt8 finderInfo[32];
    UInt16 flags;
    UInt16 filesystemID;
    UInt16 signature;
    UInt16 driveNumber;
#if __LP64__
    int driverRefNum;
#else
    SInt16 driverRefNum;
#endif
};

typedef FSVolumeInfo *FSVolumeInfoPtr;

struct FSVolumeInfoParam {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    IOCompletionUPP ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    FSVolumeRefNum ioVRefNum;
    UInt32 volumeIndex;
    FSVolumeInfoBitmap whichInfo;
    FSVolumeInfo *volumeInfo;
    HFSUniStr255 *volumeName;
    FSRef *ref;
};

typedef FSVolumeInfoParam *FSVolumeInfoParamPtr;

extern OSErr FSpMakeFSRef(const FSSpec *source, FSRef *newRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSMakeFSRefUnicode(const FSRef *parentRef, UniCharCount nameLength, const UniChar *name, TextEncoding textEncodingHint, FSRef *newRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSCompareFSRefs(const FSRef *ref1, const FSRef *ref2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSCreateFileUnicode(const FSRef *parentRef, UniCharCount nameLength, const UniChar *name, FSCatalogInfoBitmap whichInfo, const FSCatalogInfo *catalogInfo, FSRef *newRef, FSSpec *newSpec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSCreateDirectoryUnicode(const FSRef *parentRef, UniCharCount nameLength, const UniChar *name, FSCatalogInfoBitmap whichInfo, const FSCatalogInfo *catalogInfo, FSRef *newRef, FSSpec *newSpec, UInt32 *newDirID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSDeleteObject(const FSRef *ref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSMoveObject(const FSRef *ref, const FSRef *destDirectory, FSRef *newRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSExchangeObjects(const FSRef *ref, const FSRef *destRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSRenameUnicode(const FSRef *ref, UniCharCount nameLength, const UniChar *name, TextEncoding textEncodingHint, FSRef *newRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSGetCatalogInfo(const FSRef *ref, FSCatalogInfoBitmap whichInfo, FSCatalogInfo *catalogInfo, HFSUniStr255 *outName, FSSpec *fsSpec, FSRef *parentRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSSetCatalogInfo(const FSRef *ref, FSCatalogInfoBitmap whichInfo, const FSCatalogInfo *catalogInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSOpenIterator(const FSRef *container, FSIteratorFlags iteratorFlags, FSIterator *iterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSCloseIterator(FSIterator iterator) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSGetCatalogInfoBulk(FSIterator iterator, ItemCount maximumObjects, ItemCount *actualObjects, Boolean *containerChanged, FSCatalogInfoBitmap whichInfo, FSCatalogInfo *catalogInfos, FSRef *refs, FSSpec *specs, HFSUniStr255 *names) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSCatalogSearch(FSIterator iterator, const FSSearchParams *searchCriteria, ItemCount maximumObjects, ItemCount *actualObjects, Boolean *containerChanged, FSCatalogInfoBitmap whichInfo, FSCatalogInfo *catalogInfos, FSRef *refs, FSSpec *specs, HFSUniStr255 *names) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSCreateFork(const FSRef *ref, UniCharCount forkNameLength, const UniChar *forkName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSDeleteFork(const FSRef *ref, UniCharCount forkNameLength, const UniChar *forkName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSIterateForks(const FSRef *ref, CatPositionRec *forkIterator, HFSUniStr255 *forkName, SInt64 *forkSize, UInt64 *forkPhysicalSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSOpenFork(const FSRef *ref, UniCharCount forkNameLength, const UniChar *forkName, SInt8 permissions, SInt16 *forkRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSReadFork(SInt16 forkRefNum, UInt16 positionMode, SInt64 positionOffset, ByteCount requestCount, void *buffer, ByteCount *actualCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSWriteFork(SInt16 forkRefNum, UInt16 positionMode, SInt64 positionOffset, ByteCount requestCount, const void *buffer, ByteCount *actualCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSGetForkPosition(SInt16 forkRefNum, SInt64 *position) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSSetForkPosition(SInt16 forkRefNum, UInt16 positionMode, SInt64 positionOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSGetForkSize(SInt16 forkRefNum, SInt64 *forkSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSSetForkSize(SInt16 forkRefNum, UInt16 positionMode, SInt64 positionOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSAllocateFork(SInt16 forkRefNum, FSAllocationFlags flags, UInt16 positionMode, SInt64 positionOffset, UInt64 requestCount, UInt64 *actualCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSFlushFork(SInt16 forkRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSCloseFork(SInt16 forkRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSGetForkCBInfo(SInt16 desiredRefNum, FSVolumeRefNum volume, SInt16 *iterator, SInt16 *actualRefNum, FSForkInfo *forkInfo, FSRef *ref, HFSUniStr255 *outForkName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSGetVolumeInfo(FSVolumeRefNum volume, ItemCount volumeIndex, FSVolumeRefNum *actualVolume, FSVolumeInfoBitmap whichInfo, FSVolumeInfo *info, HFSUniStr255 *volumeName, FSRef *rootDirectory) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSSetVolumeInfo(FSVolumeRefNum volume, FSVolumeInfoBitmap whichInfo, const FSVolumeInfo *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSGetDataForkName(HFSUniStr255 *dataForkName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSGetResourceForkName(HFSUniStr255 *resourceForkName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBMakeFSRefSync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBMakeFSRefAsync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBMakeFSRefUnicodeSync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBMakeFSRefUnicodeAsync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBCompareFSRefsSync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBCompareFSRefsAsync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBCreateFileUnicodeSync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBCreateFileUnicodeAsync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBCreateDirectoryUnicodeSync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBCreateDirectoryUnicodeAsync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDeleteObjectSync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBDeleteObjectAsync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBMoveObjectSync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBMoveObjectAsync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBExchangeObjectsSync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBExchangeObjectsAsync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBRenameUnicodeSync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBRenameUnicodeAsync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetCatalogInfoSync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBGetCatalogInfoAsync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBSetCatalogInfoSync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBSetCatalogInfoAsync(FSRefParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBOpenIteratorSync(FSCatalogBulkParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBOpenIteratorAsync(FSCatalogBulkParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBCloseIteratorSync(FSCatalogBulkParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBCloseIteratorAsync(FSCatalogBulkParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetCatalogInfoBulkSync(FSCatalogBulkParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBGetCatalogInfoBulkAsync(FSCatalogBulkParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBCatalogSearchSync(FSCatalogBulkParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBCatalogSearchAsync(FSCatalogBulkParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBCreateForkSync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBCreateForkAsync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDeleteForkSync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBDeleteForkAsync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBIterateForksSync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBIterateForksAsync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBOpenForkSync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBOpenForkAsync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBReadForkSync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBReadForkAsync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBWriteForkSync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBWriteForkAsync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetForkPositionSync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBGetForkPositionAsync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBSetForkPositionSync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBSetForkPositionAsync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetForkSizeSync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBGetForkSizeAsync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBSetForkSizeSync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBSetForkSizeAsync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBAllocateForkSync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBAllocateForkAsync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBFlushForkSync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBFlushForkAsync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBCloseForkSync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBCloseForkAsync(FSForkIOParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetForkCBInfoSync(FSForkCBInfoParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBGetForkCBInfoAsync(FSForkCBInfoParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBGetVolumeInfoSync(FSVolumeInfoParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBGetVolumeInfoAsync(FSVolumeInfoParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBSetVolumeInfoSync(FSVolumeInfoParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PBSetVolumeInfoAsync(FSVolumeInfoParam *paramBlock) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef DrvQEl *DrvQElPtr;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __FILES__ */
