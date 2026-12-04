/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CommonPanels/FontPanel*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __FONTPANEL__
#define __FONTPANEL__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<ATS/ATS.h>)
#include <ATS/ATS.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <HIToolbox/HIObject.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct FontSelectionQDStyle FontSelectionQDStyle;

enum {
    kHICommandShowHideFontPanel = 'shfp',
};

enum {
    kEventClassFont = 'font',
};

enum {
    kEventFontPanelClosed = 1,
    kEventFontSelection = 2,
};

enum {
    kEventParamATSUFontID = 'auid',
    kEventParamATSUFontSize = 'ausz',
    kEventParamFMFontFamily = 'fmfm',
    kEventParamFMFontStyle = 'fmst',
    kEventParamFMFontSize = 'fmsz',
    kEventParamFontColor = 'fclr',
    kEventParamDictionary = 'dict',
};

enum {
    fontPanelShowErr = -8880,
    fontPanelSelectionStyleErr = -8881,
    fontPanelFontSelectionQDStyleVersionErr = -8882,
};

enum {
    kFontSelectionATSUIType = 'astl',
    kFontSelectionQDType = 'qstl',
};

enum {
    kFontSelectionQDStyleVersionZero = 0,
};

struct FontSelectionQDStyle {
    UInt32 version;
    FMFontFamilyInstance instance;
    FMFontSize size;
    Boolean hasColor;
    UInt8 reserved;
    RGBColor color;
};

typedef FontSelectionQDStyle *FontSelectionQDStylePtr;

extern Boolean FPIsFontPanelVisible(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FPShowHideFontPanel(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SetFontInfoForSelection(OSType iStyleType, UInt32 iNumStyles, void *iStyles, HIObjectRef iFPEventTarget) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern const CFStringRef kFontPanelATSUFontIDKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kFontPanelVariationAxesKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kFontPanelVariationValuesKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kFontPanelFeatureTypesKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kFontPanelFeatureSelectorsKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kFontPanelAttributesKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kFontPanelAttributeTagsKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kFontPanelAttributeSizesKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kFontPanelAttributeValuesKey AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef struct OpaqueFCFontDescriptorRef *FCFontDescriptorRef;

extern const CFStringRef kFCFontFamilyAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kFCFontNameAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kFCFontFaceAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kFCFontSizeAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kFCFontVisibleNameAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern const CFStringRef kFCFontCGColorAttribute AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFArrayRef FCCopyCollectionNames(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFArrayRef FCCopyFontDescriptorsInCollection(CFStringRef iCollection) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus FCAddCollection(CFStringRef iCollection, UInt32 iCollectionOptions) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus FCRemoveCollection(CFStringRef iCollection) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus FCAddFontDescriptorToCollection(FCFontDescriptorRef iDescriptor, CFStringRef iCollection) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus FCRemoveFontDescriptorFromCollection(FCFontDescriptorRef iDescriptor, CFStringRef iCollection) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern FCFontDescriptorRef FCFontDescriptorCreateWithFontAttributes(CFDictionaryRef iAttributes) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern FCFontDescriptorRef FCFontDescriptorCreateWithName(CFStringRef iFontName, float iSize) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern const CFStringRef kFontPanelMouseTrackingState AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern const CFStringRef kFontPanelBackgroundColorAttributeName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __FONTPANEL__ */
