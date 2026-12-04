/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/HITheme*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __HITHEME__
#define __HITHEME__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<HIServices/HIServices.h>)
#include <HIServices/HIServices.h>
#elif __has_include(<HIToolbox/HIServices.h>)
#include <HIToolbox/HIServices.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <HIToolbox/Appearance.h>
#include <HIToolbox/Controls.h>
#include <HIToolbox/MacWindows.h>
#include <ApplicationServices/ApplicationServices.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct HIThemeAnimationTimeInfo HIThemeAnimationTimeInfo;
typedef struct HIThemeAnimationFrameInfo HIThemeAnimationFrameInfo;
typedef struct HIThemeButtonDrawInfo HIThemeButtonDrawInfo;
typedef struct HIThemeFrameDrawInfo HIThemeFrameDrawInfo;
typedef struct HIThemeGroupBoxDrawInfo HIThemeGroupBoxDrawInfo;
typedef struct HIThemeGrabberDrawInfo HIThemeGrabberDrawInfo;
typedef struct HIThemeHeaderDrawInfo HIThemeHeaderDrawInfo;
typedef struct HIThemePlacardDrawInfo HIThemePlacardDrawInfo;
typedef struct HIThemePopupArrowDrawInfo HIThemePopupArrowDrawInfo;
typedef struct HIThemeScrollBarDelimitersDrawInfo HIThemeScrollBarDelimitersDrawInfo;
typedef struct HIThemeSeparatorDrawInfo HIThemeSeparatorDrawInfo;
typedef struct HIThemeTabDrawInfo HIThemeTabDrawInfo;
typedef struct HIThemeTabPaneDrawInfo HIThemeTabPaneDrawInfo;
typedef struct HIThemeMenuDrawInfo HIThemeMenuDrawInfo;
typedef struct HIThemeMenuItemDrawInfo HIThemeMenuItemDrawInfo;
typedef struct HIThemeMenuBarDrawInfo HIThemeMenuBarDrawInfo;
typedef struct HIThemeMenuTitleDrawInfo HIThemeMenuTitleDrawInfo;
typedef struct HIThemeTickMarkDrawInfo HIThemeTickMarkDrawInfo;
typedef struct HIThemeTrackDrawInfo HIThemeTrackDrawInfo;
typedef struct HIScrollBarTrackInfo HIScrollBarTrackInfo;
typedef struct HIThemeWindowDrawInfo HIThemeWindowDrawInfo;
typedef struct HIThemeWindowWidgetDrawInfo HIThemeWindowWidgetDrawInfo;
typedef struct HIThemeTextInfo HIThemeTextInfo;
typedef struct HIThemeBackgroundDrawInfo HIThemeBackgroundDrawInfo;
typedef struct HIThemeGrowBoxDrawInfo HIThemeGrowBoxDrawInfo;
typedef struct HIThemeChasingArrowsDrawInfo HIThemeChasingArrowsDrawInfo;
typedef struct HIThemeSplitterDrawInfo HIThemeSplitterDrawInfo;
typedef struct HIThemeSegmentDrawInfo HIThemeSegmentDrawInfo;

typedef UInt32 HIThemeOrientation;

enum {
    kHIThemeOrientationNormal = 0,
    kHIThemeOrientationInverted = 1,
};

struct HIThemeAnimationTimeInfo {
    CFAbsoluteTime start;
    CFAbsoluteTime current;
};

struct HIThemeAnimationFrameInfo {
    UInt32 index;
};

struct HIThemeButtonDrawInfo {
    UInt32 version;
    ThemeDrawState state;
    ThemeButtonKind kind;
    ThemeButtonValue value;
    ThemeButtonAdornment adornment;
    union {
        HIThemeAnimationTimeInfo time;
        HIThemeAnimationFrameInfo frame;
    } animation;
};

typedef UInt32 HIThemeFrameKind;

enum {
    kHIThemeFrameTextFieldSquare = 0,
    kHIThemeFrameListBox = 1,
};

