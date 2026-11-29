/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/Appearance*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __APPEARANCE__
#define __APPEARANCE__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/Controls.h>
#include <HIToolbox/MacWindows.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct ScrollBarTrackInfo ScrollBarTrackInfo;
typedef struct SliderTrackInfo SliderTrackInfo;
typedef struct ProgressTrackInfo ProgressTrackInfo;
typedef union ThemeTrackInfo ThemeTrackInfo;
typedef struct ThemeTrackDrawInfo ThemeTrackDrawInfo;
typedef struct ThemeWindowMetrics ThemeWindowMetrics;
typedef struct ThemeButtonDrawInfo ThemeButtonDrawInfo;

typedef UInt32 ThemeMetric;

enum {
    kThemeMetricScrollBarWidth = 0,
    kThemeMetricSmallScrollBarWidth = 1,
    kThemeMetricCheckBoxHeight = 2,
    kThemeMetricRadioButtonHeight = 3,
    kThemeMetricEditTextWhitespace = 4,
    kThemeMetricEditTextFrameOutset = 5,
    kThemeMetricListBoxFrameOutset = 6,
    kThemeMetricFocusRectOutset = 7,
    kThemeMetricImageWellThickness = 8,
    kThemeMetricScrollBarOverlap = 9,
    kThemeMetricLargeTabHeight = 10,
    kThemeMetricLargeTabCapsWidth = 11,
    kThemeMetricTabFrameOverlap = 12,
    kThemeMetricTabIndentOrStyle = 13,
    kThemeMetricTabOverlap = 14,
    kThemeMetricSmallTabHeight = 15,
    kThemeMetricSmallTabCapsWidth = 16,
    kThemeMetricDisclosureButtonHeight = 17,
    kThemeMetricRoundButtonSize = 18,
    kThemeMetricPushButtonHeight = 19,
    kThemeMetricListHeaderHeight = 20,
};

extern OSStatus GetThemeMetric(ThemeMetric inMetric, SInt32 *outMetric) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CopyThemeIdentifier(CFStringRef *outIdentifier) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

typedef UInt32 ThemeDrawState;

typedef UInt16 ThemeFontID;

