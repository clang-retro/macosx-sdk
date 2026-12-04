/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/Keyboards*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __KEYBOARDS__
#define __KEYBOARDS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef OSType PhysicalKeyboardLayoutType;

enum {
    kKeyboardJIS = 'JIS ',
    kKeyboardANSI = 'ANSI',
    kKeyboardISO = 'ISO ',
    kKeyboardUnknown = 1061109567,
};

extern PhysicalKeyboardLayoutType KBGetLayoutType(SInt16 iKeyboardType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef struct OpaqueKeyboardLayoutRef *KeyboardLayoutRef;

typedef UInt32 KeyboardLayoutPropertyTag;

enum {
    kKLKCHRData = 0,
    kKLuchrData = 1,
    kKLIdentifier = 2,
    kKLIcon = 3,
    kKLLocalizedName = 4,
    kKLName = 5,
    kKLGroupIdentifier = 6,
    kKLKind = 7,
    kKLLanguageCode = 9,
};

typedef SInt32 KeyboardLayoutKind;

enum {
    kKLKCHRuchrKind = 0,
    kKLKCHRKind = 1,
    kKLuchrKind = 2,
};

typedef SInt32 KeyboardLayoutIdentifier;

enum {
    kKLUSKeyboard = 0,
};

extern OSStatus KLGetKeyboardLayoutCount(CFIndex *oCount) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus KLGetKeyboardLayoutAtIndex(CFIndex iIndex, KeyboardLayoutRef *oKeyboardLayout) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus KLGetKeyboardLayoutWithIdentifier(SInt32 iIdentifier, KeyboardLayoutRef *oKeyboardLayout) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus KLGetKeyboardLayoutWithName(CFStringRef iName, KeyboardLayoutRef *oKeyboardLayout) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus KLGetKeyboardLayoutProperty(KeyboardLayoutRef iKeyboardLayout, KeyboardLayoutPropertyTag iPropertyTag, const void **oValue) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus KLGetCurrentKeyboardLayout(KeyboardLayoutRef *oKeyboardLayout) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus KLSetCurrentKeyboardLayout(KeyboardLayoutRef iKeyboardLayout) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020 && MAC_OS_X_VERSION_MAX_ALLOWED < 1030
extern OSStatus KLGetIndexedKeyboardLayout(CFIndex iIndex, KeyboardLayoutRef *oKeyboardLayout) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __KEYBOARDS__ */
