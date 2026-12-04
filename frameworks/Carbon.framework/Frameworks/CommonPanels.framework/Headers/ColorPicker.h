/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CommonPanels/ColorPicker*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __COLORPICKER__
#define __COLORPICKER__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<ColorSync/ColorSync.h>)
#include <ColorSync/ColorSync.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <HIToolbox/Events.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct PMColor PMColor;
typedef struct NPMColor NPMColor;
typedef struct PickerMenuItemInfo PickerMenuItemInfo;
typedef struct ColorPickerInfo ColorPickerInfo;
typedef struct NColorPickerInfo NColorPickerInfo;
typedef struct CalibratorInfo CalibratorInfo;

enum {
    kMaximumSmallFract = 65535,
};

extern SmallFract Fix2SmallFract(Fixed f) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed SmallFract2Fix(SmallFract s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CMY2RGB(const CMYColor *cColor, RGBColor *rColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RGB2CMY(const RGBColor *rColor, CMYColor *cColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HSL2RGB(const HSLColor *hColor, RGBColor *rColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RGB2HSL(const RGBColor *rColor, HSLColor *hColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HSV2RGB(const HSVColor *hColor, RGBColor *rColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RGB2HSV(const RGBColor *rColor, HSVColor *hColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean GetColor(Point where, ConstStr255Param prompt, const RGBColor *inColor, RGBColor *outColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt16 DialogPlacementSpec;

enum {
    kAtSpecifiedOrigin = 0,
    kDeepestColorScreen = 1,
    kCenterOnMainScreen = 2,
};

enum {
    kColorPickerDialogIsMoveable = 1,
    kColorPickerDialogIsModal = 2,
    kColorPickerCanModifyPalette = 4,
    kColorPickerCanAnimatePalette = 8,
    kColorPickerAppIsColorSyncAware = 16,
    kColorPickerInSystemDialog = 32,
    kColorPickerInApplicationDialog = 64,
    kColorPickerInPickerDialog = 128,
    kColorPickerDetachedFromChoices = 256,
    kColorPickerCallColorProcLive = 512,
};

struct PMColor {
    Handle profile;
    CMColor color;
};

typedef PMColor *PMColorPtr;

struct NPMColor {
    CMProfileRef profile;
    CMColor color;
};

typedef NPMColor *NPMColorPtr;

struct PickerMenuItemInfo {
    short editMenuID;
    short cutItem;
    short copyItem;
    short pasteItem;
    short clearItem;
    short undoItem;
};

typedef Boolean (*UserEventProcPtr)(EventRecord *event);
typedef UserEventProcPtr UserEventUPP;
extern UserEventUPP NewUserEventUPP(UserEventProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeUserEventUPP(UserEventUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeUserEventUPP(EventRecord *event, UserEventUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*ColorChangedProcPtr)(long userData, PMColor *newColor);
typedef ColorChangedProcPtr ColorChangedUPP;
extern ColorChangedUPP NewColorChangedUPP(ColorChangedProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeColorChangedUPP(ColorChangedUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeColorChangedUPP(long userData, PMColor *newColor, ColorChangedUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*NColorChangedProcPtr)(long userData, NPMColor *newColor);
typedef NColorChangedProcPtr NColorChangedUPP;
extern NColorChangedUPP NewNColorChangedUPP(NColorChangedProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeNColorChangedUPP(NColorChangedUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeNColorChangedUPP(long userData, NPMColor *newColor, NColorChangedUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct ColorPickerInfo {
    PMColor theColor;
    Handle dstProfile;
    UInt32 flags;
    DialogPlacementSpec placeWhere;
    Point dialogOrigin;
    OSType pickerType;
    UserEventUPP eventProc;
    ColorChangedUPP colorProc;
    UInt32 colorProcData;
    Str255 prompt;
    PickerMenuItemInfo mInfo;
    Boolean newColorChosen;
    SInt8 filler;
};

struct NColorPickerInfo {
    NPMColor theColor;
    CMProfileRef dstProfile;
    UInt32 flags;
    DialogPlacementSpec placeWhere;
    Point dialogOrigin;
    OSType pickerType;
    UserEventUPP eventProc;
    NColorChangedUPP colorProc;
    UInt32 colorProcData;
    Str255 prompt;
    PickerMenuItemInfo mInfo;
    Boolean newColorChosen;
    UInt8 reserved;
};

extern OSErr PickColor(ColorPickerInfo *theColorInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NPickColor(NColorPickerInfo *theColorInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*CalibrateEventProcPtr)(EventRecord *event);
typedef CalibrateEventProcPtr CalibrateEventUPP;
extern CalibrateEventUPP NewCalibrateEventUPP(CalibrateEventProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeCalibrateEventUPP(CalibrateEventUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeCalibrateEventUPP(EventRecord *event, CalibrateEventUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct CalibratorInfo {
    UInt32 dataSize;
    CMDisplayIDType displayID;
    UInt32 profileLocationSize;
    CMProfileLocation *profileLocationPtr;
    CalibrateEventUPP eventProc;
    Boolean isGood;
};

typedef Boolean (*CanCalibrateProcPtr)(CMDisplayIDType displayID, Str255 errMessage);
typedef CanCalibrateProcPtr CanCalibrateUPP;
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1030
extern CanCalibrateUPP NewCanCalibrateUPP(CanCalibrateProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeCanCalibrateUPP(CanCalibrateUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeCanCalibrateUPP(CMDisplayIDType displayID, Str255 errMessage, CanCalibrateUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

typedef OSErr (*CalibrateProcPtr)(CalibratorInfo *theInfo);
typedef CalibrateProcPtr CalibrateUPP;
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1030
extern CalibrateUPP NewCalibrateUPP(CalibrateProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeCalibrateUPP(CalibrateUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeCalibrateUPP(CalibratorInfo *theInfo, CalibrateUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

enum {
    kCalibratorNamePrefix = 'cali',
};

extern OSErr CMCalibrateDisplay(CalibratorInfo *theInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __COLORPICKER__ */
