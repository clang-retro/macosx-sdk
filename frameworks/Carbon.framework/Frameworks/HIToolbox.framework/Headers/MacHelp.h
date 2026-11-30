/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/MacHelp*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __MACHELP__
#define __MACHELP__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/Controls.h>
#include <HIToolbox/Menus.h>
#include <HIToolbox/TextEdit.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct HMHelpContent HMHelpContent;
typedef struct HMHelpContentRec HMHelpContentRec;
typedef struct HMStringResType HMStringResType;
typedef struct HMMessageRecord HMMessageRecord;

typedef OSType HMContentType;

enum {
    kHMNoContent = 'none',
    kHMCFStringContent = 'cfst',
    kHMCFStringLocalizedContent = 'cfsl',
    kHMCFStringResContent = 'cfsr',
    kHMTEHandleContent = 'txth',
    kHMTextResContent = 'text',
    kHMStrResContent = 'str#',
};

typedef SInt16 HMTagDisplaySide;

enum {
    kHMDefaultSide = 0,
    kHMOutsideTopScriptAligned = 1,
    kHMOutsideLeftCenterAligned = 2,
    kHMOutsideBottomScriptAligned = 3,
    kHMOutsideRightCenterAligned = 4,
    kHMOutsideTopLeftAligned = 5,
    kHMOutsideTopRightAligned = 6,
    kHMOutsideLeftTopAligned = 7,
    kHMOutsideLeftBottomAligned = 8,
    kHMOutsideBottomLeftAligned = 9,
    kHMOutsideBottomRightAligned = 10,
    kHMOutsideRightTopAligned = 11,
    kHMOutsideRightBottomAligned = 12,
    kHMOutsideTopCenterAligned = 13,
    kHMOutsideBottomCenterAligned = 14,
    kHMInsideRightCenterAligned = 15,
    kHMInsideLeftCenterAligned = 16,
    kHMInsideBottomCenterAligned = 17,
    kHMInsideTopCenterAligned = 18,
    kHMInsideTopLeftCorner = 19,
    kHMInsideTopRightCorner = 20,
    kHMInsideBottomLeftCorner = 21,
    kHMInsideBottomRightCorner = 22,
    kHMAbsoluteCenterAligned = 23,
};

enum {
    kMacHelpVersion = 3,
};

enum {
    kHMMinimumContentIndex = 0,
    kHMMaximumContentIndex = 1,
};

struct HMStringResType {
    SInt16 hmmResID;
    SInt16 hmmIndex;
};

struct HMHelpContent {
    HMContentType contentType;
    union {
        CFStringRef tagCFString;
        Str255 tagString;
        HMStringResType tagStringRes;
        TEHandle tagTEHandle;
        SInt16 tagTextRes;
        SInt16 tagStrRes;
    } u;
};

struct HMHelpContentRec {
    SInt32 version;
    Rect absHotRect;
    HMTagDisplaySide tagSide;
    HMHelpContent content[2];
};

typedef HMHelpContentRec *HMHelpContentPtr;

typedef SInt16 HMContentRequest;

enum {
    kHMSupplyContent = 0,
    kHMDisposeContent = 1,
};

typedef SInt16 HMContentProvidedType;

enum {
    kHMContentProvided = 0,
    kHMContentNotProvided = 1,
    kHMContentNotProvidedDontPropagate = 2,
};

enum {
    kHMHideTagFade = 1 << 0,
    kHMHideTagImmediately = 1 << 1,
};