extern OSStatus DrawThemeTextBox(CFStringRef inString, ThemeFontID inFontID, ThemeDrawState inState, Boolean inWrapToWidth, const Rect *inBoundingBox, SInt16 inJust, void *inContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TruncateThemeText(CFMutableStringRef inString, ThemeFontID inFontID, ThemeDrawState inState, SInt16 inPixelWidthLimit, TruncCode inTruncWhere, Boolean *outTruncated) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeTextDimensions(CFStringRef inString, ThemeFontID inFontID, ThemeDrawState inState, Boolean inWrapToWidth, Point *ioBounds, SInt16 *outBaseline) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeTextShadowOutset(ThemeFontID inFontID, ThemeDrawState inState, Rect *outOutset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeText(CFStringRef inString, ThemeFontID inFontID, ThemeDrawState inState, Boolean inWrapToWidth, const Rect *inBoundingBox, SInt16 inJust, void *inContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    gestaltAppearanceAttr = 'appr',
    gestaltAppearanceExists = 0,
    gestaltAppearanceCompatMode = 1,
    gestaltAppearanceVersion = 'apvr',
};

enum {
    appearanceBadBrushIndexErr = -30560,
    appearanceProcessRegisteredErr = -30561,
    appearanceProcessNotRegisteredErr = -30562,
    appearanceBadTextColorIndexErr = -30563,
    appearanceThemeHasNoAccents = -30564,
    appearanceBadCursorIndexErr = -30565,
};

typedef SInt16 ThemeBrush;

typedef SInt16 ThemeTextColor;

typedef UInt16 ThemeTabStyle;

typedef UInt16 ThemeTabDirection;

typedef UInt16 ThemeTrackKind;

typedef UInt8 ThemeTrackEnableState;

typedef UInt8 ThemeTrackPressState;

typedef UInt8 ThemeThumbDirection;

typedef UInt16 ThemeTrackAttributes;

typedef UInt32 ThemeWindowAttributes;

typedef UInt16 ThemeWindowType;

typedef UInt16 ThemeTitleBarWidget;

typedef UInt16 ThemeArrowOrientation;

typedef UInt16 ThemePopupArrowSize;

typedef UInt16 ThemeGrowDirection;

typedef UInt16 ThemeButtonKind;

typedef UInt16 ThemeButtonValue;

typedef UInt16 ThemeButtonAdornment;

typedef UInt16 ThemeMenuBarState;

typedef UInt16 ThemeMenuState;

typedef UInt16 ThemeMenuType;

typedef UInt16 ThemeMenuItemType;

typedef UInt32 ThemeBackgroundKind;

typedef UInt32 ThemeCursor;

typedef UInt16 ThemeCheckBoxStyle;

typedef UInt16 ThemeScrollBarArrowStyle;

typedef UInt16 ThemeScrollBarThumbStyle;

typedef OSType ThemeSoundKind;

typedef OSType ThemeDragSoundKind;

typedef SInt16 AppearancePartCode;

typedef struct OpaqueThemeDrawingState *ThemeDrawingState;

enum {
    kThemeBrushDialogBackgroundActive = 1,
    kThemeBrushDialogBackgroundInactive = 2,
    kThemeBrushAlertBackgroundActive = 3,
    kThemeBrushAlertBackgroundInactive = 4,
    kThemeBrushModelessDialogBackgroundActive = 5,
    kThemeBrushModelessDialogBackgroundInactive = 6,
    kThemeBrushUtilityWindowBackgroundActive = 7,
    kThemeBrushUtilityWindowBackgroundInactive = 8,
    kThemeBrushListViewSortColumnBackground = 9,
    kThemeBrushListViewBackground = 10,
    kThemeBrushIconLabelBackground = 11,
    kThemeBrushListViewSeparator = 12,
    kThemeBrushChasingArrows = 13,
    kThemeBrushDragHilite = 14,
    kThemeBrushDocumentWindowBackground = 15,
    kThemeBrushFinderWindowBackground = 16,
    kThemeBrushScrollBarDelimiterActive = 17,
    kThemeBrushScrollBarDelimiterInactive = 18,
    kThemeBrushFocusHighlight = 19,
    kThemeBrushPopupArrowActive = 20,
    kThemeBrushPopupArrowPressed = 21,
    kThemeBrushPopupArrowInactive = 22,
    kThemeBrushAppleGuideCoachmark = 23,
    kThemeBrushIconLabelBackgroundSelected = 24,
    kThemeBrushStaticAreaFill = 25,
    kThemeBrushActiveAreaFill = 26,
    kThemeBrushButtonFrameActive = 27,
    kThemeBrushButtonFrameInactive = 28,
    kThemeBrushButtonFaceActive = 29,
    kThemeBrushButtonFaceInactive = 30,
    kThemeBrushButtonFacePressed = 31,
    kThemeBrushButtonActiveDarkShadow = 32,
    kThemeBrushButtonActiveDarkHighlight = 33,
    kThemeBrushButtonActiveLightShadow = 34,
    kThemeBrushButtonActiveLightHighlight = 35,
    kThemeBrushButtonInactiveDarkShadow = 36,
    kThemeBrushButtonInactiveDarkHighlight = 37,
    kThemeBrushButtonInactiveLightShadow = 38,
    kThemeBrushButtonInactiveLightHighlight = 39,
    kThemeBrushButtonPressedDarkShadow = 40,
    kThemeBrushButtonPressedDarkHighlight = 41,
    kThemeBrushButtonPressedLightShadow = 42,
    kThemeBrushButtonPressedLightHighlight = 43,
    kThemeBrushBevelActiveLight = 44,
    kThemeBrushBevelActiveDark = 45,
    kThemeBrushBevelInactiveLight = 46,
    kThemeBrushBevelInactiveDark = 47,
    kThemeBrushNotificationWindowBackground = 48,
    kThemeBrushMovableModalBackground = 49,
    kThemeBrushBlack = -1,
    kThemeBrushWhite = -2,
};

enum {
    kThemeTextColorDialogActive = 1,
    kThemeTextColorDialogInactive = 2,
    kThemeTextColorAlertActive = 3,
    kThemeTextColorAlertInactive = 4,
    kThemeTextColorModelessDialogActive = 5,
    kThemeTextColorModelessDialogInactive = 6,
    kThemeTextColorWindowHeaderActive = 7,
    kThemeTextColorWindowHeaderInactive = 8,
    kThemeTextColorPlacardActive = 9,
    kThemeTextColorPlacardInactive = 10,
    kThemeTextColorPlacardPressed = 11,
    kThemeTextColorPushButtonActive = 12,
    kThemeTextColorPushButtonInactive = 13,
    kThemeTextColorPushButtonPressed = 14,
    kThemeTextColorBevelButtonActive = 15,
    kThemeTextColorBevelButtonInactive = 16,
    kThemeTextColorBevelButtonPressed = 17,
    kThemeTextColorPopupButtonActive = 18,
    kThemeTextColorPopupButtonInactive = 19,
    kThemeTextColorPopupButtonPressed = 20,
    kThemeTextColorIconLabel = 21,
    kThemeTextColorListView = 22,
    kThemeTextColorDocumentWindowTitleActive = 23,
    kThemeTextColorDocumentWindowTitleInactive = 24,
    kThemeTextColorMovableModalWindowTitleActive = 25,
    kThemeTextColorMovableModalWindowTitleInactive = 26,
    kThemeTextColorUtilityWindowTitleActive = 27,
    kThemeTextColorUtilityWindowTitleInactive = 28,
    kThemeTextColorPopupWindowTitleActive = 29,
    kThemeTextColorPopupWindowTitleInactive = 30,
    kThemeTextColorRootMenuActive = 31,
    kThemeTextColorRootMenuSelected = 32,
    kThemeTextColorRootMenuDisabled = 33,
    kThemeTextColorMenuItemActive = 34,
    kThemeTextColorMenuItemSelected = 35,
    kThemeTextColorMenuItemDisabled = 36,
    kThemeTextColorPopupLabelActive = 37,
    kThemeTextColorPopupLabelInactive = 38,
    kThemeTextColorTabFrontActive = 39,
    kThemeTextColorTabNonFrontActive = 40,
    kThemeTextColorTabNonFrontPressed = 41,
    kThemeTextColorTabFrontInactive = 42,
    kThemeTextColorTabNonFrontInactive = 43,
    kThemeTextColorIconLabelSelected = 44,
    kThemeTextColorBevelButtonStickyActive = 45,
    kThemeTextColorBevelButtonStickyInactive = 46,
    kThemeTextColorNotification = 47,
    kThemeTextColorBlack = -1,
    kThemeTextColorWhite = -2,
};

enum {
    kThemeStateInactive = 0,
    kThemeStateActive = 1,
    kThemeStatePressed = 2,
    kThemeStateRollover = 6,
    kThemeStateUnavailable = 7,
    kThemeStateUnavailableInactive = 8,
    kThemeStateDisabled = 0,
    kThemeStatePressedUp = 2,
    kThemeStatePressedDown = 3,
};

enum {
    kThemeSystemFont = 0,
    kThemeSmallSystemFont = 1,
    kThemeSmallEmphasizedSystemFont = 2,
    kThemeViewsFont = 3,
    kThemeEmphasizedSystemFont = 4,
    kThemeApplicationFont = 5,
    kThemeLabelFont = 6,
    kThemeMenuTitleFont = 100,
    kThemeMenuItemFont = 101,
    kThemeMenuItemMarkFont = 102,
    kThemeMenuItemCmdKeyFont = 103,
    kThemeWindowTitleFont = 104,
    kThemePushButtonFont = 105,
    kThemeUtilityWindowTitleFont = 106,
    kThemeAlertHeaderFont = 107,
    kThemeCurrentPortFont = 200,
};

enum {
    kThemeTabNonFront = 0,
    kThemeTabNonFrontPressed = 1,
    kThemeTabNonFrontInactive = 2,
    kThemeTabFront = 3,
    kThemeTabFrontInactive = 4,
    kThemeTabNonFrontUnavailable = 5,
    kThemeTabFrontUnavailable = 6,
    kThemeTabNorth = 0,
    kThemeTabSouth = 1,
    kThemeTabEast = 2,
    kThemeTabWest = 3,
    kThemeSmallTabHeight = 16,
    kThemeLargeTabHeight = 21,
    kThemeTabPaneOverlap = 3,
    kThemeSmallTabHeightMax = 19,
    kThemeLargeTabHeightMax = 24,
};

enum {
    kThemeMediumScrollBar = 0,
    kThemeSmallScrollBar = 1,
    kThemeMediumSlider = 2,
    kThemeMediumProgressBar = 3,
    kThemeMediumIndeterminateBar = 4,
    kThemeRelevanceBar = 5,
    kThemeSmallSlider = 6,
    kThemeLargeProgressBar = 7,
    kThemeLargeIndeterminateBar = 8,
    kThemeTrackActive = 0,
    kThemeTrackDisabled = 1,
    kThemeTrackNothingToScroll = 2,
    kThemeTrackInactive = 3,
    kThemeLeftOutsideArrowPressed = 1,
    kThemeLeftInsideArrowPressed = 2,
    kThemeLeftTrackPressed = 4,
    kThemeThumbPressed = 8,
    kThemeRightTrackPressed = 16,
    kThemeRightInsideArrowPressed = 32,
    kThemeRightOutsideArrowPressed = 64,
    kThemeTopOutsideArrowPressed = 1,
    kThemeTopInsideArrowPressed = 2,
    kThemeTopTrackPressed = 4,
    kThemeBottomTrackPressed = 16,
    kThemeBottomInsideArrowPressed = 32,
    kThemeBottomOutsideArrowPressed = 64,
    kThemeThumbPlain = 0,
    kThemeThumbUpward = 1,
    kThemeThumbDownward = 2,
    kThemeTrackHorizontal = 1,
    kThemeTrackRightToLeft = 2,
    kThemeTrackShowThumb = 4,
    kThemeTrackThumbRgnIsNotGhost = 8,
    kThemeTrackNoScrollBarArrows = 16,
};

struct ScrollBarTrackInfo {
    SInt32 viewsize;
    ThemeTrackPressState pressState;
};

struct SliderTrackInfo {
    ThemeThumbDirection thumbDir;
    ThemeTrackPressState pressState;
};

struct ProgressTrackInfo {
    UInt8 phase;
};

union ThemeTrackInfo {
    ScrollBarTrackInfo scrollbar;
    SliderTrackInfo slider;
    ProgressTrackInfo progress;
};

struct ThemeTrackDrawInfo {
    ThemeTrackKind kind;
    Rect bounds;
    SInt32 min;
    SInt32 max;
    SInt32 value;
    UInt32 reserved;
    ThemeTrackAttributes attributes;
    ThemeTrackEnableState enableState;
    UInt8 filler1;
    ThemeTrackInfo trackInfo;
};

enum {
    kThemeDocumentWindow = 0,
    kThemeDialogWindow = 1,
    kThemeMovableDialogWindow = 2,
    kThemeAlertWindow = 3,
    kThemeMovableAlertWindow = 4,
    kThemePlainDialogWindow = 5,
    kThemeShadowDialogWindow = 6,
    kThemePopupWindow = 7,
    kThemeUtilityWindow = 8,
    kThemeUtilitySideWindow = 9,
    kThemeWindowHasGrow = 2,
    kThemeWindowHasHorizontalZoom = 8,
    kThemeWindowHasVerticalZoom = 16,
    kThemeWindowHasFullZoom = 24,
    kThemeWindowHasCloseBox = 32,
    kThemeWindowHasCollapseBox = 64,
    kThemeWindowHasTitleText = 128,
    kThemeWindowIsCollapsed = 256,
    kThemeWindowHasDirty = 512,
    kThemeWidgetCloseBox = 0,
    kThemeWidgetZoomBox = 1,
    kThemeWidgetCollapseBox = 2,
    kThemeWidgetDirtyCloseBox = 6,
};

struct ThemeWindowMetrics {
    UInt16 metricSize;
    SInt16 titleHeight;
    SInt16 titleWidth;
    SInt16 popupTabOffset;
    SInt16 popupTabWidth;
    UInt16 popupTabPosition;
};

enum {
    kThemeArrowLeft = 0,
    kThemeArrowDown = 1,
    kThemeArrowRight = 2,
    kThemeArrowUp = 3,
    kThemeArrow3pt = 0,
    kThemeArrow5pt = 1,
    kThemeArrow7pt = 2,
    kThemeArrow9pt = 3,
    kThemeGrowLeft = 1,
    kThemeGrowRight = 2,
    kThemeGrowUp = 4,
    kThemeGrowDown = 8,
    kThemePushButton = 0,
    kThemeCheckBox = 1,
    kThemeRadioButton = 2,
    kThemeBevelButton = 3,
    kThemeArrowButton = 4,
    kThemePopupButton = 5,
    kThemeDisclosureButton = 6,
    kThemeIncDecButton = 7,
    kThemeSmallBevelButton = 8,
    kThemeMediumBevelButton = 3,
    kThemeLargeBevelButton = 9,
    kThemeListHeaderButton = 10,
    kThemeRoundButton = 11,
    kThemeLargeRoundButton = 12,
    kThemeSmallCheckBox = 13,
    kThemeSmallRadioButton = 14,
    kThemeRoundedBevelButton = 15,
    kThemeNormalCheckBox = 1,
    kThemeNormalRadioButton = 2,
    kThemeButtonOff = 0,
    kThemeButtonOn = 1,
    kThemeButtonMixed = 2,
    kThemeDisclosureRight = 0,
    kThemeDisclosureDown = 1,
    kThemeDisclosureLeft = 2,
    kThemeAdornmentNone = 0,
    kThemeAdornmentDefault = 1,
    kThemeAdornmentFocus = 4,
    kThemeAdornmentRightToLeft = 16,
    kThemeAdornmentDrawIndicatorOnly = 32,
    kThemeAdornmentArrowLeftArrow = 64,
    kThemeAdornmentArrowDownArrow = 128,
    kThemeAdornmentArrowDoubleArrow = 256,
    kThemeAdornmentArrowUpArrow = 512,
    kThemeCheckBoxClassicX = 0,
    kThemeCheckBoxCheckMark = 1,
    kThemeScrollBarArrowsSingle = 0,
    kThemeScrollBarArrowsLowerRight = 1,
    kThemeScrollBarThumbNormal = 0,
    kThemeScrollBarThumbProportional = 1,
};

struct ThemeButtonDrawInfo {
    ThemeDrawState state;
    ThemeButtonValue value;
    ThemeButtonAdornment adornment;
};

typedef ThemeButtonDrawInfo *ThemeButtonDrawInfoPtr;

enum {
    kThemeMenuBarNormal = 0,
    kThemeMenuBarSelected = 1,
    kThemeMenuSquareMenuBar = 1,
    kThemeMenuActive = 0,
    kThemeMenuSelected = 1,
    kThemeMenuDisabled = 3,
    kThemeMenuTypePullDown = 0,
    kThemeMenuTypePopUp = 1,
    kThemeMenuTypeHierarchical = 2,
    kThemeMenuTypeInactive = 256,
    kThemeMenuItemPlain = 0,
    kThemeMenuItemHierarchical = 1,
    kThemeMenuItemScrollUpArrow = 2,
    kThemeMenuItemScrollDownArrow = 3,
    kThemeMenuItemAtTop = 256,
    kThemeMenuItemAtBottom = 512,
    kThemeMenuItemHierBackground = 1024,
    kThemeMenuItemPopUpBackground = 2048,
    kThemeMenuItemHasIcon = 32768,
};

enum {
    kThemeBackgroundTabPane = 1,
    kThemeBackgroundPlacard = 2,
    kThemeBackgroundWindowHeader = 3,
    kThemeBackgroundListViewWindowHeader = 4,
    kThemeBackgroundSecondaryGroupBox = 5,
};

enum {
    kThemeArrowCursor = 0,
    kThemeCopyArrowCursor = 1,
    kThemeAliasArrowCursor = 2,
    kThemeContextualMenuArrowCursor = 3,
    kThemeIBeamCursor = 4,
    kThemeCrossCursor = 5,
    kThemePlusCursor = 6,
    kThemeWatchCursor = 7,
    kThemeClosedHandCursor = 8,
    kThemeOpenHandCursor = 9,
    kThemePointingHandCursor = 10,
    kThemeCountingUpHandCursor = 11,
    kThemeCountingDownHandCursor = 12,
    kThemeCountingUpAndDownHandCursor = 13,
    kThemeSpinningCursor = 14,
    kThemeResizeLeftCursor = 15,
    kThemeResizeRightCursor = 16,
    kThemeResizeLeftRightCursor = 17,
};

enum {
    kThemeNoSounds = 0,
    kThemeWindowSoundsMask = 1,
    kThemeMenuSoundsMask = 2,
    kThemeControlSoundsMask = 4,
    kThemeFinderSoundsMask = 8,
    kThemeDragSoundNone = 0,
    kThemeDragSoundMoveWindow = 'wmov',
    kThemeDragSoundGrowWindow = 'wgro',
    kThemeDragSoundMoveUtilWindow = 'umov',
    kThemeDragSoundGrowUtilWindow = 'ugro',
    kThemeDragSoundMoveDialog = 'dmov',
    kThemeDragSoundMoveAlert = 'amov',
    kThemeDragSoundMoveIcon = 'imov',
    kThemeDragSoundSliderThumb = 'slth',
    kThemeDragSoundSliderGhost = 'slgh',
    kThemeDragSoundScrollBarThumb = 'sbth',
    kThemeDragSoundScrollBarGhost = 'sbgh',
    kThemeDragSoundScrollBarArrowDecreasing = 'sbad',
    kThemeDragSoundScrollBarArrowIncreasing = 'sbai',
    kThemeDragSoundDragging = 'drag',
    kThemeSoundNone = 0,
    kThemeSoundMenuOpen = 'mnuo',
    kThemeSoundMenuClose = 'mnuc',
    kThemeSoundMenuItemHilite = 'mnui',
    kThemeSoundMenuItemRelease = 'mnus',
};

enum {
    kAppearancePartMetaNone = 0,
    kAppearancePartIndicator = 129,
    kAppearancePartUpButton = 20,
    kAppearancePartDownButton = 21,
    kAppearancePartLeftButton = 20,
    kAppearancePartRightButton = 21,
    kAppearancePartPageUpArea = 22,
    kAppearancePartPageDownArea = 23,
    kAppearancePartPageLeftArea = 22,
    kAppearancePartPageRightArea = 23,
};

typedef void (*MenuTitleDrawingProcPtr)(const Rect *inBounds, SInt16 inDepth, Boolean inIsColorDevice, SInt32 inUserData);
typedef MenuTitleDrawingProcPtr MenuTitleDrawingUPP;
extern MenuTitleDrawingUPP NewMenuTitleDrawingUPP(MenuTitleDrawingProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMenuTitleDrawingUPP(MenuTitleDrawingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeMenuTitleDrawingUPP(const Rect *inBounds, SInt16 inDepth, Boolean inIsColorDevice, SInt32 inUserData, MenuTitleDrawingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*MenuItemDrawingProcPtr)(const Rect *inBounds, SInt16 inDepth, Boolean inIsColorDevice, SInt32 inUserData);
typedef MenuItemDrawingProcPtr MenuItemDrawingUPP;
extern MenuItemDrawingUPP NewMenuItemDrawingUPP(MenuItemDrawingProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMenuItemDrawingUPP(MenuItemDrawingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeMenuItemDrawingUPP(const Rect *inBounds, SInt16 inDepth, Boolean inIsColorDevice, SInt32 inUserData, MenuItemDrawingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*ThemeTabTitleDrawProcPtr)(const Rect *bounds, ThemeTabStyle style, ThemeTabDirection direction, SInt16 depth, Boolean isColorDev, UInt32 userData);
typedef ThemeTabTitleDrawProcPtr ThemeTabTitleDrawUPP;
extern ThemeTabTitleDrawUPP NewThemeTabTitleDrawUPP(ThemeTabTitleDrawProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeThemeTabTitleDrawUPP(ThemeTabTitleDrawUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeThemeTabTitleDrawUPP(const Rect *bounds, ThemeTabStyle style, ThemeTabDirection direction, SInt16 depth, Boolean isColorDev, UInt32 userData, ThemeTabTitleDrawUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*ThemeEraseProcPtr)(const Rect *bounds, UInt32 eraseData, SInt16 depth, Boolean isColorDev);
typedef ThemeEraseProcPtr ThemeEraseUPP;
extern ThemeEraseUPP NewThemeEraseUPP(ThemeEraseProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeThemeEraseUPP(ThemeEraseUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeThemeEraseUPP(const Rect *bounds, UInt32 eraseData, SInt16 depth, Boolean isColorDev, ThemeEraseUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*ThemeButtonDrawProcPtr)(const Rect *bounds, ThemeButtonKind kind, const ThemeButtonDrawInfo *info, UInt32 userData, SInt16 depth, Boolean isColorDev);
typedef ThemeButtonDrawProcPtr ThemeButtonDrawUPP;
extern ThemeButtonDrawUPP NewThemeButtonDrawUPP(ThemeButtonDrawProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeThemeButtonDrawUPP(ThemeButtonDrawUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeThemeButtonDrawUPP(const Rect *bounds, ThemeButtonKind kind, const ThemeButtonDrawInfo *info, UInt32 userData, SInt16 depth, Boolean isColorDev, ThemeButtonDrawUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*WindowTitleDrawingProcPtr)(const Rect *bounds, SInt16 depth, Boolean colorDevice, UInt32 userData);
typedef WindowTitleDrawingProcPtr WindowTitleDrawingUPP;
extern WindowTitleDrawingUPP NewWindowTitleDrawingUPP(WindowTitleDrawingProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeWindowTitleDrawingUPP(WindowTitleDrawingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeWindowTitleDrawingUPP(const Rect *bounds, SInt16 depth, Boolean colorDevice, UInt32 userData, WindowTitleDrawingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*ThemeIteratorProcPtr)(ConstStr255Param inFileName, SInt16 resID, Collection inThemeSettings, void *inUserData);
typedef ThemeIteratorProcPtr ThemeIteratorUPP;
extern ThemeIteratorUPP NewThemeIteratorUPP(ThemeIteratorProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeThemeIteratorUPP(ThemeIteratorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeThemeIteratorUPP(ConstStr255Param inFileName, SInt16 resID, Collection inThemeSettings, void *inUserData, ThemeIteratorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*WindowPaintProcPtr)(GDHandle device, GrafPtr qdContext, WindowRef window, RgnHandle inClientPaintRgn, RgnHandle outSystemPaintRgn, void *refCon);
typedef WindowPaintProcPtr WindowPaintUPP;
extern WindowPaintUPP NewWindowPaintUPP(WindowPaintProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeWindowPaintUPP(WindowPaintUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeWindowPaintUPP(GDHandle device, GrafPtr qdContext, WindowRef window, RgnHandle inClientPaintRgn, RgnHandle outSystemPaintRgn, void *refCon, WindowPaintUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RegisterAppearanceClient(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UnregisterAppearanceClient(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetThemePen(ThemeBrush inBrush, SInt16 inDepth, Boolean inIsColorDevice) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetThemeBackground(ThemeBrush inBrush, SInt16 inDepth, Boolean inIsColorDevice) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetThemeTextColor(ThemeTextColor inColor, SInt16 inDepth, Boolean inIsColorDevice) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetThemeWindowBackground(WindowRef inWindow, ThemeBrush inBrush, Boolean inUpdate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeWindowHeader(const Rect *inRect, ThemeDrawState inState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeWindowListViewHeader(const Rect *inRect, ThemeDrawState inState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemePlacard(const Rect *inRect, ThemeDrawState inState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeEditTextFrame(const Rect *inRect, ThemeDrawState inState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeListBoxFrame(const Rect *inRect, ThemeDrawState inState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeFocusRect(const Rect *inRect, Boolean inHasFocus) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemePrimaryGroup(const Rect *inRect, ThemeDrawState inState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeSecondaryGroup(const Rect *inRect, ThemeDrawState inState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeSeparator(const Rect *inRect, ThemeDrawState inState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeModelessDialogFrame(const Rect *inRect, ThemeDrawState inState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeGenericWell(const Rect *inRect, ThemeDrawState inState, Boolean inFillCenter) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeFocusRegion(RgnHandle inRegion, Boolean inHasFocus) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsThemeInColor(SInt16 inDepth, Boolean inIsColorDevice) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeAccentColors(CTabHandle *outColors) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeMenuBarBackground(const Rect *inBounds, ThemeMenuBarState inState, UInt32 inAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeMenuTitle(const Rect *inMenuBarRect, const Rect *inTitleRect, ThemeMenuState inState, UInt32 inAttributes, MenuTitleDrawingUPP inTitleProc, UInt32 inTitleData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeMenuBarHeight(SInt16 *outHeight) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeMenuBackground(const Rect *inMenuRect, ThemeMenuType inMenuType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeMenuBackgroundRegion(const Rect *inMenuRect, ThemeMenuType menuType, RgnHandle region) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeMenuItem(const Rect *inMenuRect, const Rect *inItemRect, SInt16 inVirtualMenuTop, SInt16 inVirtualMenuBottom, ThemeMenuState inState, ThemeMenuItemType inItemType, MenuItemDrawingUPP inDrawProc, UInt32 inUserData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeMenuSeparator(const Rect *inItemRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeMenuSeparatorHeight(SInt16 *outHeight) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeMenuItemExtra(ThemeMenuItemType inItemType, SInt16 *outHeight, SInt16 *outWidth) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeMenuTitleExtra(SInt16 *outWidth, Boolean inIsSquished) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsAppearanceClient(const ProcessSerialNumber *process) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeDrawingState(ThemeDrawingState *outState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetThemeDrawingState(ThemeDrawingState inState, Boolean inDisposeNow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DisposeThemeDrawingState(ThemeDrawingState inState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus NormalizeThemeDrawingState(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeTextColor(ThemeTextColor inColor, SInt16 inDepth, Boolean inColorDev, RGBColor *outColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeBrushAsColor(ThemeBrush inBrush, SInt16 inDepth, Boolean inColorDev, RGBColor *outColor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ApplyThemeBackground(ThemeBackgroundKind inKind, const Rect *bounds, ThemeDrawState inState, SInt16 inDepth, Boolean inColorDev) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetThemeTextColorForWindow(WindowRef inWindow, Boolean isActive, SInt16 depth, Boolean isColorDev) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsValidAppearanceFileType(OSType fileType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeFont(ThemeFontID inFontID, ScriptCode inScript, Str255 outFontName, SInt16 *outFontSize, Style *outStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UseThemeFont(ThemeFontID inFontID, ScriptCode inScript) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeTabPane(const Rect *inRect, ThemeDrawState inState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeTab(const Rect *inRect, ThemeTabStyle inStyle, ThemeTabDirection inDirection, ThemeTabTitleDrawUPP labelProc, UInt32 userData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeTabRegion(const Rect *inRect, ThemeTabStyle inStyle, ThemeTabDirection inDirection, RgnHandle ioRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetThemeCursor(ThemeCursor inCursor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetAnimatedThemeCursor(ThemeCursor inCursor, UInt32 inAnimationStep) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeScrollBarThumbStyle(ThemeScrollBarThumbStyle *outStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeScrollBarArrowStyle(ThemeScrollBarArrowStyle *outStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeCheckBoxStyle(ThemeCheckBoxStyle *outStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeScrollBarArrows(const Rect *bounds, ThemeTrackEnableState enableState, ThemeTrackPressState pressState, Boolean isHoriz, Rect *trackBounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeScrollBarTrackRect(const Rect *bounds, ThemeTrackEnableState enableState, ThemeTrackPressState pressState, Boolean isHoriz, Rect *trackBounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean HitTestThemeScrollBarArrows(const Rect *scrollBarBounds, ThemeTrackEnableState enableState, ThemeTrackPressState pressState, Boolean isHoriz, Point ptHit, Rect *trackBounds, ControlPartCode *partcode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeTrackBounds(const ThemeTrackDrawInfo *drawInfo, Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeTrackThumbRgn(const ThemeTrackDrawInfo *drawInfo, RgnHandle thumbRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeTrackDragRect(const ThemeTrackDrawInfo *drawInfo, Rect *dragRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeTrack(const ThemeTrackDrawInfo *drawInfo, RgnHandle rgnGhost, ThemeEraseUPP eraseProc, UInt32 eraseData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean HitTestThemeTrack(const ThemeTrackDrawInfo *drawInfo, Point mousePoint, AppearancePartCode *partHit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeTrackLiveValue(const ThemeTrackDrawInfo *drawInfo, SInt32 relativePosition, SInt32 *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeTrackTickMarks(const ThemeTrackDrawInfo *drawInfo, ItemCount numTicks, ThemeEraseUPP eraseProc, UInt32 eraseData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeTrackThumbPositionFromOffset(const ThemeTrackDrawInfo *drawInfo, Point thumbOffset, SInt32 *relativePosition) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeTrackThumbPositionFromRegion(const ThemeTrackDrawInfo *drawInfo, RgnHandle thumbRgn, SInt32 *relativePosition) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeChasingArrows(const Rect *bounds, UInt32 index, ThemeDrawState state, ThemeEraseUPP eraseProc, UInt32 eraseData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemePopupArrow(const Rect *bounds, ThemeArrowOrientation orientation, ThemePopupArrowSize size, ThemeDrawState state, ThemeEraseUPP eraseProc, UInt32 eraseData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeStandaloneGrowBox(Point origin, ThemeGrowDirection growDirection, Boolean isSmall, ThemeDrawState state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeStandaloneNoGrowBox(Point origin, ThemeGrowDirection growDirection, Boolean isSmall, ThemeDrawState state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeStandaloneGrowBoxBounds(Point origin, ThemeGrowDirection growDirection, Boolean isSmall, Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeTickMark(const Rect *bounds, ThemeDrawState state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeButton(const Rect *inBounds, ThemeButtonKind inKind, const ThemeButtonDrawInfo *inNewInfo, const ThemeButtonDrawInfo *inPrevInfo, ThemeEraseUPP inEraseProc, ThemeButtonDrawUPP inLabelProc, UInt32 inUserData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeButtonRegion(const Rect *inBounds, ThemeButtonKind inKind, const ThemeButtonDrawInfo *inNewInfo, RgnHandle outRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeButtonContentBounds(const Rect *inBounds, ThemeButtonKind inKind, const ThemeButtonDrawInfo *inDrawInfo, Rect *outBounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeButtonBackgroundBounds(const Rect *inBounds, ThemeButtonKind inKind, const ThemeButtonDrawInfo *inDrawInfo, Rect *outBounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus PlayThemeSound(ThemeSoundKind kind) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus BeginThemeDragSound(ThemeDragSoundKind kind) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus EndThemeDragSound(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeWindowFrame(ThemeWindowType flavor, const Rect *contRect, ThemeDrawState state, const ThemeWindowMetrics *metrics, ThemeWindowAttributes attributes, WindowTitleDrawingUPP titleProc, UInt32 titleData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeTitleBarWidget(ThemeWindowType flavor, const Rect *contRect, ThemeDrawState state, const ThemeWindowMetrics *metrics, ThemeWindowAttributes attributes, ThemeTitleBarWidget widget) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean GetThemeWindowRegionHit(ThemeWindowType flavor, const Rect *inContRect, ThemeDrawState state, const ThemeWindowMetrics *metrics, ThemeWindowAttributes inAttributes, Point inPoint, WindowRegionCode *outRegionHit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetThemeWindowRegion(ThemeWindowType flavor, const Rect *contRect, ThemeDrawState state, const ThemeWindowMetrics *metrics, ThemeWindowAttributes attributes, WindowRegionCode winRegion, RgnHandle rgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DrawThemeScrollBarDelimiters(ThemeWindowType flavor, const Rect *inContRect, ThemeDrawState state, ThemeWindowAttributes attributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus IterateThemes(ThemeIteratorUPP inProc, void *inUserData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetTheme(Collection ioCollection) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetTheme(Collection ioCollection) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus InstallWindowContentPaintProc(WindowRef window, WindowPaintUPP paintProc, WindowPaintProcOptions options, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __APPEARANCE__ */
