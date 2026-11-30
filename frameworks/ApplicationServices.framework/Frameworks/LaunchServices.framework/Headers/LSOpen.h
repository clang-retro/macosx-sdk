/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/LaunchServices/LSOpen*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __LSOPEN__
#define __LSOPEN__

#if defined(__has_include) && __has_include(<CarbonCore/CarbonCore.h>)
#include <CarbonCore/CarbonCore.h>
#else
#include <CoreServices/CoreServices.h>
#endif
#include <AvailabilityMacros.h>
#include <AE/AppleEvents.h>
#include <LaunchServices/LSInfo.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct LSLaunchFSRefSpec LSLaunchFSRefSpec;
typedef struct LSLaunchURLSpec LSLaunchURLSpec;
typedef struct LSApplicationParameters LSApplicationParameters;

typedef OptionBits LSLaunchFlags;

enum {
    kLSLaunchDefaults = 1,
    kLSLaunchAndPrint = 2,
    kLSLaunchReserved2 = 4,
    kLSLaunchReserved3 = 8,
    kLSLaunchReserved4 = 16,
    kLSLaunchReserved5 = 32,
    kLSLaunchAndDisplayErrors = 64,
    kLSLaunchInhibitBGOnly = 128,
    kLSLaunchDontAddToRecents = 256,
    kLSLaunchDontSwitch = 512,
    kLSLaunchNoParams = 2048,
    kLSLaunchAsync = 65536,
    kLSLaunchStartClassic = 131072,
    kLSLaunchInClassic = 262144,
    kLSLaunchNewInstance = 524288,
    kLSLaunchAndHide = 1048576,
    kLSLaunchAndHideOthers = 2097152,
    kLSLaunchHasUntrustedContents = 4194304,
};

struct LSLaunchFSRefSpec {
    const FSRef *appRef;
#if __LP64__
    ItemCount numDocs;
#else
    UInt32 numDocs;
#endif
    const FSRef *itemRefs;
    const AEDesc *passThruParams;
    LSLaunchFlags launchFlags;
    void *asyncRefCon;
};

struct LSLaunchURLSpec {
    CFURLRef appURL;
    CFArrayRef itemURLs;
    const AEDesc *passThruParams;
    LSLaunchFlags launchFlags;
    void *asyncRefCon;
};

struct LSApplicationParameters {
    CFIndex version;
    LSLaunchFlags flags;
    const FSRef *application;
    void *asyncLaunchRefCon;
    CFDictionaryRef environment;
    CFArrayRef argv;
    AppleEvent *initialEvent;
};

extern OSStatus LSOpenFSRef(const FSRef *inRef, FSRef *outLaunchedRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LSOpenCFURLRef(CFURLRef inURL, CFURLRef *outLaunchedURL) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LSOpenFromRefSpec(const LSLaunchFSRefSpec *inLaunchSpec, FSRef *outLaunchedRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LSOpenFromURLSpec(const LSLaunchURLSpec *inLaunchSpec, CFURLRef *outLaunchedURL) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus LSOpenApplication(const LSApplicationParameters *appParams, ProcessSerialNumber *outPSN) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus LSOpenItemsWithRole(const FSRef *inItems, CFIndex inItemCount, LSRolesMask inRole, const AEKeyDesc *inAEParam, const LSApplicationParameters *inAppParams, ProcessSerialNumber *outPSNs, CFIndex inMaxPSNCount) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus LSOpenURLsWithRole(CFArrayRef inURLs, LSRolesMask inRole, const AEKeyDesc *inAEParam, const LSApplicationParameters *inAppParams, ProcessSerialNumber *outPSNs, CFIndex inMaxPSNCount) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __LSOPEN__ */
