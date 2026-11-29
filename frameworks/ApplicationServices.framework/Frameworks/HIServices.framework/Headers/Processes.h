/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIServices/Processes*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __PROCESSES__
#define __PROCESSES__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct AppParameters AppParameters;
typedef struct LaunchParamBlockRec LaunchParamBlockRec;
typedef struct ProcessInfoRec ProcessInfoRec;
typedef struct ProcessInfoExtendedRec ProcessInfoExtendedRec;
typedef struct SizeResourceRec SizeResourceRec;

enum {
    kNoProcess = 0,
    kSystemProcess = 1,
    kCurrentProcess = 2,
};

typedef unsigned short LaunchFlags;

enum {
    launchContinue = 16384,
    launchNoFileFlags = 2048,
    launchUseMinimum = 1024,
    launchDontSwitch = 512,
    launchAllow24Bit = 256,
    launchInhibitDaemon = 128,
};

struct AppParameters {
    struct {
        UInt16 what;
        UInt32 message;
        UInt32 when;
        Point where;
        UInt16 modifiers;
    } theMsgEvent;
    UInt32 eventRefCon;
    UInt32 messageLength;
};

typedef AppParameters *AppParametersPtr;

struct LaunchParamBlockRec {
    UInt32 reserved1;
    UInt16 reserved2;
    UInt16 launchBlockID;
    UInt32 launchEPBLength;
    UInt16 launchFileFlags;
    LaunchFlags launchControlFlags;
    FSSpecPtr launchAppSpec;
    ProcessSerialNumber launchProcessSN;
    UInt32 launchPreferredSize;
    UInt32 launchMinimumSize;
    UInt32 launchAvailableSize;
    AppParametersPtr launchAppParameters;
};

typedef LaunchParamBlockRec *LaunchPBPtr;

enum {
    extendedBlock = 19523,
};

enum {
    extendedBlockLen = sizeof(LaunchParamBlockRec) - 12,
};

enum {
    modeReserved = 16777216,
    modeControlPanel = 524288,
    modeLaunchDontSwitch = 262144,
    modeDeskAccessory = 131072,
    modeMultiLaunch = 65536,
    modeNeedSuspendResume = 16384,
    modeCanBackground = 4096,
    modeDoesActivateOnFGSwitch = 2048,
    modeOnlyBackground = 1024,
    modeGetFrontClicks = 512,
    modeGetAppDiedMsg = 256,
    mode32BitCompatible = 128,
    modeHighLevelEventAware = 64,
    modeLocalAndRemoteHLEvents = 32,
    modeStationeryAware = 16,
    modeUseTextEditServices = 8,
    modeDisplayManagerAware = 4,
};

struct ProcessInfoRec {
    UInt32 processInfoLength;
    StringPtr processName;
    ProcessSerialNumber processNumber;
    UInt32 processType;
    OSType processSignature;
    UInt32 processMode;
    Ptr processLocation;
    UInt32 processSize;
    UInt32 processFreeMem;
    ProcessSerialNumber processLauncher;
    UInt32 processLaunchDate;
    UInt32 processActiveTime;
    FSSpecPtr processAppSpec;
};

typedef ProcessInfoRec *ProcessInfoRecPtr;

struct ProcessInfoExtendedRec {
    UInt32 processInfoLength;
    StringPtr processName;
    ProcessSerialNumber processNumber;
    UInt32 processType;
    OSType processSignature;
    UInt32 processMode;
    Ptr processLocation;
    UInt32 processSize;
    UInt32 processFreeMem;
    ProcessSerialNumber processLauncher;
    UInt32 processLaunchDate;
    UInt32 processActiveTime;
    FSSpecPtr processAppSpec;
    UInt32 processTempMemTotal;
    UInt32 processPurgeableTempMemTotal;
};

typedef ProcessInfoExtendedRec *ProcessInfoExtendedRecPtr;

struct SizeResourceRec {
    UInt16 flags;
    UInt32 preferredHeapSize;
    UInt32 minimumHeapSize;
};

typedef SizeResourceRec *SizeResourceRecPtr;

typedef SizeResourceRecPtr *SizeResourceRecHandle;

typedef UInt32 ProcessApplicationTransformState;

enum {
    kProcessTransformToForegroundApplication = 1,
};

enum {
    kSetFrontProcessFrontWindowOnly = 1 << 0,
};

enum {
    kProcessDictionaryIncludeAllInformationMask = (long)0xFFFFFFFF,
};

extern OSErr LaunchApplication(LaunchPBPtr LaunchParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCurrentProcess(ProcessSerialNumber *PSN) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetFrontProcess(ProcessSerialNumber *PSN) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetNextProcess(ProcessSerialNumber *PSN) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetProcessInformation(const ProcessSerialNumber *PSN, ProcessInfoRec *info) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CFDictionaryRef ProcessInformationCopyDictionary(const ProcessSerialNumber *PSN, UInt32 infoToReturn) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr SetFrontProcess(const ProcessSerialNumber *PSN) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetFrontProcessWithOptions(const ProcessSerialNumber *inProcess, OptionBits inOptions) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr WakeUpProcess(const ProcessSerialNumber *PSN) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SameProcess(const ProcessSerialNumber *PSN1, const ProcessSerialNumber *PSN2, Boolean *result) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ExitToShell(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr KillProcess(const ProcessSerialNumber *inProcess) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetProcessBundleLocation(const ProcessSerialNumber *psn, FSRef *location) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CopyProcessName(const ProcessSerialNumber *psn, CFStringRef *name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetProcessPID(const ProcessSerialNumber *psn, pid_t *pid) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetProcessForPID(pid_t pid, ProcessSerialNumber *psn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsProcessVisible(const ProcessSerialNumber *psn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ShowHideProcess(const ProcessSerialNumber *psn, Boolean visible) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus TransformProcessType(const ProcessSerialNumber *psn, ProcessApplicationTransformState transformState) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __PROCESSES__ */
