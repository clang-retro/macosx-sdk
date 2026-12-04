/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/HIToolbar*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __HITOOLBAR__
#define __HITOOLBAR__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/HIObject.h>
#include <HIToolbox/Menus.h>
#if !defined(__has_include) || __has_include(<LaunchServices/LaunchServices.h>)
#include <LaunchServices/LaunchServices.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef HIObjectRef HIToolbarRef;

typedef HIObjectRef HIToolbarItemRef;

#define kHIToolbarClassID CFSTR("com.apple.hitoolbar")

#define kHIToolbarItemClassID CFSTR("com.apple.hitoolbaritem")

#define kHIToolbarSeparatorIdentifier CFSTR("com.apple.hitoolbox.toolbar.separator")

#define kHIToolbarSpaceIdentifier CFSTR("com.apple.hitoolbox.toolbar.space")

#define kHIToolbarFlexibleSpaceIdentifier CFSTR("com.apple.hitoolbox.toolbar.flexiblespace")

#define kHIToolbarCustomizeIdentifier CFSTR("com.apple.hitoolbox.toolbar.customize")

#define kHIToolbarPrintItemIdentifier CFSTR("com.apple.hitoolbox.toolbar.print")

#define kHIToolbarFontsItemIdentifier CFSTR("com.apple.hitoolbox.toolbar.fonts")

typedef UInt32 HIToolbarDisplayMode;

enum {
    kHIToolbarDisplayModeDefault = 0,
    kHIToolbarDisplayModeIconAndLabel = 1,
    kHIToolbarDisplayModeIconOnly = 2,
    kHIToolbarDisplayModeLabelOnly = 3,
};

typedef UInt32 HIToolbarDisplaySize;

enum {
    kHIToolbarDisplaySizeDefault = 0,
    kHIToolbarDisplaySizeNormal = 1,
    kHIToolbarDisplaySizeSmall = 2,
};

enum {
    kHIToolbarNoAttributes = 0,
    kHIToolbarAutoSavesConfig = 1 << 0,
    kHIToolbarIsConfigurable = 1 << 2,
};

enum {
    kHIToolbarItemNoAttributes = 0,
    kHIToolbarItemAllowDuplicates = 1 << 0,
    kHIToolbarItemCantBeRemoved = 1 << 1,
    kHIToolbarItemAnchoredLeft = 1 << 2,
    kHIToolbarItemIsSeparator = 1 << 3,
    kHIToolbarItemSendCmdToUserFocus = 1 << 4,
    kHIToolbarItemLabelDisabled = 1 << 5,
    kHIToolbarItemDisabled = 1 << 6,
    kHIToolbarItemSelected = 1 << 7,
};

extern OSStatus HIToolbarCreate(CFStringRef inIdentifier, OptionBits inAttributes, HIToolbarRef *outToolbar) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarGetAttributes(HIToolbarRef inToolbar, OptionBits *outAttributes) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarChangeAttributes(HIToolbarRef inToolbar, OptionBits inAttrsToSet, OptionBits inAttrsToClear) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarGetDisplayMode(HIToolbarRef inToolbar, HIToolbarDisplayMode *outDisplayMode) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarSetDisplayMode(HIToolbarRef inToolbar, HIToolbarDisplayMode inDisplayMode) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarGetDisplaySize(HIToolbarRef inToolbar, HIToolbarDisplaySize *outSize) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarSetDisplaySize(HIToolbarRef inToolbar, HIToolbarDisplaySize inSize) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarCopyIdentifier(HIToolbarRef inToolbar, CFStringRef *outIdentifier) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarSetItemsWithIdentifiers(HIToolbarRef inToolbar, CFArrayRef inArray) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIToolbarCopyItems(HIToolbarRef inToolbar, CFArrayRef *outItems) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarCreateItemWithIdentifier(HIToolbarRef inToolbar, CFStringRef inIdentifier, CFTypeRef inConfigData, HIToolbarItemRef *outItem) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarInsertItemAtIndex(HIToolbarRef inToolbar, HIToolbarItemRef inItem, CFIndex inIndex) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarAppendItem(HIToolbarRef inToolbar, HIToolbarItemRef inItem) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarRemoveItemAtIndex(HIToolbarRef inToolbar, CFIndex inIndex) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarSetDelegate(HIToolbarRef inToolbar, HIObjectRef inDelegate) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern HIObjectRef HIToolbarGetDelegate(HIToolbarRef inToolbar) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemCreate(CFStringRef inIdentifier, OptionBits inOptions, HIToolbarItemRef *outItem) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemCopyIdentifier(HIToolbarItemRef inItem, CFStringRef *outIdentifier) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemGetAttributes(HIToolbarItemRef inItem, OptionBits *outAttributes) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemChangeAttributes(HIToolbarItemRef inItem, OptionBits inAttrsToSet, OptionBits inAttrsToClear) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemSetLabel(HIToolbarItemRef inItem, CFStringRef inLabel) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemCopyLabel(HIToolbarItemRef inItem, CFStringRef *outLabel) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemSetHelpText(HIToolbarItemRef inItem, CFStringRef inShortText, CFStringRef inLongText) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemCopyHelpText(HIToolbarItemRef inItem, CFStringRef *outShortText, CFStringRef *outLongText) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemSetCommandID(HIToolbarItemRef inItem, MenuCommand inCommandID) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemGetCommandID(HIToolbarItemRef inItem, MenuCommand *outCommandID) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemSetIconRef(HIToolbarItemRef inItem, IconRef inIcon) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemSetImage(HIToolbarItemRef inItem, CGImageRef inImage) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemCopyImage(HIToolbarItemRef inItem, CGImageRef *outImage) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemSetMenu(HIToolbarItemRef inItem, MenuRef inMenu) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemCopyMenu(HIToolbarItemRef inItem, MenuRef *outMenu) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern HIToolbarRef HIToolbarItemGetToolbar(HIToolbarItemRef inItem) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIToolbarItemIsEnabled(HIToolbarItemRef inItem) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemSetEnabled(HIToolbarItemRef inItem, Boolean inEnabled) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIToolbarItemConfigDataChanged(HIToolbarItemRef inItem) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIToolbarItemChangeAttributesInWindow(HIToolbarItemRef inItem, WindowRef inWindow, OptionBits inAttrsToSet, OptionBits inAttrsToClear) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIToolbarItemGetAttributesInWindow(HIToolbarItemRef inItem, WindowRef inWindow, OptionBits *outOverriddenAttributes, OptionBits *outCombinedAttributes) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIToolbarGetSelectedItemInWindow(HIToolbarRef inToolbar, WindowRef inWindow, HIToolbarItemRef *outItem) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIToolbarItemCopyIconRef(HIToolbarItemRef inItem, IconRef *outIcon) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __HITOOLBAR__ */
