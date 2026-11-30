/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/Controls*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __CONTROLS__
#define __CONTROLS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<HIServices/HIServices.h>)
#include <HIServices/HIServices.h>
#elif __has_include(<HIToolbox/HIServices.h>)
#include <HIToolbox/HIServices.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <HIToolbox/Drag.h>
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

typedef struct ControlKind ControlKind;
typedef struct ControlBackgroundRec ControlBackgroundRec;
typedef struct ControlDefSpec ControlDefSpec;
typedef struct CtlCTab CtlCTab;
typedef struct ControlFontStyleRec ControlFontStyleRec;
typedef union ControlButtonContentUnion ControlButtonContentUnion;
typedef struct ControlButtonContentInfo ControlButtonContentInfo;
typedef struct ControlEditTextSelectionRec ControlEditTextSelectionRec;
typedef struct ControlID ControlID;

typedef UInt16 ControlSize;

enum {
    kControlSizeNormal = 0,
    kControlSizeSmall = 1,
    kControlSizeLarge = 2,
    kControlSizeMini = 3,
    kControlSizeAuto = 65535,
};

struct ControlKind {
    OSType signature;
    OSType kind;
};

enum {
    kControlKindSignatureApple = 'appl',
};

struct ControlBackgroundRec {
    SInt16 depth;
    Boolean colorDevice;
};

typedef ControlBackgroundRec *ControlBackgroundPtr;

typedef UInt32 ControlDefType;

enum {
    kControlDefProcPtr = 0,
    kControlDefObjectClass = 1,
};

typedef struct OpaqueControlRef *ControlRef;

typedef ControlRef ControlHandle;