struct HIThemeFrameDrawInfo {
    UInt32 version;
    HIThemeFrameKind kind;
    ThemeDrawState state;
    Boolean isFocused;
};

typedef UInt32 HIThemeGroupBoxKind;

enum {
    kHIThemeGroupBoxKindPrimary = 0,
    kHIThemeGroupBoxKindSecondary = 1,
};

struct HIThemeGroupBoxDrawInfo {
    UInt32 version;
    ThemeDrawState state;
    HIThemeGroupBoxKind kind;
};

struct HIThemeGrabberDrawInfo {
    UInt32 version;
    ThemeDrawState state;
};

typedef UInt32 HIThemeHeaderKind;

enum {
    kHIThemeHeaderKindWindow = 0,
    kHIThemeHeaderKindList = 1,
};

struct HIThemeHeaderDrawInfo {
    UInt32 version;
    ThemeDrawState state;
    HIThemeHeaderKind kind;
};

struct HIThemePlacardDrawInfo {
    UInt32 version;
    ThemeDrawState state;
};

struct HIThemePopupArrowDrawInfo {
    UInt32 version;
    ThemeDrawState state;
    ThemeArrowOrientation orientation;
    ThemePopupArrowSize size;
};

struct HIThemeScrollBarDelimitersDrawInfo {
    UInt32 version;
    ThemeDrawState state;
    ThemeScrollBarArrowStyle arrowType;
    ThemeTrackPressState pressState;
};

struct HIThemeSeparatorDrawInfo {
    UInt32 version;
    ThemeDrawState state;
};

typedef UInt32 HIThemeTabSize;

enum {
    kHIThemeTabSizeNormal = 0,
    kHIThemeTabSizeSmall = 1,
    kHIThemeTabSizeMini = 3,
};

typedef UInt32 HIThemeTabAdornment;

enum {
    kHIThemeTabAdornmentNone = 0,
    kHIThemeTabAdornmentFocus = 4,
};

struct HIThemeTabDrawInfo {
    UInt32 version;
    ThemeTabStyle style;
    ThemeTabDirection direction;
    HIThemeTabSize size;
    HIThemeTabAdornment adornment;
};

struct HIThemeTabPaneDrawInfo {
    UInt32 version;
    ThemeDrawState state;
    ThemeTabDirection direction;
    HIThemeTabSize size;
};

struct HIThemeMenuDrawInfo {
    UInt32 version;
    ThemeMenuType menuType;
};

struct HIThemeMenuItemDrawInfo {
    UInt32 version;
    ThemeMenuItemType itemType;
    ThemeMenuState state;
};

struct HIThemeMenuBarDrawInfo {
    UInt32 version;
    ThemeMenuBarState state;
    UInt32 attributes;
};

struct HIThemeMenuTitleDrawInfo {
    UInt32 version;
    ThemeMenuState state;
    UInt32 attributes;
};

struct HIThemeTickMarkDrawInfo {
    UInt32 version;
    ThemeDrawState state;
};

struct HIThemeTrackDrawInfo {
    UInt32 version;
    ThemeTrackKind kind;
    HIRect bounds;
    SInt32 min;
    SInt32 max;
    SInt32 value;
    UInt32 reserved;
    ThemeTrackAttributes attributes;
    ThemeTrackEnableState enableState;
    UInt8 filler1;
    union {
        ScrollBarTrackInfo scrollbar;
        SliderTrackInfo slider;
        ProgressTrackInfo progress;
    } trackInfo;
};

struct HIScrollBarTrackInfo {
    UInt32 version;
    ThemeTrackEnableState enableState;
    ThemeTrackPressState pressState;
    float viewsize;
};

struct HIThemeWindowDrawInfo {
    UInt32 version;
    ThemeDrawState state;
    ThemeWindowType windowType;
    ThemeWindowAttributes attributes;
    float titleHeight;
    float titleWidth;
};

struct HIThemeWindowWidgetDrawInfo {
    UInt32 version;
    ThemeDrawState widgetState;
    ThemeTitleBarWidget widgetType;
    ThemeDrawState windowState;
    ThemeWindowType windowType;
    ThemeWindowAttributes attributes;
    float titleHeight;
    float titleWidth;
};

