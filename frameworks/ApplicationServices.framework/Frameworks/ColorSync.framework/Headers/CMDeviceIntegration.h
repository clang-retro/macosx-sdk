/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/ColorSync/CMDeviceIntegration*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __CMDEVICEINTEGRATION__
#define __CMDEVICEINTEGRATION__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <ColorSync/CMTypes.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct CMDeviceScope CMDeviceScope;
typedef struct CMDeviceInfo CMDeviceInfo;
typedef struct CMDeviceProfileInfo CMDeviceProfileInfo;
typedef struct NCMDeviceProfileInfo NCMDeviceProfileInfo;
typedef struct CMDeviceProfileArray CMDeviceProfileArray;

typedef UInt32 CMDeviceState;

typedef UInt32 CMDeviceID;

typedef UInt32 CMDeviceProfileID;

typedef OSType CMDeviceClass;

enum {
    cmScannerDeviceClass = 'scnr',
    cmCameraDeviceClass = 'cmra',
    cmDisplayDeviceClass = 'mntr',
    cmPrinterDeviceClass = 'prtr',
    cmProofDeviceClass = 'pruf',
};

enum {
    cmDeviceStateDefault = 0,
    cmDeviceStateOffline = 1,
    cmDeviceStateBusy = 2,
    cmDeviceStateDeviceRsvdBits = 16711680,
};
#define cmDeviceStateForceNotify 0x80000000U
#define cmDeviceStateAppleRsvdBits 0xFF00FFFFU

enum {
    cmDefaultDeviceID = 0,
    cmDefaultProfileID = 0,
};

enum {
    cmIterateFactoryDeviceProfiles = 1,
    cmIterateCustomDeviceProfiles = 2,
    cmIterateCurrentDeviceProfiles = 3,
    cmIterateAllDeviceProfiles = 4,
    cmIterateDeviceProfilesMask = 15,
};

enum {
    cmDeviceInfoVersion1 = 65536,
    cmDeviceProfileInfoVersion1 = 65536,
    cmDeviceProfileInfoVersion2 = 131072,
};

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMDeviceScope {
    CFStringRef deviceUser;
    CFStringRef deviceHost;
};
#if __LP64__
#pragma pack(pop)
#endif

typedef CMDeviceScope CMDeviceProfileScope;

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMDeviceInfo {
    UInt32 dataVersion;
    CMDeviceClass deviceClass;
    CMDeviceID deviceID;
    CMDeviceScope deviceScope;
    CMDeviceState deviceState;
    CMDeviceProfileID defaultProfileID;
    CFDictionaryRef *deviceName;
    UInt32 profileCount;
    UInt32 reserved;
};
#if __LP64__
#pragma pack(pop)
#endif

typedef CMDeviceInfo *CMDeviceInfoPtr;

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMDeviceProfileInfo {
    UInt32 dataVersion;
    CMDeviceProfileID profileID;
    CMProfileLocation profileLoc;
    CFDictionaryRef profileName;
    UInt32 reserved;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct NCMDeviceProfileInfo {
    UInt32 dataVersion;
    CMDeviceProfileID profileID;
    CMProfileLocation profileLoc;
    CFDictionaryRef profileName;
    CMDeviceProfileScope profileScope;
    UInt32 reserved;
};
#if __LP64__
#pragma pack(pop)
#endif

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMDeviceProfileArray {
    UInt32 profileCount;
    CMDeviceProfileInfo profiles[1];
};
#if __LP64__
#pragma pack(pop)
#endif

typedef CMDeviceProfileArray *CMDeviceProfileArrayPtr;

typedef OSErr (*CMIterateDeviceInfoProcPtr)(const CMDeviceInfo *deviceInfo, void *refCon);
typedef CMIterateDeviceInfoProcPtr CMIterateDeviceInfoUPP;

typedef OSErr (*CMIterateDeviceProfileProcPtr)(const CMDeviceInfo *deviceInfo, const NCMDeviceProfileInfo *profileInfo, void *refCon);
typedef CMIterateDeviceProfileProcPtr CMIterateDeviceProfileUPP;

extern CMError CMRegisterColorDevice(CMDeviceClass deviceClass, CMDeviceID deviceID, CFDictionaryRef deviceName, const CMDeviceScope *deviceScope) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMUnregisterColorDevice(CMDeviceClass deviceClass, CMDeviceID deviceID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetDefaultDevice(CMDeviceClass deviceClass, CMDeviceID deviceID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetDefaultDevice(CMDeviceClass deviceClass, CMDeviceID *deviceID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetDeviceFactoryProfiles(CMDeviceClass deviceClass, CMDeviceID deviceID, CMDeviceProfileID defaultProfID, const CMDeviceProfileArray *deviceProfiles) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetDeviceFactoryProfiles(CMDeviceClass deviceClass, CMDeviceID deviceID, CMDeviceProfileID *defaultProfID, UInt32 *arraySize, CMDeviceProfileArray *deviceProfiles) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetDeviceProfiles(CMDeviceClass deviceClass, CMDeviceID deviceID, const CMDeviceProfileScope *profileScope, const CMDeviceProfileArray *deviceProfiles) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetDeviceProfiles(CMDeviceClass deviceClass, CMDeviceID deviceID, UInt32 *arraySize, CMDeviceProfileArray *deviceProfiles) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetDeviceDefaultProfileID(CMDeviceClass deviceClass, CMDeviceID deviceID, CMDeviceProfileID defaultProfID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetDeviceDefaultProfileID(CMDeviceClass deviceClass, CMDeviceID deviceID, CMDeviceProfileID *defaultProfID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetDeviceProfile(CMDeviceClass deviceClass, CMDeviceID deviceID, CMDeviceProfileID profileID, CMProfileLocation *deviceProfLoc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetDeviceProfile(CMDeviceClass deviceClass, CMDeviceID deviceID, const CMDeviceProfileScope *profileScope, CMDeviceProfileID profileID, const CMProfileLocation *deviceProfLoc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMSetDeviceState(CMDeviceClass deviceClass, CMDeviceID deviceID, CMDeviceState deviceState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetDeviceState(CMDeviceClass deviceClass, CMDeviceID deviceID, CMDeviceState *deviceState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMGetDeviceInfo(CMDeviceClass deviceClass, CMDeviceID deviceID, CMDeviceInfo *deviceInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMIterateColorDevices(CMIterateDeviceInfoProcPtr proc, UInt32 *seed, UInt32 *count, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CMError CMIterateDeviceProfiles(CMIterateDeviceProfileProcPtr proc, UInt32 *seed, UInt32 *count, UInt32 flags, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __CMDEVICEINTEGRATION__ */
