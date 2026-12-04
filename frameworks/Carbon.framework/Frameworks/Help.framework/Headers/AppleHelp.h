/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/Help/AppleHelp*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __APPLEHELP__
#define __APPLEHELP__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


enum {
    kAHInternalErr = -10790,
    kAHInternetConfigPrefErr = -10791,
};

typedef SInt16 AHTOCType;

enum {
    kAHInternalHelpTOC = 0,
    kAHApplicationHelpTOC = 1,
};

extern OSStatus AHSearch(CFStringRef bookname, CFStringRef query) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AHGotoMainTOC(AHTOCType toctype) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AHGotoPage(CFStringRef bookname, CFStringRef path, CFStringRef anchor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AHLookupAnchor(CFStringRef bookname, CFStringRef anchor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AHRegisterHelpBook(const FSRef *appBundleRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern OSStatus AHRegisterHelpBookWithURL(const CFURLRef applicationURL) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __APPLEHELP__ */