typedef SInt32 (*ControlDefProcPtr)(SInt16 varCode, ControlHandle theControl, SInt16 message, SInt32 param);
typedef ControlDefProcPtr ControlDefUPP;
extern ControlDefUPP NewControlDefUPP(ControlDefProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeControlDefUPP(ControlDefUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern SInt32 InvokeControlDefUPP(SInt16 varCode, ControlHandle theControl, SInt16 message, SInt32 param, ControlDefUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct ControlDefSpec {
    ControlDefType defType;
    union {
        ControlDefUPP defProc;
        void *classRef;
    } u;
};

typedef OSStatus (*ControlCNTLToCollectionProcPtr)(const Rect *bounds, SInt16 value, Boolean visible, SInt16 max, SInt16 min, SInt16 procID, SInt32 refCon, ConstStr255Param title, Collection collection);
typedef ControlCNTLToCollectionProcPtr ControlCNTLToCollectionUPP;
extern ControlCNTLToCollectionUPP NewControlCNTLToCollectionUPP(ControlCNTLToCollectionProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeControlCNTLToCollectionUPP(ControlCNTLToCollectionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeControlCNTLToCollectionUPP(const Rect *bounds, SInt16 value, Boolean visible, SInt16 max, SInt16 min, SInt16 procID, SInt32 refCon, ConstStr255Param title, Collection collection, ControlCNTLToCollectionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*ControlEditTextValidationProcPtr)(ControlRef control);
typedef ControlEditTextValidationProcPtr ControlEditTextValidationUPP;
extern ControlEditTextValidationUPP NewControlEditTextValidationUPP(ControlEditTextValidationProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeControlEditTextValidationUPP(ControlEditTextValidationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeControlEditTextValidationUPP(ControlRef control, ControlEditTextValidationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*ControlUserPaneBackgroundProcPtr)(ControlRef control, ControlBackgroundPtr info);
typedef ControlUserPaneBackgroundProcPtr ControlUserPaneBackgroundUPP;
extern ControlUserPaneBackgroundUPP NewControlUserPaneBackgroundUPP(ControlUserPaneBackgroundProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeControlUserPaneBackgroundUPP(ControlUserPaneBackgroundUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeControlUserPaneBackgroundUPP(ControlRef control, ControlBackgroundPtr info, ControlUserPaneBackgroundUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateCustomControl(WindowRef owningWindow, const Rect *contBounds, const ControlDefSpec *def, Collection initData, ControlRef *outControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RegisterControlDefinition(SInt16 inCDEFResID, const ControlDefSpec *inControlDef, ControlCNTLToCollectionUPP inConversionProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsControlHilited(ControlRef control) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt16 GetControlHilite(ControlRef control) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus EnableControl(ControlRef inControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DisableControl(ControlRef inControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsControlEnabled(ControlRef inControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetControlTitleWithCFString(ControlRef inControl, CFStringRef inString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CopyControlTitleAsCFString(ControlRef inControl, CFStringRef *outString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Rect * GetControlBounds(ControlRef control, Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetControlBounds(ControlRef control, const Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowRef GetControlOwner(ControlRef control) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle GetControlDataHandle(ControlRef control) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetControlDataHandle(ControlRef control, Handle dataHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetControlCommandID(ControlRef inControl, UInt32 *outCommandID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetControlCommandID(ControlRef inControl, UInt32 inCommandID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetControlKind(ControlRef inControl, ControlKind *outControlKind) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetControlPropertyAttributes(ControlRef control, OSType propertyCreator, OSType propertyTag, UInt32 *attributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ChangeControlPropertyAttributes(ControlRef control, OSType propertyCreator, OSType propertyTag, UInt32 attributesToSet, UInt32 attributesToClear) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern MenuRef GetControlPopupMenuHandle(ControlRef control) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetControlPopupMenuHandle(ControlRef control, MenuRef popupMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short GetControlPopupMenuID(ControlRef control) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetControlPopupMenuID(ControlRef control, short menuID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    pushButProc = 0,
    checkBoxProc = 1,
    radioButProc = 2,
    useWFont = 8,
    scrollBarProc = 16,
};

enum {
    inButton = 10,
    inCheckBox = 11,
    inUpButton = 20,
    inDownButton = 21,
    inPageUp = 22,
    inPageDown = 23,
    inThumb = 129,
};

enum {
    popupFixedWidth = 1 << 0,
    popupUseAddResMenu = 1 << 2,
    popupUseWFont = 1 << 3,
};

enum {
    popupTitleBold = 1 << 8,
    popupTitleItalic = 1 << 9,
    popupTitleUnderline = 1 << 10,
    popupTitleOutline = 1 << 11,
    popupTitleShadow = 1 << 12,
    popupTitleCondense = 1 << 13,
    popupTitleExtend = 1 << 14,
    popupTitleNoStyle = 1 << 15,
};

enum {
    popupTitleLeftJust = 0,
    popupTitleCenterJust = 1,
    popupTitleRightJust = 255,
};

enum {
    drawCntl = 0,
    testCntl = 1,
    calcCRgns = 2,
    initCntl = 3,
    dispCntl = 4,
    posCntl = 5,
    thumbCntl = 6,
    dragCntl = 7,
    autoTrack = 8,
};

enum {
    calcCntlRgn = 10,
    calcThumbRgn = 11,
};

enum {
    cFrameColor = 0,
    cBodyColor = 1,
    cTextColor = 2,
    cThumbColor = 3,
};

enum {
    cArrowsColorLight = 5,
    cArrowsColorDark = 6,
    cThumbLight = 7,
    cThumbDark = 8,
    cHiliteLight = 9,
    cHiliteDark = 10,
    cTitleBarLight = 11,
    cTitleBarDark = 12,
    cTingeLight = 13,
    cTingeDark = 14,
};

typedef void (*ControlActionProcPtr)(ControlHandle, SInt16);
typedef ControlActionProcPtr ControlActionUPP;
extern ControlActionUPP NewControlActionUPP(ControlActionProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeControlActionUPP(ControlActionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeControlActionUPP(ControlHandle, SInt16, ControlActionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct CtlCTab {
    SInt32 ccSeed;
    SInt16 ccReserved;
    SInt16 ctSize;
    ColorSpec ctTable[4];
};

typedef CtlCTab *CCTabPtr;

typedef CCTabPtr *CCTabHandle;

extern void SetControlTitle(ControlHandle c, ConstStringPtr t) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetControlTitle(ControlHandle c, StringPtr t) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HideControl(ControlHandle c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ShowControl(ControlHandle c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HiliteControl(ControlHandle c, SInt16 state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DrawControls(WindowPtr w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void Draw1Control(ControlHandle c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void UpdateControls(WindowPtr wp, RgnHandle rh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ControlHandle NewControl(WindowPtr wst, const Rect *r, ConstStringPtr title, Boolean vis, SInt16 value, SInt16 min, SInt16 max, SInt16 procid, SInt32 rc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ControlHandle GetNewControl(SInt16 cid, WindowPtr wst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeControl(ControlHandle c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void KillControls(WindowPtr w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetControlReference(ControlHandle c, SInt32 data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetControlReference(ControlHandle c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetControlAction(ControlHandle c, ControlActionUPP a) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ControlActionUPP GetControlAction(ControlHandle c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetControlVariant(ControlHandle c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 FindControl(Point p, WindowPtr w, ControlHandle *cp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 TrackControl(ControlHandle c, Point p, ControlActionUPP a) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 TestControl(ControlHandle c, Point p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetControlValue(ControlHandle c, SInt16 v) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetControlValue(ControlHandle c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetControlMinimum(ControlHandle c, SInt16 v) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetControlMinimum(ControlHandle c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetControlMaximum(ControlHandle c, SInt16 v) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetControlMaximum(ControlHandle c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MoveControl(ControlHandle c, SInt16 h, SInt16 v) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DragControl(ControlHandle c, Point p, const Rect *limit, const Rect *slop, SInt16 axis) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SizeControl(ControlHandle c, SInt16 width, SInt16 height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    gestaltControlMgrAttr = 'cntl',
    gestaltControlMgrPresent = 1,
    gestaltControlMgrPresentBit = 0,
};

typedef SInt16 ControlPartCode;

typedef SInt16 ControlFocusPart;

typedef SInt16 ControlContentType;

typedef SInt16 ControlButtonGraphicAlignment;

typedef SInt16 ControlButtonTextAlignment;

typedef SInt16 ControlButtonTextPlacement;

typedef SInt16 ControlVariant;

typedef UInt16 EventModifiers;

typedef UInt32 ClickActivationResult;

enum {
    kControlBevelButtonSmallBevelProc = 32,
    kControlBevelButtonNormalBevelProc = 33,
    kControlBevelButtonLargeBevelProc = 34,
    kControlSliderProc = 48,
    kControlTriangleProc = 64,
    kControlTriangleLeftFacingProc = 65,
    kControlTriangleAutoToggleProc = 66,
    kControlTriangleLeftFacingAutoToggleProc = 67,
    kControlProgressBarProc = 80,
    kControlLittleArrowsProc = 96,
    kControlChasingArrowsProc = 112,
    kControlTabLargeProc = 128,
    kControlTabSmallProc = 129,
    kControlTabLargeNorthProc = 128,
    kControlTabSmallNorthProc = 129,
    kControlTabLargeSouthProc = 130,
    kControlTabSmallSouthProc = 131,
    kControlTabLargeEastProc = 132,
    kControlTabSmallEastProc = 133,
    kControlTabLargeWestProc = 134,
    kControlTabSmallWestProc = 135,
    kControlSeparatorLineProc = 144,
    kControlGroupBoxTextTitleProc = 160,
    kControlGroupBoxCheckBoxProc = 161,
    kControlGroupBoxPopupButtonProc = 162,
    kControlGroupBoxSecondaryTextTitleProc = 164,
    kControlGroupBoxSecondaryCheckBoxProc = 165,
    kControlGroupBoxSecondaryPopupButtonProc = 166,
    kControlImageWellProc = 176,
    kControlPopupArrowEastProc = 192,
    kControlPopupArrowWestProc = 193,
    kControlPopupArrowNorthProc = 194,
    kControlPopupArrowSouthProc = 195,
    kControlPopupArrowSmallEastProc = 196,
    kControlPopupArrowSmallWestProc = 197,
    kControlPopupArrowSmallNorthProc = 198,
    kControlPopupArrowSmallSouthProc = 199,
    kControlPlacardProc = 224,
    kControlClockTimeProc = 240,
    kControlClockTimeSecondsProc = 241,
    kControlClockDateProc = 242,
    kControlClockMonthYearProc = 243,
    kControlUserPaneProc = 256,
    kControlEditTextProc = 272,
    kControlEditTextPasswordProc = 274,
    kControlEditTextInlineInputProc = 276,
    kControlStaticTextProc = 288,
    kControlPictureProc = 304,
    kControlPictureNoTrackProc = 305,
    kControlIconProc = 320,
    kControlIconNoTrackProc = 321,
    kControlIconSuiteProc = 322,
    kControlIconSuiteNoTrackProc = 323,
    kControlWindowHeaderProc = 336,
    kControlWindowListViewHeaderProc = 337,
    kControlListBoxProc = 352,
    kControlListBoxAutoSizeProc = 353,
    kControlPushButtonProc = 368,
    kControlCheckBoxProc = 369,
    kControlRadioButtonProc = 370,
    kControlCheckBoxAutoToggleProc = 371,
    kControlRadioButtonAutoToggleProc = 372,
    kControlPushButLeftIconProc = 374,
    kControlPushButRightIconProc = 375,
    kControlScrollBarProc = 384,
    kControlScrollBarLiveProc = 386,
    kControlPopupButtonProc = 400,
    kControlRadioGroupProc = 416,
    kControlScrollTextBoxProc = 432,
    kControlScrollTextBoxAutoScrollProc = 433,
    kControlSliderLiveFeedback = 1,
    kControlSliderHasTickMarks = 2,
    kControlSliderReverseDirection = 4,
    kControlSliderNonDirectional = 8,
    kControlBevelButtonSmallBevel = 0,
    kControlBevelButtonNormalBevel = 1,
    kControlBevelButtonLargeBevel = 2,
    kControlBehaviorPushbutton = 0,
    kControlBehaviorToggles = 256,
    kControlBehaviorSticky = 512,
    kControlBehaviorSingleValueMenu = 0,
    kControlBehaviorMultiValueMenu = 16384,
    kControlBehaviorOffsetContents = 32768,
    kControlBevelButtonMenuOnRight = 1,
};

enum {
    kControlNoPart = 0,
    kControlIndicatorPart = 129,
    kControlDisabledPart = 254,
    kControlInactivePart = 255,
    kControlEntireControl = 0,
    kControlStructureMetaPart = -1,
    kControlContentMetaPart = -2,
    kControlFocusNoPart = 0,
    kControlFocusNextPart = -1,
    kControlFocusPrevPart = -2,
    kControlLabelPart = 1,
    kControlMenuPart = 2,
    kControlTrianglePart = 4,
    kControlEditTextPart = 5,
    kControlPicturePart = 6,
    kControlIconPart = 7,
    kControlClockPart = 8,
    kControlButtonPart = 10,
    kControlCheckBoxPart = 11,
    kControlRadioButtonPart = 12,
    kControlUpButtonPart = 20,
    kControlDownButtonPart = 21,
    kControlPageUpPart = 22,
    kControlPageDownPart = 23,
    kControlListBoxPart = 24,
    kControlListBoxDoubleClickPart = 25,
    kControlImageWellPart = 26,
    kControlRadioGroupPart = 27,
};

enum {
    kControlSupportsGhosting = 1,
    kControlSupportsEmbedding = 2,
    kControlSupportsFocus = 4,
    kControlWantsIdle = 8,
    kControlWantsActivate = 16,
    kControlHandlesTracking = 32,
    kControlSupportsDataAccess = 64,
    kControlHasSpecialBackground = 128,
    kControlGetsFocusOnClick = 256,
    kControlSupportsCalcBestRect = 512,
    kControlSupportsLiveFeedback = 1024,
    kControlHasRadioBehavior = 2048,
};

enum {
    kControlMsgDrawGhost = 13,
    kControlMsgCalcBestRect = 14,
    kControlMsgHandleTracking = 15,
    kControlMsgFocus = 16,
    kControlMsgKeyDown = 17,
    kControlMsgIdle = 18,
    kControlMsgGetFeatures = 19,
    kControlMsgSetData = 20,
    kControlMsgGetData = 21,
    kControlMsgActivate = 22,
    kControlMsgSetUpBackground = 23,
    kControlMsgCalcValueFromPos = 26,
    kControlMsgTestNewMsgSupport = 27,
    kControlMsgSubValueChanged = 25,
    kControlMsgSubControlAdded = 28,
    kControlMsgSubControlRemoved = 29,
};

enum {
    kControlUseFontMask = 1,
    kControlUseFaceMask = 2,
    kControlUseSizeMask = 4,
    kControlUseForeColorMask = 8,
    kControlUseBackColorMask = 16,
    kControlUseModeMask = 32,
    kControlUseJustMask = 64,
    kControlUseAllMask = 255,
    kControlAddFontSizeMask = 256,
    kControlAddToMetaFontMask = 512,
};

struct ControlFontStyleRec {
    SInt16 flags;
    SInt16 font;
    SInt16 size;
    SInt16 style;
    SInt16 mode;
    SInt16 just;
    RGBColor foreColor;
    RGBColor backColor;
};

typedef ControlFontStyleRec *ControlFontStylePtr;

enum {
    kControlContentTextOnly = 0,
    kControlNoContent = 0,
    kControlContentIconSuiteRes = 1,
    kControlContentCIconRes = 2,
    kControlContentPictRes = 3,
    kControlContentICONRes = 4,
    kControlContentIconSuiteHandle = 129,
    kControlContentCIconHandle = 130,
    kControlContentPictHandle = 131,
    kControlContentIconRef = 132,
    kControlContentICON = 133,
};

union ControlButtonContentUnion {
    SInt16 resID;
    CIconHandle cIconHandle;
    Handle iconSuite;
    Handle iconRef;
    PicHandle picture;
    Handle ICONHandle;
};

struct ControlButtonContentInfo {
    ControlContentType contentType;
    ControlButtonContentUnion u;
};

typedef ControlButtonContentInfo *ControlButtonContentInfoPtr;

typedef ControlButtonContentInfo ControlImageContentInfo;

typedef ControlButtonContentInfo *ControlImageContentInfoPtr;

enum {
    kControlBevelButtonAlignSysDirection = -1,
    kControlBevelButtonAlignCenter = 0,
    kControlBevelButtonAlignLeft = 1,
    kControlBevelButtonAlignRight = 2,
    kControlBevelButtonAlignTop = 3,
    kControlBevelButtonAlignBottom = 4,
    kControlBevelButtonAlignTopLeft = 5,
    kControlBevelButtonAlignBottomLeft = 6,
    kControlBevelButtonAlignTopRight = 7,
    kControlBevelButtonAlignBottomRight = 8,
    kControlBevelButtonAlignTextSysDirection = 0,
    kControlBevelButtonAlignTextCenter = 1,
    kControlBevelButtonAlignTextFlushRight = -1,
    kControlBevelButtonAlignTextFlushLeft = -2,
    kControlBevelButtonPlaceSysDirection = -1,
    kControlBevelButtonPlaceNormally = 0,
    kControlBevelButtonPlaceToRightOfGraphic = 1,
    kControlBevelButtonPlaceToLeftOfGraphic = 2,
    kControlBevelButtonPlaceBelowGraphic = 3,
    kControlBevelButtonPlaceAboveGraphic = 4,
};

enum {
    kControlFontStyleTag = 'font',
    kControlKeyFilterTag = 'fltr',
    kControlBevelButtonContentTag = 'cont',
    kControlBevelButtonTransformTag = 'tran',
    kControlBevelButtonTextAlignTag = 'tali',
    kControlBevelButtonTextOffsetTag = 'toff',
    kControlBevelButtonGraphicAlignTag = 'gali',
    kControlBevelButtonGraphicOffsetTag = 'goff',
    kControlBevelButtonTextPlaceTag = 'tplc',
    kControlBevelButtonMenuValueTag = 'mval',
    kControlBevelButtonMenuHandleTag = 'mhnd',
    kControlBevelButtonCenterPopupGlyphTag = 'pglc',
    kControlTriangleLastValueTag = 'last',
    kControlProgressBarIndeterminateTag = 'inde',
    kControlTabContentRectTag = 'rect',
    kControlTabEnabledFlagTag = 'enab',
    kControlTabFontStyleTag = 'font',
    kControlGroupBoxMenuHandleTag = 'mhan',
    kControlGroupBoxFontStyleTag = 'font',
    kControlImageWellContentTag = 'cont',
    kControlImageWellTransformTag = 'tran',
    kControlClockLongDateTag = 'date',
    kControlClockFontStyleTag = 'font',
    kControlUserItemDrawProcTag = 'uidp',
    kControlUserPaneDrawProcTag = 'draw',
    kControlUserPaneHitTestProcTag = 'hitt',
    kControlUserPaneTrackingProcTag = 'trak',
    kControlUserPaneIdleProcTag = 'idle',
    kControlUserPaneKeyDownProcTag = 'keyd',
    kControlUserPaneActivateProcTag = 'acti',
    kControlUserPaneFocusProcTag = 'foci',
    kControlUserPaneBackgroundProcTag = 'back',
    kControlEditTextStyleTag = 'font',
    kControlEditTextTextTag = 'text',
    kControlEditTextTEHandleTag = 'than',
    kControlEditTextKeyFilterTag = 'fltr',
    kControlEditTextSelectionTag = 'sele',
    kControlEditTextPasswordTag = 'pass',
    kControlEditTextLockedTag = 'lock',
    kControlStaticTextStyleTag = 'font',
    kControlStaticTextTextTag = 'text',
    kControlStaticTextTextHeightTag = 'thei',
    kControlPictureHandleTag = 'pich',
    kControlIconTransformTag = 'trfm',
    kControlIconAlignmentTag = 'algn',
    kControlIconSuiteTag = 'icsu',
    kControlListBoxListHandleTag = 'lhan',
    kControlListBoxKeyFilterTag = 'fltr',
    kControlListBoxFontStyleTag = 'font',
    kControlPushButtonDefaultTag = 'dflt',
    kControlPushButtonCancelTag = 'cncl',
    kControlPopupButtonMenuHandleTag = 'mhan',
    kControlPopupButtonMenuIDTag = 'mnid',
    kControlScrollTextBoxDelayBeforeAutoScrollTag = 'stdl',
    kControlScrollTextBoxDelayBetweenAutoScrollTag = 'scdl',
    kControlScrollTextBoxAutoScrollAmountTag = 'samt',
    kControlScrollTextBoxContentsTag = 'tres',
};

struct ControlEditTextSelectionRec {
    SInt16 selStart;
    SInt16 selEnd;
};

typedef OSStatus (*ControlColorProcPtr)(ControlRef inControl, SInt16 inMessage, SInt16 inDrawDepth, Boolean inDrawInColor);
typedef ControlColorProcPtr ControlColorUPP;
extern ControlColorUPP NewControlColorUPP(ControlColorProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeControlColorUPP(ControlColorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeControlColorUPP(ControlRef inControl, SInt16 inMessage, SInt16 inDrawDepth, Boolean inDrawInColor, ControlColorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt16 (*ControlKeyFilterProcPtr)(ControlRef theControl, SInt16 *keyCode, SInt16 *charCode, SInt16 *modifiers);
typedef ControlKeyFilterProcPtr ControlKeyFilterUPP;
extern ControlKeyFilterUPP NewControlKeyFilterUPP(ControlKeyFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeControlKeyFilterUPP(ControlKeyFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern SInt16 InvokeControlKeyFilterUPP(ControlRef theControl, SInt16 *keyCode, SInt16 *charCode, SInt16 *modifiers, ControlKeyFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*ControlUserPaneDrawProcPtr)(ControlRef control, SInt16 part);
typedef ControlUserPaneDrawProcPtr ControlUserPaneDrawUPP;
extern ControlUserPaneDrawUPP NewControlUserPaneDrawUPP(ControlUserPaneDrawProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeControlUserPaneDrawUPP(ControlUserPaneDrawUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeControlUserPaneDrawUPP(ControlRef control, SInt16 part, ControlUserPaneDrawUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ControlPartCode (*ControlUserPaneHitTestProcPtr)(ControlRef control, Point where);
typedef ControlUserPaneHitTestProcPtr ControlUserPaneHitTestUPP;
extern ControlUserPaneHitTestUPP NewControlUserPaneHitTestUPP(ControlUserPaneHitTestProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeControlUserPaneHitTestUPP(ControlUserPaneHitTestUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ControlPartCode InvokeControlUserPaneHitTestUPP(ControlRef control, Point where, ControlUserPaneHitTestUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ControlPartCode (*ControlUserPaneTrackingProcPtr)(ControlRef control, Point startPt, ControlActionUPP actionProc);
typedef ControlUserPaneTrackingProcPtr ControlUserPaneTrackingUPP;
extern ControlUserPaneTrackingUPP NewControlUserPaneTrackingUPP(ControlUserPaneTrackingProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeControlUserPaneTrackingUPP(ControlUserPaneTrackingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ControlPartCode InvokeControlUserPaneTrackingUPP(ControlRef control, Point startPt, ControlActionUPP actionProc, ControlUserPaneTrackingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*ControlUserPaneIdleProcPtr)(ControlRef control);
typedef ControlUserPaneIdleProcPtr ControlUserPaneIdleUPP;
extern ControlUserPaneIdleUPP NewControlUserPaneIdleUPP(ControlUserPaneIdleProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeControlUserPaneIdleUPP(ControlUserPaneIdleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeControlUserPaneIdleUPP(ControlRef control, ControlUserPaneIdleUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ControlPartCode (*ControlUserPaneKeyDownProcPtr)(ControlRef control, SInt16 keyCode, SInt16 charCode, SInt16 modifiers);
typedef ControlUserPaneKeyDownProcPtr ControlUserPaneKeyDownUPP;
extern ControlUserPaneKeyDownUPP NewControlUserPaneKeyDownUPP(ControlUserPaneKeyDownProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeControlUserPaneKeyDownUPP(ControlUserPaneKeyDownUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ControlPartCode InvokeControlUserPaneKeyDownUPP(ControlRef control, SInt16 keyCode, SInt16 charCode, SInt16 modifiers, ControlUserPaneKeyDownUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*ControlUserPaneActivateProcPtr)(ControlRef control, Boolean activating);
typedef ControlUserPaneActivateProcPtr ControlUserPaneActivateUPP;
extern ControlUserPaneActivateUPP NewControlUserPaneActivateUPP(ControlUserPaneActivateProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeControlUserPaneActivateUPP(ControlUserPaneActivateUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeControlUserPaneActivateUPP(ControlRef control, Boolean activating, ControlUserPaneActivateUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ControlPartCode (*ControlUserPaneFocusProcPtr)(ControlRef control, ControlFocusPart action);
typedef ControlUserPaneFocusProcPtr ControlUserPaneFocusUPP;
extern ControlUserPaneFocusUPP NewControlUserPaneFocusUPP(ControlUserPaneFocusProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeControlUserPaneFocusUPP(ControlUserPaneFocusUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ControlPartCode InvokeControlUserPaneFocusUPP(ControlRef control, ControlFocusPart action, ControlUserPaneFocusUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct ControlID {
    OSType signature;
    SInt32 id;
};

extern OSErr CreateRootControl(WindowRef inWindow, ControlRef *outControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetRootControl(WindowRef inWindow, ControlRef *outControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr EmbedControl(ControlRef inControl, ControlRef inContainer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AutoEmbedControl(ControlRef inControl, WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsControlActive(ControlRef inControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsControlVisible(ControlRef inControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ActivateControl(ControlRef inControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DeactivateControl(ControlRef inControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ControlRef FindControlUnderMouse(Point inWhere, WindowRef inWindow, SInt16 *outPart) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ControlPartCode HandleControlClick(ControlRef inControl, Point inWhere, EventModifiers inModifiers, ControlActionUPP inAction) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 HandleControlKey(ControlRef inControl, SInt16 inKeyCode, SInt16 inCharCode, EventModifiers inModifiers) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void IdleControls(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetKeyboardFocus(WindowRef inWindow, ControlRef *outControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetKeyboardFocus(WindowRef inWindow, ControlRef inControl, ControlFocusPart inPart) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AdvanceKeyboardFocus(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ReverseKeyboardFocus(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetControlFeatures(ControlRef inControl, UInt32 *outFeatures) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetControlData(ControlRef inControl, ControlPartCode inPart, ResType inTagName, Size inSize, Ptr inData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetControlData(ControlRef inControl, ControlPartCode inPart, ResType inTagName, Size inBufferSize, Ptr inBuffer, Size *outActualSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetControlDataSize(ControlRef inControl, ControlPartCode inPart, ResType inTagName, Size *outMaxSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetSuperControl(ControlRef inControl, ControlRef *outParent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CountSubControls(ControlRef inControl, UInt16 *outNumChildren) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIndexedSubControl(ControlRef inControl, UInt16 inIndex, ControlRef *outSubControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DrawControlInCurrentPort(ControlRef inControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ClearKeyboardFocus(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetControlSupervisor(ControlRef inControl, ControlRef inBoss) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetBestControlRect(ControlRef inControl, Rect *outRect, SInt16 *outBaseLineOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetControlFontStyle(ControlRef inControl, const ControlFontStyleRec *inStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetUpControlBackground(ControlRef inControl, SInt16 inDepth, Boolean inIsColorDevice) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetControlVisibility(ControlRef inControl, Boolean inIsVisible, Boolean inDoDraw) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 SendControlMessage(ControlRef inControl, SInt16 inMessage, void *inParam) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DumpControlHierarchy(WindowRef inWindow, const FSSpec *inDumpFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetControl32BitValue(ControlRef theControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetControl32BitValue(ControlRef theControl, SInt32 newValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetControl32BitMaximum(ControlRef theControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetControl32BitMaximum(ControlRef theControl, SInt32 newMaximum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetControl32BitMinimum(ControlRef theControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetControl32BitMinimum(ControlRef theControl, SInt32 newMinimum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetControlViewSize(ControlRef theControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetControlViewSize(ControlRef theControl, SInt32 newViewSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsValidControlHandle(ControlRef theControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetControlID(ControlRef inControl, const ControlID *inID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetControlID(ControlRef inControl, ControlID *outID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetControlByID(WindowRef inWindow, const ControlID *inID, ControlRef *outControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetUpControlTextColor(ControlRef inControl, SInt16 inDepth, Boolean inIsColorDevice) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetControlRegion(ControlRef inControl, ControlPartCode inPart, RgnHandle outRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetControlColorProc(ControlRef inControl, ControlColorUPP inProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetControlProperty(ControlRef control, OSType propertyCreator, OSType propertyTag, UInt32 bufferSize, UInt32 *actualSize, void *propertyBuffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetControlPropertySize(ControlRef control, OSType propertyCreator, OSType propertyTag, UInt32 *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetControlProperty(ControlRef control, OSType propertyCreator, OSType propertyTag, UInt32 propertySize, void *propertyData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RemoveControlProperty(ControlRef control, OSType propertyCreator, OSType propertyTag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetControlClickActivation(ControlRef inControl, Point inWhere, EventModifiers inModifiers, ClickActivationResult *outResult) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HandleControlContextualMenuClick(ControlRef inControl, Point inWhere, Boolean *menuDisplayed) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HandleControlSetCursor(ControlRef control, Point localPoint, EventModifiers modifiers, Boolean *cursorWasSet) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HandleControlDragTracking(ControlRef inControl, DragTrackingMessage inMessage, DragReference inDrag, Boolean *outLikesDrag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HandleControlDragReceive(ControlRef inControl, DragReference inDrag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetControlDragTrackingEnabled(ControlRef theControl, Boolean tracks) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus IsControlDragTrackingEnabled(ControlRef theControl, Boolean *tracks) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetAutomaticControlDragTrackingEnabledForWindow(WindowRef theWindow, Boolean tracks) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus IsAutomaticControlDragTrackingEnabledForWindow(WindowRef theWindow, Boolean *tracks) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetBevelButtonMenuValue(ControlRef inButton, SInt16 *outValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetBevelButtonMenuValue(ControlRef inButton, SInt16 inValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetBevelButtonMenuHandle(ControlRef inButton, MenuHandle *outHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetBevelButtonContentInfo(ControlRef inButton, ControlButtonContentInfoPtr outContent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetBevelButtonContentInfo(ControlRef inButton, ControlButtonContentInfoPtr inContent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetBevelButtonTransform(ControlRef inButton, IconTransformType transform) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetBevelButtonGraphicAlignment(ControlRef inButton, ControlButtonGraphicAlignment inAlign, SInt16 inHOffset, SInt16 inVOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetBevelButtonTextAlignment(ControlRef inButton, ControlButtonTextAlignment inAlign, SInt16 inHOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetBevelButtonTextPlacement(ControlRef inButton, ControlButtonTextPlacement inWhere) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetImageWellContentInfo(ControlRef inButton, ControlButtonContentInfoPtr outContent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetImageWellContentInfo(ControlRef inButton, ControlButtonContentInfoPtr inContent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetImageWellTransform(ControlRef inButton, IconTransformType inTransform) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetTabContentRect(ControlRef inTabControl, Rect *outContentRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetTabEnabled(ControlRef inTabControl, SInt16 inTabToHilite, Boolean inEnabled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDisclosureTriangleLastValue(ControlRef inTabControl, SInt16 inValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __CONTROLS__ */
