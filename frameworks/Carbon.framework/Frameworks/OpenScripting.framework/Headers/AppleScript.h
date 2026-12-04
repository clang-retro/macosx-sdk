/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OpenScripting/AppleScript*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __APPLESCRIPT__
#define __APPLESCRIPT__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<AE/AE.h>)
#include <AE/AE.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <HIToolbox/TextEdit.h>
#include <OpenScripting/OSA.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


enum {
    typeAppleScript = 'ascr',
    kAppleScriptSubtype = typeAppleScript,
    typeASStorage = typeAppleScript,
};

enum {
    kASSelectInit = 4097,
    kASSelectSetSourceStyles = 4098,
    kASSelectGetSourceStyles = 4099,
    kASSelectGetSourceStyleNames = 4100,
};

enum {
    kASHasOpenHandler = 'hsod',
};

enum {
    kASDefaultMinStackSize = 4 * 1024,
    kASDefaultPreferredStackSize = 16 * 1024,
    kASDefaultMaxStackSize = 16 * 1024,
    kASDefaultMinHeapSize = 4 * 1024,
    kASDefaultPreferredHeapSize = 16 * 1024,
    kASDefaultMaxHeapSize = 32L * 1024 * 1024,
};

enum {
    kASSourceStyleUncompiledText = 0,
    kASSourceStyleNormalText = 1,
    kASSourceStyleLanguageKeyword = 2,
    kASSourceStyleApplicationKeyword = 3,
    kASSourceStyleComment = 4,
    kASSourceStyleLiteral = 5,
    kASSourceStyleUserSymbol = 6,
    kASSourceStyleObjectSpecifier = 7,
    kASNumberOfSourceStyles = 8,
};

extern OSAError ASInit(ComponentInstance scriptingComponent, SInt32 modeFlags, long minStackSize, long preferredStackSize, long maxStackSize, long minHeapSize, long preferredHeapSize, long maxHeapSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError ASSetSourceStyles(ComponentInstance scriptingComponent, STHandle sourceStyles) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError ASGetSourceStyles(ComponentInstance scriptingComponent, STHandle *resultingSourceStyles) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError ASGetSourceStyleNames(ComponentInstance scriptingComponent, SInt32 modeFlags, AEDescList *resultingSourceStyleNamesList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSAError ASCopySourceAttributes(ComponentInstance scriptingComponent, CFArrayRef *resultingAttributes) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSAError ASSetSourceAttributes(ComponentInstance scriptingComponent, CFArrayRef attributes) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __APPLESCRIPT__ */
