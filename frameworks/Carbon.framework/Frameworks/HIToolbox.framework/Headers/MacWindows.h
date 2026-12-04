/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/MacWindows*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __MACWINDOWS__
#define __MACWINDOWS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<HIServices/HIServices.h>)
#include <HIServices/HIServices.h>
#elif __has_include(<HIToolbox/HIServices.h>)
#include <HIToolbox/HIServices.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <HIToolbox/CarbonEventsCore.h>
#include <HIToolbox/Controls.h>
#include <HIToolbox/Dialogs.h>
#include <HIToolbox/Drag.h>
#include <HIToolbox/Events.h>
#include <HIToolbox/HIGeometry.h>
#include <HIToolbox/HIToolbar.h>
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

typedef struct WindowDefSpec WindowDefSpec;
typedef struct TransitionWindowOptions TransitionWindowOptions;
typedef struct GetGrowImageRegionRec GetGrowImageRegionRec;
typedef struct HIContentBorderMetrics HIContentBorderMetrics;
typedef struct WStateData WStateData;

typedef SInt16 WindowPartCode;

typedef struct OpaqueWindowGroupRef *WindowGroupRef;

typedef UInt32 WindowGroupAttributes;

typedef UInt32 WindowGroupContentOptions;

typedef UInt32 WindowGroupLevelType;

typedef UInt32 WindowModality;

typedef UInt32 WindowActivationScope;

typedef UInt32 WindowLatentVisibility;

typedef UInt32 WindowConstrainOptions;

typedef UInt32 WindowDrawerState;

typedef UInt32 WindowDefType;

typedef OptionBits HIWindowAvailability;

typedef UInt32 HIWindowScaleMode;

enum {
    kHelpWindowClass = 10,
    kSheetWindowClass = 11,
    kToolbarWindowClass = 12,
    kPlainWindowClass = 13,
    kOverlayWindowClass = 14,
    kSheetAlertWindowClass = 15,
    kAltPlainWindowClass = 16,
    kSimpleWindowClass = 18,
    kDrawerWindowClass = 20,
    kUtilityWindowClass = 8,
};

enum {
    kWindowToolbarButtonAttribute = 1 << 6,
    kWindowUnifiedTitleAndToolbarAttribute = 1 << 7,
    kWindowMetalAttribute = 1 << 8,
    kWindowNoTitleBarAttribute = 1 << 9,
    kWindowTexturedSquareCornersAttribute = 1 << 10,
    kWindowMetalNoContentSeparatorAttribute = 1 << 11,
    kWindowDoesNotCycleAttribute = 1 << 15,
    kWindowOpaqueForEventsAttribute = 1 << 18,
    kWindowCompositingAttribute = 1 << 19,
    kWindowFrameworkScaledAttribute = 1 << 20,
    kWindowNoShadowAttribute = 1 << 21,
    kWindowCanBeVisibleWithoutLoginAttribute = 1 << 22,
    kWindowAsyncDragAttribute = 1 << 23,
    kWindowHideOnSuspendAttribute = 1 << 24,
    kWindowStandardHandlerAttribute = 1 << 25,
    kWindowHideOnFullScreenAttribute = 1 << 26,
    kWindowInWindowMenuAttribute = 1 << 27,
    kWindowLiveResizeAttribute = 1 << 28,
    kWindowIgnoreClicksAttribute = 1 << 29,
};

typedef UInt32 WindowAttributes;

#define kWindowNoConstrainAttribute ((WindowAttributes)1 << 31)

enum {
    kWindowModalityNone = 0,
    kWindowModalitySystemModal = 1,
    kWindowModalityAppModal = 2,
    kWindowModalityWindowModal = 3,
};

enum {
    kWindowActivationScopeNone = 0,
    kWindowActivationScopeIndependent = 1,
    kWindowActivationScopeAll = 2,
};

enum {
    kWindowGroupAttrSelectAsLayer = 1 << 0,
    kWindowGroupAttrMoveTogether = 1 << 1,
    kWindowGroupAttrLayerTogether = 1 << 2,
    kWindowGroupAttrSharedActivation = 1 << 3,
    kWindowGroupAttrHideOnCollapse = 1 << 4,
    kWindowGroupAttrFixedLevel = 1 << 5,
};

enum {
    kWindowGroupContentsReturnWindows = 1 << 0,
    kWindowGroupContentsRecurse = 1 << 1,
    kWindowGroupContentsVisible = 1 << 2,
};

enum {
    kWindowGroupLevelActive = 1,
    kWindowGroupLevelInactive = 2,
    kWindowGroupLevelPromoted = 3,
};

enum {
    kWindowLatentVisibleFloater = 1 << 0,
    kWindowLatentVisibleSuspend = 1 << 1,
    kWindowLatentVisibleFullScreen = 1 << 2,
    kWindowLatentVisibleAppHidden = 1 << 3,
    kWindowLatentVisibleCollapsedOwner = 1 << 4,
    kWindowLatentVisibleCollapsedGroup = 1 << 5,
};

