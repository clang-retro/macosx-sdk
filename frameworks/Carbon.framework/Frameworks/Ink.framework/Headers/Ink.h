/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/Ink/Ink*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __INK__
#define __INK__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<HIServices/HIServices.h>)
#include <HIServices/HIServices.h>
#elif __has_include(<HIToolbox/HIServices.h>)
#include <HIToolbox/HIServices.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <HIToolbox/CarbonEvents.h>
#include <HIToolbox/Menus.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct InkPoint InkPoint;

typedef struct OpaqueInkTextRef *InkTextRef;

typedef struct OpaqueInkStrokeRef *InkStrokeRef;

struct InkPoint {
    HIPoint point;
    TabletPointRec tabletPointData;
    UInt32 keyModifiers;
};

typedef UInt32 InkUserWritingModeType;

enum {
    kInkWriteNowhere = 0,
    kInkWriteAnywhere = 1,
    kInkWriteInInkAwareAppsOnly = 2,
};

typedef UInt32 InkApplicationWritingModeType;

enum {
    kInkWriteNowhereInApp = 0,
    kInkWriteAnywhereInApp = 1,
};

typedef UInt32 InkRecognitionType;

enum {
    kInkRecognitionNone = 0,
    kInkRecognitionCharacter = 1,
    kInkRecognitionGesture = 2,
    kInkRecognitionDefault = 3,
};

typedef UInt32 InkSourceType;

enum {
    kInkSourceUser = 1,
    kInkSourceApplication = 2,
};

typedef UInt32 InkTerminationType;

enum {
    kInkTerminationNone = 0,
    kInkTerminationTimeOut = 1,
    kInkTerminationOutOfProximity = 2,
    kInkTerminationRecognizerHorizontalBreak = 4,
    kInkTerminationRecognizerVerticalBreak = 8,
    kInkTerminationStroke = 16,
};
#define kInkTerminationAll 0xFFFFFFFFU

typedef UInt32 InkDrawingModeType;

enum {
    kInkDrawNothing = 0,
    kInkDrawInkOnly = 1,
    kInkDrawInkAndWritingGuides = 2,
};

typedef UInt32 InkTextDrawFlagsType;

enum {
    kInkTextDrawDefault = 0,
    kInkTextDrawIgnorePressure = 1,
    kInkTextDrawHonorContext = 2,
};

enum {
    kEventClassInk = 'ink ',
};

enum {
    kEventInkPoint = 10,
    kEventInkGesture = 11,
    kEventInkText = 12,
};

enum {
    kEventParamInkTextRef = 'iwrd',
    kEventParamInkKeyboardShortcut = 'ikbd',
    kEventParamInkGestureKind = 'gknd',
    kEventParamInkGestureBounds = 'gbnd',
    kEventParamInkGestureHotspot = 'ghot',
};

extern InkUserWritingModeType InkUserWritingMode(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void InkSetApplicationWritingMode(InkApplicationWritingModeType iWriteWhere) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void InkSetApplicationRecognitionMode(InkRecognitionType iRecognitionType) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void InkSetPhraseTerminationMode(InkSourceType iSource, InkTerminationType iAllowedTerminationTypes) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void InkTerminateCurrentPhrase(InkSourceType iSource) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void InkSetDrawingMode(InkDrawingModeType iDrawingMode) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void InkAddStrokeToCurrentPhrase(InkSourceType iSource, InkStrokeRef iStrokeRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean InkIsPhraseInProgress(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFTypeID InkTextGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFTypeID InkStrokeGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFStringRef InkTextCreateCFString(InkTextRef iTextRef, CFIndex iAlternateIndex) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFIndex InkTextAlternatesCount(InkTextRef iTextRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern ItemCount InkTextInsertAlternatesInMenu(InkTextRef iTextRef, MenuRef iMenuRef, MenuItemIndex iAfterItem) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFIndex InkTextGetStrokeCount(InkTextRef iTextRef) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern InkStrokeRef InkTextGetStroke(InkTextRef iTextRef, CFIndex iStrokeIndex) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern HIRect InkTextBounds(InkTextRef iTextRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void InkTextDraw(InkTextRef iTextRef, CGContextRef iContext, const CGRect *iBounds, InkTextDrawFlagsType iFlags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern InkTextRef InkTextCopy(InkTextRef iTextRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFIndex InkTextFlatten(InkTextRef iTextRef, CFMutableDataRef ioDataRef, CFIndex iIndex) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern InkTextRef InkTextCreateFromCFData(CFDataRef iFlattenedInkText, CFIndex iIndex) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern UInt32 InkTextKeyModifiers(InkTextRef iTextRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CFIndex InkStrokeGetPointCount(InkStrokeRef iStrokeRef) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern InkPoint * InkStrokeGetPoints(InkStrokeRef iStrokeRef, InkPoint *oPointBuffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __INK__ */