typedef OSStatus (*HMControlContentProcPtr)(ControlRef inControl, Point inGlobalMouse, HMContentRequest inRequest, HMContentProvidedType *outContentProvided, HMHelpContentPtr ioHelpContent);
typedef HMControlContentProcPtr HMControlContentUPP;
extern HMControlContentUPP NewHMControlContentUPP(HMControlContentProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeHMControlContentUPP(HMControlContentUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeHMControlContentUPP(ControlRef inControl, Point inGlobalMouse, HMContentRequest inRequest, HMContentProvidedType *outContentProvided, HMHelpContentPtr ioHelpContent, HMControlContentUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*HMWindowContentProcPtr)(WindowRef inWindow, Point inGlobalMouse, HMContentRequest inRequest, HMContentProvidedType *outContentProvided, HMHelpContentPtr ioHelpContent);
typedef HMWindowContentProcPtr HMWindowContentUPP;
extern HMWindowContentUPP NewHMWindowContentUPP(HMWindowContentProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeHMWindowContentUPP(HMWindowContentUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeHMWindowContentUPP(WindowRef inWindow, Point inGlobalMouse, HMContentRequest inRequest, HMContentProvidedType *outContentProvided, HMHelpContentPtr ioHelpContent, HMWindowContentUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*HMMenuTitleContentProcPtr)(MenuRef inMenu, HMContentRequest inRequest, HMContentProvidedType *outContentProvided, HMHelpContentPtr ioHelpContent);
typedef HMMenuTitleContentProcPtr HMMenuTitleContentUPP;
extern HMMenuTitleContentUPP NewHMMenuTitleContentUPP(HMMenuTitleContentProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeHMMenuTitleContentUPP(HMMenuTitleContentUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeHMMenuTitleContentUPP(MenuRef inMenu, HMContentRequest inRequest, HMContentProvidedType *outContentProvided, HMHelpContentPtr ioHelpContent, HMMenuTitleContentUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*HMMenuItemContentProcPtr)(const MenuTrackingData *inTrackingData, HMContentRequest inRequest, HMContentProvidedType *outContentProvided, HMHelpContentPtr ioHelpContent);
typedef HMMenuItemContentProcPtr HMMenuItemContentUPP;
extern HMMenuItemContentUPP NewHMMenuItemContentUPP(HMMenuItemContentProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeHMMenuItemContentUPP(HMMenuItemContentUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeHMMenuItemContentUPP(const MenuTrackingData *inTrackingData, HMContentRequest inRequest, HMContentProvidedType *outContentProvided, HMHelpContentPtr ioHelpContent, HMMenuItemContentUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMGetHelpMenu(MenuRef *outHelpMenu, MenuItemIndex *outFirstCustomItemIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMSetControlHelpContent(ControlRef inControl, const HMHelpContentRec *inContent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMGetControlHelpContent(ControlRef inControl, HMHelpContentRec *outContent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMSetWindowHelpContent(WindowRef inWindow, const HMHelpContentRec *inContent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMGetWindowHelpContent(WindowRef inWindow, HMHelpContentRec *outContent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMSetMenuItemHelpContent(MenuRef inMenu, MenuItemIndex inItem, const HMHelpContentRec *inContent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMGetMenuItemHelpContent(MenuRef inMenu, MenuItemIndex inItem, HMHelpContentRec *outContent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMInstallControlContentCallback(ControlRef inControl, HMControlContentUPP inContentUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMInstallWindowContentCallback(WindowRef inWindow, HMWindowContentUPP inContentUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMInstallMenuTitleContentCallback(MenuRef inMenu, HMMenuTitleContentUPP inContentUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMInstallMenuItemContentCallback(MenuRef inMenu, HMMenuItemContentUPP inContentUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMGetControlContentCallback(ControlRef inControl, HMControlContentUPP *outContentUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMGetWindowContentCallback(WindowRef inWindow, HMWindowContentUPP *outContentUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMGetMenuTitleContentCallback(MenuRef inMenu, HMMenuTitleContentUPP *outContentUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMGetMenuItemContentCallback(MenuRef inMenu, HMMenuItemContentUPP *outContentUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean HMAreHelpTagsDisplayed(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMSetHelpTagsDisplayed(Boolean inDisplayTags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMSetTagDelay(Duration inDelay) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMGetTagDelay(Duration *outDelay) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMSetMenuHelpFromBalloonRsrc(MenuRef inMenu, SInt16 inHmnuRsrcID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMSetDialogHelpFromBalloonRsrc(DialogRef inDialog, SInt16 inHdlgRsrcID, SInt16 inItemStart) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMDisplayTag(const HMHelpContentRec *inContent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HMHideTag(void) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus HMHideTagWithOptions(OptionBits inOptions) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if !__LP64__
struct HMMessageRecord {
    SInt16 hmmHelpType;
    union {
        Str255 hmmString;
        SInt16 hmmPict;
        HMStringResType hmmStringRes;
        TEHandle hmmTEHandle;
        PicHandle hmmPictHandle;
        SInt16 hmmTERes;
        SInt16 hmmSTRRes;
    } u;
};
#endif

typedef HMMessageRecord *HMMessageRecPtr;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __MACHELP__ */