enum {
    kWindowConstrainMayResize = 1 << 0,
    kWindowConstrainMoveRegardlessOfFit = 1 << 1,
    kWindowConstrainAllowPartial = 1 << 2,
    kWindowConstrainCalcOnly = 1 << 3,
    kWindowConstrainUseTransitionWindow = 1 << 4,
    kWindowConstrainStandardOptions = 1 << 1,
};

enum {
    kWindowDrawerOpening = 1,
    kWindowDrawerOpen = 2,
    kWindowDrawerClosing = 3,
    kWindowDrawerClosed = 4,
};

enum {
    kWindowEdgeDefault = 0,
    kWindowEdgeTop = 1 << 0,
    kWindowEdgeLeft = 1 << 1,
    kWindowEdgeBottom = 1 << 2,
    kWindowEdgeRight = 1 << 3,
};

enum {
    kWindowSheetTransitionEffect = 3,
    kWindowSlideTransitionEffect = 4,
    kWindowFadeTransitionEffect = 5,
    kWindowGenieTransitionEffect = 6,
    kWindowMoveTransitionAction = 3,
    kWindowResizeTransitionAction = 4,
};

enum {
    kWindowPropertyPersistent = 1,
};

enum {
    kWindowDefProcPtr = 0,
    kWindowDefObjectClass = 1,
    kWindowDefProcID = 2,
    kWindowDefHIView = 3,
};

enum {
    kHIWindowExposeHidden = 1 << 0,
};

enum {
    kHIWindowScaleModeUnscaled = 0,
    kHIWindowScaleModeMagnified = 1,
    kHIWindowScaleModeFrameworkScaled = 2,
};

