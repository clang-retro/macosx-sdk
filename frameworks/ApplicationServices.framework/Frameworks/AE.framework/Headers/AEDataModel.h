/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/AE/AEDataModel*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __AEDATAMODEL__
#define __AEDATAMODEL__

#if defined(__has_include) && __has_include(<CarbonCore/CarbonCore.h>)
#include <CarbonCore/CarbonCore.h>
#else
#include <CoreServices/CoreServices.h>
#endif
#include <AvailabilityMacros.h>
#include <AE/AppleEvents.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


enum {
    typeSMInt = typeSInt16,
    typeShortInteger = typeSInt16,
    typeInteger = typeSInt32,
    typeLongInteger = typeSInt32,
    typeMagnitude = typeUInt32,
    typeComp = typeSInt64,
    typeSMFloat = typeIEEE32BitFloatingPoint,
    typeShortFloat = typeIEEE32BitFloatingPoint,
    typeFloat = typeIEEE64BitFloatingPoint,
    typeLongFloat = typeIEEE64BitFloatingPoint,
    typeExtended = 'exte',
};

enum {
    typeEventRecord = 'evrc',
    typeAppParameters = 'appa',
    typeProperty = 'prop',
    typeFSRef = 'fsrf',
    typeFileURL = 'furl',
    typeKeyword = 'keyw',
    typeQDRectangle = 'qdrt',
    typeFixed = 'fixd',
    typeApplicationURL = 'aprl',
    typeSessionID = 'ssid',
    typeTargetID = 'targ',
    typeDispatcherID = 'dspt',
    typeKernelProcessID = 'kpid',
    typeMachPort = 'port',
    typeApplicationBundleID = 'bund',
};

enum {
    keyAcceptTimeoutAttr = 'actm',
    keyReplyRequestedAttr = 'repq',
};

enum {
    kAEDescListFactorNone = 0,
    kAEDescListFactorType = 4,
    kAEDescListFactorTypeAndSize = 8,
};

extern void AEInitializeDesc(AEDesc *desc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean AECheckIsRecord(const AEDesc *theDesc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEReplaceDescData(DescType typeCode, const void *dataPtr, Size dataSize, AEDesc *theAEDesc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Size AEGetDescDataSize(const AEDesc *theAEDesc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AEGetDescData(const AEDesc *theAEDesc, void *dataPtr, Size maximumSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEGetDescDataRange(const AEDesc *dataDesc, void *buffer, Size offset, Size length) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef void (*AEDisposeExternalProcPtr)(const void *dataPtr, Size dataLength, long refcon);
typedef AEDisposeExternalProcPtr AEDisposeExternalUPP;
extern AEDisposeExternalUPP NewAEDisposeExternalUPP(AEDisposeExternalProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void DisposeAEDisposeExternalUPP(AEDisposeExternalUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void InvokeAEDisposeExternalUPP(const void *dataPtr, Size dataLength, long refcon, AEDisposeExternalUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus AECreateDescFromExternalPtr(OSType descriptorType, const void *dataPtr, Size dataLength, AEDisposeExternalUPP disposeCallback, long disposeRefcon, AEDesc *theDesc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Size AESizeOfFlattenedDesc(const AEDesc *theAEDesc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEFlattenDesc(const AEDesc *theAEDesc, Ptr buffer, Size bufferSize, Size *actualSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AEUnflattenDesc(Ptr buffer, AEDesc *result) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt16 AEReturnID;

typedef SInt32 AETransactionID;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __AEDATAMODEL__ */
