/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/MacApplication*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __MACAPPLICATION__
#define __MACAPPLICATION__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<HIServices/HIServices.h>)
#include <HIServices/HIServices.h>
#elif __has_include(<HIToolbox/HIServices.h>)
#include <HIToolbox/HIServices.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <HIToolbox/HIObject.h>
#include <HIToolbox/Menus.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef UInt32 SystemUIMode;

enum {
    kUIModeNormal = 0,
    kUIModeContentSuppressed = 1,
    kUIModeContentHidden = 2,
    kUIModeAllHidden = 3,
    kUIModeAllSuppressed = 4,
};

typedef OptionBits SystemUIOptions;

enum {
    kUIOptionAutoShowMenuBar = 1 << 0,
    kUIOptionDisableAppleMenu = 1 << 2,
    kUIOptionDisableProcessSwitch = 1 << 3,
    kUIOptionDisableForceQuit = 1 << 4,
    kUIOptionDisableSessionTerminate = 1 << 5,
    kUIOptionDisableHide = 1 << 6,
};

extern OSStatus SetSystemUIMode(SystemUIMode inMode, SystemUIOptions inOptions) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern void GetSystemUIMode(SystemUIMode *outMode, SystemUIOptions *outOptions) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SetApplicationDockTileImage(CGImageRef inImage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OverlayApplicationDockTileImage(CGImageRef inImage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RestoreApplicationDockTileImage(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CGContextRef BeginCGContextForApplicationDockTile(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void EndCGContextForApplicationDockTile(CGContextRef inContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CGrafPtr BeginQDContextForApplicationDockTile(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void EndQDContextForApplicationDockTile(CGrafPtr inContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetApplicationDockTileMenu(MenuRef inMenu) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern MenuRef GetApplicationDockTileMenu(void) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus CreateCGImageFromPixMaps(PixMapHandle inImage, PixMapHandle inMask, CGImageRef *outImage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TextEncoding GetApplicationTextEncoding(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ScriptCode GetApplicationScript(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HIAboutBox(CFDictionaryRef inOptions) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HISearchWindowShow(CFStringRef inSearchString, OptionBits inFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const double kHIToolboxVersionNumber AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern HIObjectRef HIApplicationGetCurrent(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

enum {
    kHIHotKeyModeAllEnabled = 0,
    kHIHotKeyModeAllDisabled = 1 << 0,
    kHIHotKeyModeAllDisabledExceptUniversalAccess = 1 << 1,
};

#define kHISymbolicHotKeyCode CFSTR("kHISymbolicHotKeyCode")

#define kHISymbolicHotKeyModifiers CFSTR("kHISymbolicHotKeyModifiers")

#define kHISymbolicHotKeyEnabled CFSTR("kHISymbolicHotKeyEnabled")

extern OSStatus CopySymbolicHotKeys(CFArrayRef *outHotKeyArray) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void * PushSymbolicHotKeyMode(OptionBits inOptions) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void PopSymbolicHotKeyMode(void *inToken) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OptionBits GetSymbolicHotKeyMode(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFStringRef CreateTypeStringWithOSType(OSType inType) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus HICreateTransformedCGImage(CGImageRef inImage, OptionBits inTransform, CGImageRef *outImage) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern WindowRef HIApplicationGetFocus(Boolean inConsideringModalFocus) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern CGContextRef HIApplicationCreateDockTileContext(HISize *outContextSize) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 && defined(CTFONT_H_)
extern void HIDictionaryWindowShow(DCSDictionaryRef dictionary, CFTypeRef textString, CFRange selectionRange, CTFontRef textFont, CGPoint textOrigin, Boolean verticalText, const CGAffineTransform *viewTransform) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __MACAPPLICATION__ */