typedef UInt32 HIThemeTextHorizontalFlush;

enum {
    kHIThemeTextHorizontalFlushLeft = 0,
    kHIThemeTextHorizontalFlushCenter = 1,
    kHIThemeTextHorizontalFlushRight = 2,
};

typedef UInt32 HIThemeTextVerticalFlush;

enum {
    kHIThemeTextVerticalFlushTop = 0,
    kHIThemeTextVerticalFlushCenter = 1,
    kHIThemeTextVerticalFlushBottom = 2,
};

typedef OptionBits HIThemeTextBoxOptions;

enum {
    kHIThemeTextBoxOptionNone = 0,
    kHIThemeTextBoxOptionStronglyVertical = 2,
};

typedef UInt32 HIThemeTextTruncation;

enum {
    kHIThemeTextTruncationNone = 0,
    kHIThemeTextTruncationMiddle = 1,
    kHIThemeTextTruncationEnd = 2,
};

enum {
    kHIThemeTextInfoVersionZero = 0,
};

struct HIThemeTextInfo {
    UInt32 version;
    ThemeDrawState state;
    ThemeFontID fontID;
    HIThemeTextHorizontalFlush horizontalFlushness;
    HIThemeTextVerticalFlush verticalFlushness;
    HIThemeTextBoxOptions options;
    HIThemeTextTruncation truncationPosition;
    UInt32 truncationMaxLines;
    Boolean truncationHappened;
};

struct HIThemeBackgroundDrawInfo {
    UInt32 version;
    ThemeDrawState state;
    ThemeBackgroundKind kind;
};

typedef UInt32 HIThemeGrowBoxKind;

enum {
    kHIThemeGrowBoxKindNormal = 0,
    kHIThemeGrowBoxKindNone = 1,
};

typedef UInt32 HIThemeGrowBoxSize;

enum {
    kHIThemeGrowBoxSizeNormal = 0,
    kHIThemeGrowBoxSizeSmall = 1,
};

struct HIThemeGrowBoxDrawInfo {
    UInt32 version;
    ThemeDrawState state;
    HIThemeGrowBoxKind kind;
    ThemeGrowDirection direction;
    HIThemeGrowBoxSize size;
};

struct HIThemeChasingArrowsDrawInfo {
    UInt32 version;
    ThemeDrawState state;
    UInt32 index;
};

typedef UInt32 HIThemeSplitterAdornment;

enum {
    kHIThemeSplitterAdornmentNone = 0,
    kHIThemeSplitterAdornmentMetal = 1,
};

struct HIThemeSplitterDrawInfo {
    UInt32 version;
    ThemeDrawState state;
    HIThemeSplitterAdornment adornment;
};