typedef SInt32 (*WindowDefProcPtr)(SInt16 varcode, WindowPtr wp, SInt16 message, SInt32 param);
typedef WindowDefProcPtr WindowDefUPP;
extern WindowDefUPP NewWindowDefUPP(WindowDefProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeWindowDefUPP(WindowDefUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern SInt32 InvokeWindowDefUPP(SInt16 varcode, WindowPtr wp, SInt16 message, SInt32 param, WindowDefUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct WindowDefSpec {
    WindowDefType defType;
    union {
        WindowDefUPP defProc;
        void *classRef;
        short procID;
        void *rootView;
    } u;
};

typedef WindowDefSpec *WindowDefSpecPtr;

struct TransitionWindowOptions {
    UInt32 version;
    EventTime duration;
    WindowRef window;
    void *userData;
};

struct GetGrowImageRegionRec {
    Rect growRect;
    RgnHandle growImageRegion;
};

typedef UInt32 WindowClass;

extern OSStatus CreateCustomWindow(const WindowDefSpec *def, WindowClass windowClass, WindowAttributes attributes, const Rect *contentBounds, WindowRef *outWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ReshapeCustomWindow(WindowRef window) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RegisterWindowDefinition(SInt16 inResID, const WindowDefSpec *inDefSpec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowClass(WindowRef inWindow, WindowClass inWindowClass) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HIWindowChangeClass(WindowRef inWindow, WindowClass inWindowClass) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus GetAvailableWindowAttributes(WindowClass inClass, WindowAttributes *outAttributes) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus ChangeWindowAttributes(WindowRef window, WindowAttributes setTheseAttributes, WindowAttributes clearTheseAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HIWindowChangeFeatures(WindowRef inWindow, UInt64 inSetThese, UInt64 inClearThese) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIWindowChangeAvailability(WindowRef inWindow, HIWindowAvailability inSetAvailability, HIWindowAvailability inClearAvailability) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIWindowGetAvailability(WindowRef inWindow, HIWindowAvailability *outAvailability) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIWindowGetScaleMode(WindowRef inWindow, HIWindowScaleMode *outMode, float *outScaleFactor) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIWindowInvalidateShadow(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIWindowFlush(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HIWindowGetProxyFSRef(WindowRef window, FSRef *outRef) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus HIWindowSetProxyFSRef(WindowRef window, const FSRef *inRef) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean HIWindowIsDocumentModalTarget(WindowRef inWindow, WindowRef *outOwner) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef UInt32 HIWindowBackingLocation;

enum {
    kHIWindowBackingLocationDefault = 0,
    kHIWindowBackingLocationVideoMemory = 1,
    kHIWindowBackingLocationMainMemory = 2,
};

typedef UInt32 HIWindowSharingType;

enum {
    kHIWindowSharingNone = 1,
    kHIWindowSharingReadOnly = 2,
    kHIWindowSharingReadWrite = 3,
};

#pragma options align=power
struct HIContentBorderMetrics {
    float top;
    float left;
    float bottom;
    float right;
};
#pragma options align=reset

extern OSStatus HIWindowCreate(WindowClass inClass, const int *inAttributes, const WindowDefSpec *inDefSpec, HICoordinateSpace inSpace, const HIRect *inBounds, WindowRef *outWindow) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowChangeAttributes(WindowRef inWindow, const int *inAttrToSet, const int *inAttrToClear) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean HIWindowTestAttribute(WindowRef inWindow, int inAttr) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean HIWindowIsAttributeAvailable(WindowClass inClass, int inAttr) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

typedef UInt16 WindowRegionCode;

extern OSStatus HIWindowGetBounds(WindowRef inWindow, WindowRegionCode inRegion, HICoordinateSpace inSpace, HIRect *outBounds) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowSetBounds(WindowRef inWindow, WindowRegionCode inRegion, HICoordinateSpace inSpace, const HIRect *inBounds) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowCopyShape(WindowRef inWindow, WindowRegionCode inRegion, HICoordinateSpace inSpace, HIShapeRef *outShape) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowGetAvailablePositioningBounds(CGDirectDisplayID inDisplay, HICoordinateSpace inSpace, HIRect *outAvailableRect) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowCopyAvailablePositioningShape(CGDirectDisplayID inDisplay, HICoordinateSpace inSpace, HIShapeRef *outShape) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowGetGreatestAreaDisplay(WindowRef inWindow, WindowRegionCode inRegion, HICoordinateSpace inSpace, CGDirectDisplayID *outGreatestDisplay, HIRect *outGreatestDisplayRect) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowGetIdealUserState(WindowRef inWindow, HICoordinateSpace inSpace, HIRect *outUserState) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowSetIdealUserState(WindowRef inWindow, HICoordinateSpace inSpace, const HIRect *inUserState) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean HIWindowIsInStandardState(WindowRef inWindow, const HISize *inIdealSize, HICoordinateSpace inSpace, HIRect *outIdealStandardState) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowFindAtLocation(const HIPoint *inLocation, HICoordinateSpace inSpace, WindowRef inStartWindow, OptionBits inOptions, WindowRef *outWindow, WindowPartCode *outWindowPart, HIPoint *outWindowLocation) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowTrackProxyDrag(WindowRef inWindow, EventRef inEvent, DragRef inDrag) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowGetBackingLocation(WindowRef inWindow, HIWindowBackingLocation *outLocation) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowSetBackingLocation(WindowRef inWindow, HIWindowBackingLocation inLocation) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowGetSharingType(WindowRef inWindow, HIWindowSharingType *outType) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowSetSharingType(WindowRef inWindow, HIWindowSharingType inType) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CGWindowID HIWindowGetCGWindowID(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern WindowRef HIWindowFromCGWindowID(CGWindowID inWindowID) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowGetContentBorderThickness(WindowRef inWindow, HIContentBorderMetrics *outBorderThickness) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowSetContentBorderThickness(WindowRef inWindow, const HIContentBorderMetrics *inBorderThickness) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean HIWindowShowsFocus(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus HIWindowCopyDrawers(WindowRef inWindow, CFArrayRef *outDrawers) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSStatus SetWindowKind(WindowRef inWindow, SInt16 inWindowKind) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ItemCount GetWindowRetainCount(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RetainWindow(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ReleaseWindow(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowAlpha(WindowRef inWindow, float inAlpha) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowAlpha(WindowRef inWindow, float *outAlpha) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowModality(WindowRef inWindow, WindowModality inModalKind, WindowRef inUnavailableWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowModality(WindowRef inWindow, WindowModality *outModalKind, WindowRef *outUnavailableWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowActivationScope(WindowRef inWindow, WindowActivationScope inScope) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowActivationScope(WindowRef inWindow, WindowActivationScope *outScope) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowTitleWithCFString(WindowRef inWindow, CFStringRef inString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CopyWindowTitleAsCFString(WindowRef inWindow, CFStringRef *outString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowAlternateTitle(WindowRef inWindow, CFStringRef inTitle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CopyWindowAlternateTitle(WindowRef inWindow, CFStringRef *outTitle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowDefaultButton(WindowRef inWindow, ControlRef inControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowCancelButton(WindowRef inWindow, ControlRef inControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowDefaultButton(WindowRef inWindow, ControlRef *outControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowCancelButton(WindowRef inWindow, ControlRef *outControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowResizeLimits(WindowRef inWindow, HISize *outMinLimits, HISize *outMaxLimits) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SetWindowResizeLimits(WindowRef inWindow, const HISize *inMinLimits, const HISize *inMaxLimits) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus GetWindowStructureWidths(WindowRef inWindow, Rect *outRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowGreatestAreaDevice(WindowRef inWindow, WindowRegionCode inRegion, GDHandle *outGreatestDevice, Rect *outGreatestDeviceRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ConstrainWindowToScreen(WindowRef inWindowRef, WindowRegionCode inRegionCode, WindowConstrainOptions inOptions, const Rect *inScreenRect, Rect *outStructure) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetAvailableWindowPositioningBounds(GDHandle inDevice, Rect *outAvailableRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetAvailableWindowPositioningRegion(GDHandle inDevice, RgnHandle ioRgn) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef UInt32 WindowPositionMethod;

extern OSStatus AutoPositionWindow(WindowRef inWindow, WindowPositionMethod inMethod, WindowRef inRelatedWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean CheckWindowPosition(WindowRef inWindow, WindowRegionCode inRegion, Boolean inAdjust) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Rect * GetWindowStandardState(WindowRef window, Rect *rect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetWindowStandardState(WindowRef window, const Rect *rect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Rect * GetWindowUserState(WindowRef window, Rect *rect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetWindowUserState(WindowRef window, const Rect *rect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsWindowVisible(WindowRef window) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsWindowHilited(WindowRef window) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsWindowActive(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ActivateWindow(WindowRef inWindow, Boolean inActivate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsWindowLatentVisible(WindowRef inWindow, WindowLatentVisibility *outLatentVisible) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern Boolean IsWindowUpdatePending(WindowRef window) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsValidWindowPtr(WindowRef possibleWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowRef GetNextWindow(WindowRef window) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowRef GetPreviousWindow(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern WindowRef ActiveNonFloatingWindow(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowRef GetFrontWindowOfClass(WindowClass inWindowClass, Boolean mustBeVisible) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowRef GetNextWindowOfClass(WindowRef inWindow, WindowClass inWindowClass, Boolean mustBeVisible) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FindWindowOfClass(const Point *where, WindowClass inWindowClass, WindowRef *outWindow, WindowPartCode *outWindowPart) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetIndexedWindow(WindowGroupRef inStartGroup, UInt32 inIndex, WindowGroupContentOptions inOptions, WindowRef *outWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowIndex(WindowRef inWindow, WindowGroupRef inStartGroup, WindowGroupContentOptions inOptions, UInt32 *outIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowRef GetWindowFromPort(CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt16 WindowDefPartCode;

extern OSStatus GetWindowWidgetHilite(WindowRef inWindow, WindowDefPartCode *outHilite) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowPropertyAttributes(WindowRef window, OSType propertyCreator, OSType propertyTag, UInt32 *attributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ChangeWindowPropertyAttributes(WindowRef window, OSType propertyCreator, OSType propertyTag, UInt32 attributesToSet, UInt32 attributesToClear) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt32 WindowTransitionAction;

typedef UInt32 WindowTransitionEffect;

extern OSStatus TransitionWindowWithOptions(WindowRef inWindow, WindowTransitionEffect inEffect, WindowTransitionAction inAction, const HIRect *inBounds, Boolean inAsync, TransitionWindowOptions *inOptions) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TransitionWindowAndParent(WindowRef inWindow, WindowRef inParentWindow, WindowTransitionEffect inEffect, WindowTransitionAction inAction, const Rect *inRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt32 ScrollWindowOptions;

extern OSStatus ScrollWindowRect(WindowRef inWindow, const Rect *inScrollRect, SInt16 inHPixels, SInt16 inVPixels, ScrollWindowOptions inOptions, RgnHandle outExposedRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ScrollWindowRegion(WindowRef inWindow, RgnHandle inScrollRgn, SInt16 inHPixels, SInt16 inVPixels, ScrollWindowOptions inOptions, RgnHandle outExposedRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus EraseWindowRegion(WindowRef inWindow, RgnHandle inRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowHasRoundedCorners(WindowRef inWindow, Boolean inHasRoundedCorners) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

enum {
    kScrollWindowNoOptions = 0,
    kScrollWindowInvalidate = 1 << 0,
    kScrollWindowEraseToPortBackground = 1 << 1,
};

extern OSStatus BeginWindowProxyDrag(WindowRef window, DragReference *outNewDrag, RgnHandle outDragOutlineRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus EndWindowProxyDrag(WindowRef window, DragReference theDrag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TrackWindowProxyFromExistingDrag(WindowRef window, Point startPt, DragReference drag, RgnHandle inDragOutlineRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsWindowPathSelectEvent(WindowRef window, EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowGroup(WindowRef inWindow, WindowGroupRef inNewGroup) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowGroupRef GetWindowGroup(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowGroupRef GetWindowGroupOfClass(WindowClass windowClass) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateWindowGroup(WindowGroupAttributes inAttributes, WindowGroupRef *outGroup) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RetainWindowGroup(WindowGroupRef inGroup) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ReleaseWindowGroup(WindowGroupRef inGroup) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ItemCount GetWindowGroupRetainCount(WindowGroupRef inGroup) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus SetWindowGroupName(WindowGroupRef inGroup, CFStringRef inName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CopyWindowGroupName(WindowGroupRef inGroup, CFStringRef *outName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowGroupAttributes(WindowGroupRef inGroup, WindowGroupAttributes *outAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ChangeWindowGroupAttributes(WindowGroupRef inGroup, WindowGroupAttributes setTheseAttributes, WindowGroupAttributes clearTheseAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowGroupLevel(WindowGroupRef inGroup, SInt32 inLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowGroupLevel(WindowGroupRef inGroup, SInt32 *outLevel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowGroupLevelOfType(WindowGroupRef inGroup, UInt32 inLevelType, CGWindowLevel inLevel) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus GetWindowGroupLevelOfType(WindowGroupRef inGroup, UInt32 inLevelType, CGWindowLevel *outLevel) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus SendWindowGroupBehind(WindowGroupRef inGroup, WindowGroupRef behindGroup) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowGroupRef GetWindowGroupSibling(WindowGroupRef inGroup, Boolean inNextGroup) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowGroupRef GetWindowGroupParent(WindowGroupRef inGroup) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowGroupParent(WindowGroupRef inGroup, WindowGroupRef inNewGroup) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowRef GetWindowGroupOwner(WindowGroupRef inGroup) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowGroupOwner(WindowGroupRef inGroup, WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ItemCount CountWindowGroupContents(WindowGroupRef inGroup, WindowGroupContentOptions inOptions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowGroupContents(WindowGroupRef inGroup, WindowGroupContentOptions inOptions, ItemCount inAllowedItems, ItemCount *outNumItems, void **outItems) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsWindowContainedInGroup(WindowRef inWindow, WindowGroupRef inGroup) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DebugPrintWindowGroup(WindowGroupRef inGroup) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DebugPrintAllWindowGroups(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateStandardWindowMenu(OptionBits inOptions, MenuRef *outMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kWindowMenuIncludeRotate = 1 << 0,
};

extern OSStatus CreateStandardSheet(AlertType alertType, CFStringRef error, CFStringRef explanation, const AlertStdCFStringAlertParamRec *param, EventTargetRef notifyTarget, DialogRef *outSheet) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CloseStandardSheet(DialogRef inSheet, UInt32 inResultCommand) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ShowSheetWindow(WindowRef inSheet, WindowRef inParentWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HideSheetWindow(WindowRef inSheet) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DetachSheetWindow(WindowRef inSheet) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus GetSheetWindowParent(WindowRef inSheet, WindowRef *outParentWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OptionBits GetDrawerPreferredEdge(WindowRef inDrawerWindow) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SetDrawerPreferredEdge(WindowRef inDrawerWindow, OptionBits inEdge) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OptionBits GetDrawerCurrentEdge(WindowRef inDrawerWindow) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern WindowDrawerState GetDrawerState(WindowRef inDrawerWindow) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern WindowRef GetDrawerParent(WindowRef inDrawerWindow) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SetDrawerParent(WindowRef inDrawerWindow, WindowRef inParent) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SetDrawerOffsets(WindowRef inDrawerWindow, float inLeadingOffset, float inTrailingOffset) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus GetDrawerOffsets(WindowRef inDrawerWindow, float *outLeadingOffset, float *outTrailingOffset) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus ToggleDrawer(WindowRef inDrawerWindow) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus OpenDrawer(WindowRef inDrawerWindow, OptionBits inEdge, Boolean inAsync) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus CloseDrawer(WindowRef inDrawerWindow, Boolean inAsync) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SetWindowDockTileMenu(WindowRef inWindow, MenuRef inMenu) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern MenuRef GetWindowDockTileMenu(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus CreateQDContextForCollapsedWindowDockTile(WindowRef inWindow, CGrafPtr *outContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ReleaseQDContextForCollapsedWindowDockTile(WindowRef inWindow, CGrafPtr inContext) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UpdateCollapsedWindowDockTile(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowTransform(WindowRef inWindow, CGAffineTransform *outTransform) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowTransform(WindowRef inWindow, const CGAffineTransform *inTransform) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CGrafPtr GetWindowStructurePort(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern WindowRef GetWindowList(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DisableScreenUpdates(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus EnableScreenUpdates(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowToolbar(WindowRef inWindow, HIToolbarRef *outToolbar) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SetWindowToolbar(WindowRef inWindow, HIToolbarRef inToolbar) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus ShowHideWindowToolbar(WindowRef inWindow, Boolean inShow, Boolean inAnimate) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern Boolean IsWindowToolbarVisible(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIWindowSetBottomBarHeight(WindowRef inWindow, CGFloat inHeight) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIWindowGetBottomBarHeight(WindowRef inWindow, CGFloat *outHeight) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

extern HIPoint * HIGetMousePosition(HICoordinateSpace inSpace, void *inObject, HIPoint *outPoint) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean IsValidWindowClass(WindowClass inClass) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern void ClipAbove(WindowRef window) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PaintOne(WindowRef window, RgnHandle clobberedRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PaintBehind(WindowRef startWindow, RgnHandle clobberedRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CalcVis(WindowRef window) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CalcVisBehind(WindowRef startWindow, RgnHandle clobberedRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIWindowCreateCollapsedDockTileContext(WindowRef inWindow, CGContextRef *outContext, HISize *outContextSize) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIWindowReleaseCollapsedDockTileContext(WindowRef inWindow, CGContextRef inContext) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIWindowConstrain(WindowRef inWindow, WindowRegionCode inRegionCode, WindowConstrainOptions inOptions, HICoordinateSpace inSpace, const HIRect *inScreenBounds, const HISize *inMinimumSize, HIRect *ioBounds) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

typedef UInt32 HIWindowDepth;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
enum {
    kHIWindowDepthInvalid = 0,
    kHIWindowDepth32Bit = 1,
    kHIWindowDepth64Bit = 2,
    kHIWindowDepthFloat = 3,
};
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern OSStatus HIWindowSetColorSpace(WindowRef inWindow, CGColorSpaceRef inColorSpace) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern CGColorSpaceRef HIWindowCopyColorSpace(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern OSStatus HIWindowSetDepth(WindowRef inWindow, HIWindowDepth inDepth) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern HIWindowDepth HIWindowGetDepth(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern Boolean HIWindowIsOnActiveSpace(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
extern OSStatus HIWindowToggleFullScreen(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
extern Boolean HIWindowIsFullScreen(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

enum {
    documentProc = 0,
    dBoxProc = 1,
    plainDBox = 2,
    altDBoxProc = 3,
    noGrowDocProc = 4,
    movableDBoxProc = 5,
    rDocProc = 16,
};

enum {
    dialogKind = 2,
    userKind = 8,
};

enum {
    inDesk = 0,
    inMenuBar = 1,
    inSysWindow = 2,
    inContent = 3,
    inDrag = 4,
    inGrow = 5,
    inGoAway = 6,
};

enum {
    noConstraint = 0,
    hAxisOnly = 1,
    vAxisOnly = 2,
};

enum {
    wDraw = 0,
    wHit = 1,
    wCalcRgns = 2,
    wNew = 3,
    wDispose = 4,
    wGrow = 5,
    wDrawGIcon = 6,
};

enum {
    kWindowMsgDraw = 0,
    kWindowMsgHitTest = 1,
    kWindowMsgCalculateShape = 2,
    kWindowMsgInitialize = 3,
    kWindowMsgCleanUp = 4,
    kWindowMsgDrawGrowOutline = 5,
    kWindowMsgDrawGrowBox = 6,
};

enum {
    wNoHit = 0,
    wInContent = 1,
    wInDrag = 2,
    wInGrow = 3,
    wInGoAway = 4,
};

enum {
    wContentColor = 0,
    wFrameColor = 1,
    wTextColor = 2,
    wHiliteColor = 3,
    wTitleBarColor = 4,
    wHiliteColorLight = 5,
    wHiliteColorDark = 6,
    wTitleBarLight = 7,
    wTitleBarDark = 8,
    wDialogLight = 9,
    wDialogDark = 10,
    wTingeLight = 11,
    wTingeDark = 12,
};

enum {
    deskPatID = 16,
};

struct WStateData {
    Rect userState;
    Rect stdState;
};

enum {
    inZoomIn = 7,
    inZoomOut = 8,
};

enum {
    wInZoomIn = 5,
    wInZoomOut = 6,
};

extern RgnHandle GetGrayRgn(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetWTitle(WindowPtr w, ConstStringPtr t) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetWTitle(WindowPtr w, StringPtr t) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowPtr FrontWindow(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HiliteWindow(WindowPtr w, Boolean flag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void BringToFront(WindowPtr w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SelectWindow(WindowPtr w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ShowHide(WindowPtr w, Boolean flag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HideWindow(WindowPtr w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ShowWindow(WindowPtr w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SendBehind(WindowPtr w, WindowPtr behind) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DrawGrowIcon(WindowPtr w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowPtr NewWindow(void *wst, const Rect *r, ConstStringPtr title, Boolean vis, SInt16 procid, WindowPtr behind, Boolean gaflag, SInt32 rc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowPtr GetNewWindow(SInt16 wid, void *wst, WindowPtr behind) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowPtr NewCWindow(void *storage, const Rect*, ConstStringPtr, Boolean, SInt16, WindowPtr, Boolean, SInt32) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowPtr GetNewCWindow(SInt16, void*, WindowPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeWindow(WindowPtr w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetWRefCon(WindowPtr w, SInt32 data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetWRefCon(WindowPtr w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetWindowPic(WindowPtr w, PicHandle p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern PicHandle GetWindowPic(WindowPtr w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 PinRect(const Rect *r, Point p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 DragTheRgn(RgnHandle rgn, Point startp, const Rect *limit, const Rect *slop, SInt16 axis, ProcPtr proc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 DragGrayRgn(RgnHandle rgn, Point startp, const Rect *limit, const Rect *slop, SInt16 axis, ProcPtr proc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean CheckUpdate(EventRecord *ev) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetWVariant(WindowPtr w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 FindWindow(Point p, WindowPtr *wpp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean TrackBox(WindowPtr wp, Point pt, SInt16 part) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean TrackGoAway(WindowPtr w, Point p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ZoomWindow(WindowPtr wp, SInt16 part, Boolean front) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MoveWindow(WindowPtr wp, SInt16 h, SInt16 v, Boolean front) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DragWindow(WindowPtr wp, Point p, const Rect *rp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GrowWindow(WindowPtr w, Point startp, const Rect *rp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SizeWindow(WindowPtr w, SInt16 width, SInt16 height, Boolean flag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void BeginUpdate(WindowPtr w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void EndUpdate(WindowPtr w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetWindowKind(WindowRef win) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPortWindowPort(WindowRef win) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetWindowPortBounds(WindowRef window, Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CGrafPtr GetWindowPort(WindowRef w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InvalWindowRect(WindowRef w, const Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kWindowTitleBarRgn = 0,
    kWindowTitleTextRgn = 1,
    kWindowCloseBoxRgn = 2,
    kWindowZoomBoxRgn = 3,
    kWindowDragRgn = 5,
    kWindowGrowRgn = 6,
    kWindowCollapseBoxRgn = 7,
    kWindowTitleProxyIconRgn = 8,
    kWindowStructureRgn = 32,
    kWindowContentRgn = 33,
    kWindowUpdateRgn = 34,
    kWindowGlobalPortRgn = 40,
};

enum {
    gestaltWindowMgrAttr = 'wind',
    gestaltWindowMgrPresent = 1,
    gestaltWindowMgrPresentBit = 0,
};

enum {
    kWindowDocumentProc = 1024,
    kWindowGrowDocumentProc = 1025,
    kWindowVertZoomDocumentProc = 1026,
    kWindowVertZoomGrowDocumentProc = 1027,
    kWindowHorizZoomDocumentProc = 1028,
    kWindowHorizZoomGrowDocumentProc = 1029,
    kWindowFullZoomDocumentProc = 1030,
    kWindowFullZoomGrowDocumentProc = 1031,
    kWindowPlainDialogProc = 1040,
    kWindowShadowDialogProc = 1041,
    kWindowModalDialogProc = 1042,
    kWindowMovableModalDialogProc = 1043,
    kWindowAlertProc = 1044,
    kWindowMovableAlertProc = 1045,
    kWindowMovableModalGrowProc = 1046,
    kWindowFloatProc = 1057,
    kWindowFloatGrowProc = 1059,
    kWindowFloatVertZoomProc = 1061,
    kWindowFloatVertZoomGrowProc = 1063,
    kWindowFloatHorizZoomProc = 1065,
    kWindowFloatHorizZoomGrowProc = 1067,
    kWindowFloatFullZoomProc = 1069,
    kWindowFloatFullZoomGrowProc = 1071,
    kWindowFloatSideProc = 1073,
    kWindowFloatSideGrowProc = 1075,
    kWindowFloatSideVertZoomProc = 1077,
    kWindowFloatSideVertZoomGrowProc = 1079,
    kWindowFloatSideHorizZoomProc = 1081,
    kWindowFloatSideHorizZoomGrowProc = 1083,
    kWindowFloatSideFullZoomProc = 1085,
    kWindowFloatSideFullZoomGrowProc = 1087,
    inCollapseBox = 11,
    inProxyIcon = 12,
};

enum {
    kWindowCanGrow = 1,
    kWindowCanZoom = 2,
    kWindowCanCollapse = 4,
    kWindowIsModal = 8,
    kWindowCanGetWindowRegion = 16,
    kWindowIsAlert = 32,
    kWindowHasTitleBar = 64,
    kWindowSupportsDragHilite = 128,
    kWindowSupportsModifiedBit = 256,
    kWindowCanDrawInCurrentPort = 512,
    kWindowCanSetupProxyDragImage = 1024,
    kWindowCanMeasureTitle = 2048,
    kWindowWantsDisposeAtProcessDeath = 4096,
    kWindowSupportsSetGrowImageRegion = 8192,
    kWindowDefSupportsColorGrafPort = 1073741826,
};

typedef UInt32 WindowPaintProcOptions;

typedef OSType PropertyCreator;

typedef OSType PropertyTag;

enum {
    kAlertWindowClass = 1,
    kMovableAlertWindowClass = 2,
    kModalWindowClass = 3,
    kMovableModalWindowClass = 4,
    kFloatingWindowClass = 5,
    kDocumentWindowClass = 6,
    kDesktopWindowClass = 7,
    kWindowNoAttributes = 0,
    kWindowCloseBoxAttribute = 1,
    kWindowHorizontalZoomAttribute = 2,
    kWindowVerticalZoomAttribute = 4,
    kWindowFullZoomAttribute = 6,
    kWindowCollapseBoxAttribute = 8,
    kWindowResizableAttribute = 16,
    kWindowSideTitlebarAttribute = 32,
    kWindowNoUpdatesAttribute = 65536,
    kWindowNoActivatesAttribute = 131072,
    kWindowStandardDocumentAttributes = 31,
    kWindowStandardFloatingAttributes = 9,
    kWindowCenterOnMainScreen = 1,
    kWindowCenterOnParentWindow = 2,
    kWindowCenterOnParentWindowScreen = 3,
    kWindowCascadeOnMainScreen = 4,
    kWindowCascadeOnParentWindow = 5,
    kWindowCascadeOnParentWindowScreen = 6,
    kWindowAlertPositionOnMainScreen = 7,
    kWindowAlertPositionOnParentWindow = 8,
    kWindowAlertPositionOnParentWindowScreen = 9,
    kWindowZoomTransitionEffect = 1,
    kWindowShowTransitionAction = 1,
    kWindowHideTransitionAction = 2,
    kWindowPaintProcOptionsNone = 0,
    kWindowDefaultPosition = 0,
    kWindowCenterMainScreen = 10250,
    kWindowAlertPositionMainScreen = 12298,
    kWindowStaggerMainScreen = 14346,
    kWindowCenterParentWindow = 43018,
    kWindowAlertPositionParentWindow = 45066,
    kWindowStaggerParentWindow = 47114,
    kWindowCenterParentWindowScreen = 26634,
    kWindowAlertPositionParentWindowScreen = 28682,
    kWindowStaggerParentWindowScreen = 30730,
};
#define kAllWindowClasses 0xFFFFFFFFU

enum {
    errCorruptWindowResource = -5606,
};

extern Boolean IsWindowCollapsable(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsWindowCollapsed(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CollapseWindow(WindowRef inWindow, Boolean inCollapseIt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CollapseAllWindows(Boolean inCollapseEm) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowFeatures(WindowRef inWindow, UInt32 *outFeatures) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowRegion(WindowRef inWindow, WindowRegionCode inRegionCode, RgnHandle ioWinRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateNewWindow(WindowClass windowClass, WindowAttributes attributes, const Rect *contentBounds, WindowRef *outWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateWindowFromResource(SInt16 resID, WindowRef *outWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus StoreWindowIntoCollection(WindowRef window, Collection collection) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateWindowFromCollection(Collection collection, WindowRef *outWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowOwnerCount(WindowRef window, UInt32 *outCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CloneWindow(WindowRef window) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowClass(WindowRef window, WindowClass *outClass) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowAttributes(WindowRef window, WindowAttributes *outAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowContentColor(WindowRef window, const RGBColor *color) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowContentColor(WindowRef window, RGBColor *color) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowContentPattern(WindowRef window, PixPatHandle outPixPat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowContentPattern(WindowRef window, PixPatHandle pixPat) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus InvalWindowRgn(WindowRef window, RgnHandle region) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ValidWindowRgn(WindowRef window, RgnHandle region) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ValidWindowRect(WindowRef window, const Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowProxyFSSpec(WindowRef window, const FSSpec *inFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowProxyFSSpec(WindowRef window, FSSpec *outFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowProxyAlias(WindowRef window, AliasHandle alias) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowProxyAlias(WindowRef window, AliasHandle *alias) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowProxyCreatorAndType(WindowRef window, OSType fileCreator, OSType fileType, SInt16 vRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowProxyIcon(WindowRef window, IconRef *outIcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowProxyIcon(WindowRef window, IconRef icon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RemoveWindowProxy(WindowRef window) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TrackWindowProxyDrag(WindowRef window, Point startPt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsWindowModified(WindowRef window) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowModified(WindowRef window, Boolean modified) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsWindowPathSelectClick(WindowRef window, const EventRecord *event) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus WindowPathSelect(WindowRef window, MenuHandle menu, SInt32 *outMenuResult) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HiliteWindowFrameForDrag(WindowRef window, Boolean hilited) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TransitionWindow(WindowRef window, WindowTransitionEffect effect, WindowTransitionAction action, const Rect *rect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MoveWindowStructure(WindowRef window, SInt16 hGlobal, SInt16 vGlobal) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsWindowInStandardState(WindowRef window, Point *idealSize, Rect *idealStandardState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ZoomWindowIdeal(WindowRef window, SInt16 partCode, Point *ioIdealSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowIdealUserState(WindowRef window, Rect *userState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowIdealUserState(WindowRef window, Rect *userState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean ResizeWindow(WindowRef window, Point startPoint, const Rect *sizeConstraints, Rect *newContentRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowBounds(WindowRef window, WindowRegionCode regionCode, Rect *globalBounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowBounds(WindowRef window, WindowRegionCode regionCode, const Rect *globalBounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RepositionWindow(WindowRef window, WindowRef parentWindow, WindowPositionMethod method) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowProperty(WindowRef window, PropertyCreator propertyCreator, PropertyTag propertyTag, UInt32 bufferSize, UInt32 *actualSize, void *propertyBuffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetWindowPropertySize(WindowRef window, PropertyCreator creator, PropertyTag tag, UInt32 *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowProperty(WindowRef window, PropertyCreator propertyCreator, PropertyTag propertyTag, UInt32 propertySize, void *propertyBuffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RemoveWindowProperty(WindowRef window, PropertyCreator propertyCreator, PropertyTag propertyTag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ShowFloatingWindows(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HideFloatingWindows(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean AreFloatingWindowsVisible(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowRef FrontNonFloatingWindow(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __MACWINDOWS__ */
