/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/Scrap*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __SCRAP__
#define __SCRAP__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct ScrapFlavorInfo ScrapFlavorInfo;

typedef struct OpaqueScrapRef *ScrapRef;

#define kScrapRefNone ((ScrapRef)NULL)

#define kScrapClipboardScrap CFSTR("com.apple.scrap.clipboard")

#define kScrapFindScrap CFSTR("com.apple.scrap.find")

enum {
    kScrapGetNamedScrap = 0,
    kScrapClearNamedScrap = 1 << 0,
};

typedef FourCharCode ScrapFlavorType;

enum {
    kScrapFlavorTypePicture = 'PICT',
    kScrapFlavorTypeText = 'TEXT',
    kScrapFlavorTypeTextStyle = 'styl',
    kScrapFlavorTypeMovie = 'moov',
    kScrapFlavorTypeSound = 'snd ',
    kScrapFlavorTypeUnicode = 'utxt',
    kScrapFlavorTypeUnicodeStyle = 'ustl',
};

typedef UInt32 ScrapFlavorFlags;

enum {
    kScrapFlavorMaskNone = 0,
    kScrapFlavorMaskSenderOnly = 1,
    kScrapFlavorMaskTranslated = 2,
};

struct ScrapFlavorInfo {
    ScrapFlavorType flavorType;
    ScrapFlavorFlags flavorFlags;
};

extern OSStatus GetScrapByName(CFStringRef name, OptionBits options, ScrapRef *scrap) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus GetCurrentScrap(ScrapRef *scrap) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetScrapFlavorFlags(ScrapRef scrap, ScrapFlavorType flavorType, ScrapFlavorFlags *flavorFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetScrapFlavorSize(ScrapRef scrap, ScrapFlavorType flavorType, Size *byteCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetScrapFlavorData(ScrapRef scrap, ScrapFlavorType flavorType, Size *byteCount, void *destination) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ClearCurrentScrap(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ClearScrap(ScrapRef *inOutScrap) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus PutScrapFlavor(ScrapRef scrap, ScrapFlavorType flavorType, ScrapFlavorFlags flavorFlags, Size flavorSize, const void *flavorData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*ScrapPromiseKeeperProcPtr)(ScrapRef scrap, ScrapFlavorType flavorType, void *userData);
typedef ScrapPromiseKeeperProcPtr ScrapPromiseKeeperUPP;
extern ScrapPromiseKeeperUPP NewScrapPromiseKeeperUPP(ScrapPromiseKeeperProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeScrapPromiseKeeperUPP(ScrapPromiseKeeperUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeScrapPromiseKeeperUPP(ScrapRef scrap, ScrapFlavorType flavorType, void *userData, ScrapPromiseKeeperUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetScrapPromiseKeeper(ScrapRef scrap, ScrapPromiseKeeperUPP upp, const void *userData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetScrapFlavorCount(ScrapRef scrap, UInt32 *infoCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetScrapFlavorInfoList(ScrapRef scrap, UInt32 *infoCount, ScrapFlavorInfo info[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CallInScrapPromises(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 UnloadScrap(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 LoadScrap(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __SCRAP__ */