extern OSStatus HIThemeDrawButton(const HIRect *inBounds, const HIThemeButtonDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation, HIRect *outLabelRect) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeGetButtonShape(const HIRect *inBounds, const HIThemeButtonDrawInfo *inDrawInfo, HIShapeRef *outShape) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIThemeGetButtonContentBounds(const HIRect *inBounds, const HIThemeButtonDrawInfo *inDrawInfo, HIRect *outBounds) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeGetButtonBackgroundBounds(const HIRect *inBounds, const HIThemeButtonDrawInfo *inDrawInfo, HIRect *outBounds) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawChasingArrows(const HIRect *inBounds, const HIThemeChasingArrowsDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawPopupArrow(const HIRect *inBounds, const HIThemePopupArrowDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawMenuBarBackground(const HIRect *inBounds, const HIThemeMenuBarDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawMenuTitle(const HIRect *inMenuBarRect, const HIRect *inTitleRect, const HIThemeMenuTitleDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation, HIRect *outLabelRect) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawMenuBackground(const HIRect *inMenuRect, const HIThemeMenuDrawInfo *inMenuDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawMenuItem(const HIRect *inMenuRect, const HIRect *inItemRect, const HIThemeMenuItemDrawInfo *inItemDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation, HIRect *outContentRect) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawMenuSeparator(const HIRect *inMenuRect, const HIRect *inItemRect, const HIThemeMenuItemDrawInfo *inItemDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeGetMenuBackgroundShape(const HIRect *inMenuRect, const HIThemeMenuDrawInfo *inMenuDrawInfo, HIShapeRef *outShape) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIThemeDrawTabPane(const HIRect *inBounds, const HIThemeTabPaneDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawTab(const HIRect *inBounds, const HIThemeTabDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation, HIRect *outLabelRect) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeGetTabPaneDrawShape(const HIRect *inRect, ThemeTabDirection inDirection, HIThemeTabSize inTabSize, HIShapeRef *outShape) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIThemeGetTabPaneContentShape(const HIRect *inRect, ThemeTabDirection inDirection, HIThemeTabSize inTabSize, HIShapeRef *outShape) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIThemeGetTabDrawShape(const HIRect *inRect, const HIThemeTabDrawInfo *inDrawInfo, HIShapeRef *outShape) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIThemeGetTabShape(const HIRect *inRect, const HIThemeTabDrawInfo *inDrawInfo, HIShapeRef *outShape) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIThemeGetTextDimensions(CFTypeRef inString, float inWidth, HIThemeTextInfo *inTextInfo, float *outWidth, float *outHeight, float *outBaseline) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawTextBox(CFTypeRef inString, const HIRect *inBounds, HIThemeTextInfo *inTextInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawTrack(const HIThemeTrackDrawInfo *inDrawInfo, const HIRect *inGhostRect, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawTrackTickMarks(const HIThemeTrackDrawInfo *inDrawInfo, ItemCount inNumTicks, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawTickMark(const HIRect *inBounds, const HIThemeTickMarkDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeGetTrackThumbShape(const HIThemeTrackDrawInfo *inDrawInfo, HIShapeRef *outThumbShape) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean HIThemeHitTestTrack(const HIThemeTrackDrawInfo *inDrawInfo, const HIPoint *inMousePoint, ControlPartCode *outPartHit) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeGetTrackBounds(const HIThemeTrackDrawInfo *inDrawInfo, HIRect *outBounds) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeGetTrackPartBounds(const HIThemeTrackDrawInfo *inDrawInfo, ControlPartCode inPartCode, HIRect *outPartBounds) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeGetTrackParts(const HIThemeTrackDrawInfo *inDrawInfo, UInt32 *outNumberOfParts, UInt32 inMaxParts, ControlPartCode *ioPartsBuffer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeGetTrackDragRect(const HIThemeTrackDrawInfo *inDrawInfo, HIRect *outDragRect) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeGetTrackThumbPositionFromOffset(const HIThemeTrackDrawInfo *inDrawInfo, const HIPoint *inThumbOffset, float *outRelativePosition) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeGetTrackThumbPositionFromBounds(const HIThemeTrackDrawInfo *inDrawInfo, const HIRect *inThumbBounds, float *outRelativePosition) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIThemeGetTrackLiveValue(const HIThemeTrackDrawInfo *inDrawInfo, float inRelativePosition, SInt32 *outValue) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeGetScrollBarTrackRect(const HIRect *inBounds, const HIScrollBarTrackInfo *inTrackInfo, Boolean inIsHoriz, HIRect *outTrackBounds) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean HIThemeHitTestScrollBarArrows(const HIRect *inScrollBarBounds, const HIScrollBarTrackInfo *inTrackInfo, Boolean inIsHoriz, const HIPoint *inPtHit, HIRect *outTrackBounds, ControlPartCode *outPartCode) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawScrollBarDelimiters(const HIRect *inBounds, const HIThemeScrollBarDelimitersDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawWindowFrame(const HIRect *inContRect, const HIThemeWindowDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation, HIRect *outTitleRect) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawTitleBarWidget(const HIRect *inContRect, const HIThemeWindowWidgetDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeGetWindowShape(const HIRect *inContRect, const HIThemeWindowDrawInfo *inDrawInfo, WindowRegionCode inWinRegion, HIShapeRef *outShape) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean HIThemeGetWindowRegionHit(const HIRect *inContRect, const HIThemeWindowDrawInfo *inDrawInfo, const HIPoint *inPoint, WindowRegionCode *outRegionHit) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawFrame(const HIRect *inBounds, const HIThemeFrameDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIThemeDrawGroupBox(const HIRect *inBounds, const HIThemeGroupBoxDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIThemeDrawGenericWell(const HIRect *inBounds, const HIThemeButtonDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawPaneSplitter(const HIRect *inBounds, const HIThemeSplitterDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawGrabber(const HIRect *inBounds, const HIThemeGrabberDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawPlacard(const HIRect *inBounds, const HIThemePlacardDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawHeader(const HIRect *inBounds, const HIThemeHeaderDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIThemeDrawFocusRect(const HIRect *inRect, Boolean inHasFocus, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawSeparator(const HIRect *inBounds, const HIThemeSeparatorDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeApplyBackground(const HIRect *inBounds, const HIThemeBackgroundDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus HIThemeDrawBackground(const HIRect *inBounds, const HIThemeBackgroundDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIThemeDrawGrowBox(const HIPoint *inOrigin, const HIThemeGrowBoxDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIThemeGetGrowBoxBounds(const HIPoint *inOrigin, const HIThemeGrowBoxDrawInfo *inDrawInfo, HIRect *outBounds) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIThemeSetFill(ThemeBrush inBrush, void *inInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIThemeSetStroke(ThemeBrush inBrush, void *inInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIThemeSetTextFill(ThemeTextColor inColor, void *inInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef UInt32 HIThemeSegmentPosition;

enum {
    kHIThemeSegmentPositionFirst = 0,
    kHIThemeSegmentPositionMiddle = 1,
    kHIThemeSegmentPositionLast = 2,
    kHIThemeSegmentPositionOnly = 3,
};

typedef UInt32 HIThemeSegmentKind;

enum {
    kHIThemeSegmentKindNormal = 0,
};

typedef UInt32 HIThemeSegmentSize;

enum {
    kHIThemeSegmentSizeNormal = 0,
    kHIThemeSegmentSizeSmall = 1,
    kHIThemeSegmentSizeMini = 3,
};

typedef UInt32 HIThemeSegmentAdornment;

enum {
    kHIThemeSegmentAdornmentNone = 0,
    kHIThemeSegmentAdornmentFocus = 1 << 2,
    kHIThemeSegmentAdornmentLeadingSeparator = 1 << 3,
    kHIThemeSegmentAdornmentTrailingSeparator = 1 << 4,
};

struct HIThemeSegmentDrawInfo {
    UInt32 version;
    ThemeDrawState state;
    ThemeButtonValue value;
    UInt8 size;
    HIThemeSegmentKind kind;
    HIThemeSegmentPosition position;
    HIThemeSegmentAdornment adornment;
};

typedef HIThemeSegmentDrawInfo *HIThemeSegmentDrawInfoPtr;

extern OSStatus HIThemeDrawSegment(const HIRect *inBounds, const HIThemeSegmentDrawInfo *inDrawInfo, CGContextRef inContext, HIThemeOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIThemeBrushCreateCGColor(ThemeBrush inBrush, CGColorRef *outColor) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef UInt32 HIThemeFocus;

enum {
    kHIThemeFocusRingOnly = 0,
    kHIThemeFocusRingAbove = 1,
    kHIThemeFocusRingBelow = 2,
};

extern OSStatus HIThemeBeginFocus(CGContextRef inContext, HIThemeFocus inRing, void *inReserved) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIThemeEndFocus(CGContextRef inContext) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 && defined(CTFONT_H_)
extern CTFontUIFontType HIThemeGetUIFontType(ThemeFontID inFontID) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIThemeGetTextColorForThemeBrush(ThemeBrush inBrush, Boolean inWindowIsActive, ThemeTextColor *outColor) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __HITHEME__ */
