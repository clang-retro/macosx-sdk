/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/CarbonEvents*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __CARBONEVENTS__
#define __CARBONEVENTS__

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
#include <HIToolbox/Events.h>
#include <HIToolbox/Menus.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct HICommand HICommand;
typedef struct HICommandExtended HICommandExtended;
typedef struct MouseTrackingRegionID MouseTrackingRegionID;
typedef struct TabletPointRec TabletPointRec;

enum {
    kEventClassMouse = 'mous',
    kEventClassKeyboard = 'keyb',
    kEventClassTextInput = 'text',
    kEventClassApplication = 'appl',
    kEventClassAppleEvent = 'eppc',
    kEventClassMenu = 'menu',
    kEventClassWindow = 'wind',
    kEventClassControl = 'cntl',
    kEventClassCommand = 'cmds',
    kEventClassTablet = 'tblt',
    kEventClassVolume = 'vol ',
    kEventClassAppearance = 'appm',
    kEventClassService = 'serv',
    kEventClassToolbar = 'tbar',
    kEventClassToolbarItem = 'tbit',
    kEventClassAccessibility = 'acce',
};

enum {
    kEventMouseDown = 1,
    kEventMouseUp = 2,
    kEventMouseMoved = 5,
    kEventMouseDragged = 6,
    kEventMouseEntered = 8,
    kEventMouseExited = 9,
    kEventMouseWheelMoved = 10,
};

enum {
    kEventRawKeyDown = 1,
    kEventRawKeyRepeat = 2,
    kEventRawKeyUp = 3,
    kEventRawKeyModifiersChanged = 4,
    kEventHotKeyPressed = 5,
    kEventHotKeyReleased = 6,
};

enum {
    kEventTextInputUpdateActiveInputArea = 1,
    kEventTextInputUnicodeForKeyEvent = 2,
    kEventTextInputOffsetToPos = 3,
    kEventTextInputPosToOffset = 4,
    kEventTextInputShowHideBottomWindow = 5,
    kEventTextInputGetSelectedText = 6,
    kEventTextInputUnicodeText = 7,
};

enum {
    kEventAppActivated = 1,
    kEventAppDeactivated = 2,
    kEventAppQuit = 3,
    kEventAppLaunchNotification = 4,
    kEventAppLaunched = 5,
    kEventAppTerminated = 6,
    kEventAppFrontSwitched = 7,
    kEventAppHidden = 107,
    kEventAppShown = 108,
    kEventAppSystemUIModeChanged = 109,
};

enum {
    kEventAppleEvent = 1,
};

enum {
    kEventCommandProcess = 1,
    kEventCommandUpdateStatus = 2,
};

enum {
    kEventWindowUpdate = 1,
    kEventWindowDrawContent = 2,
    kEventWindowActivated = 5,
    kEventWindowDeactivated = 6,
    kEventWindowGetClickActivation = 7,
    kEventWindowShowing = 22,
    kEventWindowHiding = 23,
    kEventWindowShown = 24,
    kEventWindowHidden = 25,
    kEventWindowBoundsChanging = 26,
    kEventWindowBoundsChanged = 27,
    kEventWindowResizeStarted = 28,
    kEventWindowResizeCompleted = 29,
    kEventWindowDragStarted = 30,
    kEventWindowDragCompleted = 31,
    kEventWindowClickDragRgn = 32,
    kEventWindowClickResizeRgn = 33,
    kEventWindowClickCollapseRgn = 34,
    kEventWindowClickCloseRgn = 35,
    kEventWindowClickZoomRgn = 36,
    kEventWindowClickContentRgn = 37,
    kEventWindowClickProxyIconRgn = 38,
    kEventWindowCursorChange = 40,
    kEventWindowClickToolbarButtonRgn = 41,
    kEventWindowClickStructureRgn = 42,
    kEventWindowCollapse = 66,
    kEventWindowCollapsed = 67,
    kEventWindowCollapseAll = 68,
    kEventWindowExpand = 69,
    kEventWindowExpanded = 70,
    kEventWindowExpandAll = 71,
    kEventWindowClose = 72,
    kEventWindowClosed = 73,
    kEventWindowCloseAll = 74,
    kEventWindowZoom = 75,
    kEventWindowZoomed = 76,
    kEventWindowZoomAll = 77,
    kEventWindowContextualMenuSelect = 78,
    kEventWindowPathSelect = 79,
    kEventWindowGetIdealSize = 80,
    kEventWindowGetMinimumSize = 81,
    kEventWindowGetMaximumSize = 82,
    kEventWindowConstrain = 83,
    kEventWindowHandleContentClick = 85,
    kEventWindowProxyBeginDrag = 128,
    kEventWindowProxyEndDrag = 129,
    kEventWindowToolbarSwitchMode = 150,
    kEventWindowFocusAcquired = 200,
    kEventWindowFocusRelinquish = 201,
    kEventWindowDrawerOpening = 220,
    kEventWindowDrawerOpened = 221,
    kEventWindowDrawerClosing = 222,
    kEventWindowDrawerClosed = 223,
    kEventWindowDrawFrame = 1000,
    kEventWindowDrawPart = 1001,
    kEventWindowGetRegion = 1002,
    kEventWindowHitTest = 1003,
    kEventWindowInit = 1004,
    kEventWindowDispose = 1005,
    kEventWindowDragHilite = 1006,
    kEventWindowModified = 1007,
    kEventWindowSetupProxyDragImage = 1008,
    kEventWindowStateChanged = 1009,
    kEventWindowMeasureTitle = 1010,
    kEventWindowDrawGrowBox = 1011,
    kEventWindowGetGrowImageRegion = 1012,
    kEventWindowPaint = 1013,
};

enum {
    kEventMenuBeginTracking = 1,
    kEventMenuEndTracking = 2,
    kEventMenuChangeTrackingMode = 3,
    kEventMenuOpening = 4,
    kEventMenuClosed = 5,
    kEventMenuTargetItem = 6,
    kEventMenuMatchKey = 7,
    kEventMenuEnableItems = 8,
    kEventMenuPopulate = 9,
    kEventMenuMeasureItemWidth = 100,
    kEventMenuMeasureItemHeight = 101,
    kEventMenuDrawItem = 102,
    kEventMenuDrawItemContent = 103,
    kEventMenuDispose = 1001,
};

enum {
    kEventControlInitialize = 1000,
    kEventControlDispose = 1001,
    kEventControlGetOptimalBounds = 1003,
    kEventControlHit = 1,
    kEventControlSimulateHit = 2,
    kEventControlHitTest = 3,
    kEventControlDraw = 4,
    kEventControlApplyBackground = 5,
    kEventControlApplyTextColor = 6,
    kEventControlSetFocusPart = 7,
    kEventControlGetFocusPart = 8,
    kEventControlActivate = 9,
    kEventControlDeactivate = 10,
    kEventControlSetCursor = 11,
    kEventControlContextualMenuClick = 12,
    kEventControlClick = 13,
    kEventControlGetNextFocusCandidate = 14,
    kEventControlGetAutoToggleValue = 15,
    kEventControlInterceptSubviewClick = 16,
    kEventControlGetClickActivation = 17,
    kEventControlTrack = 51,
    kEventControlGetScrollToHereStartPoint = 52,
    kEventControlGetIndicatorDragConstraint = 53,
    kEventControlIndicatorMoved = 54,
    kEventControlGhostingFinished = 55,
    kEventControlGetActionProcPart = 56,
    kEventControlGetPartRegion = 101,
    kEventControlGetPartBounds = 102,
    kEventControlSetData = 103,
    kEventControlGetData = 104,
    kEventControlGetSizeConstraints = 105,
    kEventControlValueFieldChanged = 151,
    kEventControlAddedSubControl = 152,
    kEventControlRemovingSubControl = 153,
    kEventControlBoundsChanged = 154,
    kEventControlTitleChanged = 158,
    kEventControlOwningWindowChanged = 159,
    kEventControlHiliteChanged = 160,
    kEventControlEnabledStateChanged = 161,
    kEventControlArbitraryMessage = 201,
};

enum {
    kEventParamDirectObject = '----',
    kEventParamWindowRef = 'wind',
    kEventParamGrafPort = 'graf',
    kEventParamMenuRef = 'menu',
    kEventParamEventRef = 'evnt',
    kEventParamControlRef = 'ctrl',
    kEventParamRgnHandle = 'rgnh',
    kEventParamEnabled = 'enab',
    kEventParamDimensions = 'dims',
    kEventParamAvailableBounds = 'avlb',
    kEventParamAEEventID = 'evti',
    kEventParamAEEventClass = 'evcl',
    kEventParamCGContextRef = 'cntx',
    kEventParamDeviceDepth = 'devd',
    kEventParamDeviceColor = 'devc',
    kEventParamMutableArray = 'marr',
    kEventParamResult = 'ansr',
    kEventParamMinimumSize = 'mnsz',
    kEventParamMaximumSize = 'mxsz',
    kEventParamAttributes = 'attr',
    kEventParamReason = 'why?',
    kEventParamTransactionID = 'trns',
    kEventParamGDevice = 'gdev',
    kEventParamIndex = 'indx',
    kEventParamUserData = 'usrd',
    kEventParamShape = 'shap',
};

enum {
    kEventParamMouseLocation = 'mloc',
    kEventParamWindowMouseLocation = 'wmou',
    kEventParamMouseButton = 'mbtn',
    kEventParamClickCount = 'ccnt',
    kEventParamMouseWheelAxis = 'mwax',
    kEventParamMouseWheelDelta = 'mwdl',
    kEventParamMouseDelta = 'mdta',
    kEventParamMouseChord = 'chor',
    kEventParamTabletEventType = 'tblt',
    kEventParamMouseTrackingRef = 'mtrf',
    kEventParamKeyCode = 'kcod',
    kEventParamKeyMacCharCodes = 'kchr',
    kEventParamKeyModifiers = 'kmod',
    kEventParamKeyUnicodes = 'kuni',
    kEventParamKeyboardType = 'kbdt',
    kEventParamHICommand = 'hcmd',
    kEventParamCurrentBounds = 'crct',
    kEventParamOriginalBounds = 'orct',
    kEventParamPreviousBounds = 'prct',
    kEventParamWindowPartCode = 'wpar',
    kEventParamWindowRegionCode = 'wshp',
    kEventParamControlPart = 'cprt',
    kEventParamControlAction = 'caup',
    kEventParamTextInputSendText = 'tstx',
    kEventParamTextInputSendKeyboardEvent = 'tske',
    kEventParamTextInputSendComponentInstance = 'tsci',
    kEventParamTextInputSendRefCon = 'tsrc',
    kEventParamProcessID = 'psn ',
    kEventParamLaunchRefCon = 'lref',
    kEventParamLaunchErr = 'err ',
    kEventParamPostTarget = 'ptrg',
    kEventParamPostOptions = 'popt',
    kEventParamMenuItemIndex = 'item',
    kEventParamMenuCommand = 'mcmd',
    kEventParamMenuFirstOpen = '1sto',
    kEventParamMenuContext = 'mctx',
};

enum {
    typeWindowRef = 'wind',
    typeGrafPtr = 'graf',
    typeGWorldPtr = 'gwld',
    typeMenuRef = 'menu',
    typeControlRef = 'ctrl',
    typeCollection = 'cltn',
    typeQDRgnHandle = 'rgnh',
    typeOSStatus = 'osst',
    typeCFIndex = 'cfix',
    typeCGContextRef = 'cntx',
    typeHIPoint = 'hipt',
    typeHISize = 'hisz',
    typeHIRect = 'hirc',
    typeHIShapeRef = 'shap',
    typeVoidPtr = 'void',
    typeGDHandle = 'gdev',
    typeMouseButton = 'mbtn',
    typeMouseWheelAxis = 'mwax',
    typeHICommand = 'hcmd',
    typeWindowRegionCode = 'wshp',
    typeWindowDefPartCode = 'wdpt',
    typeClickActivationResult = 'clac',
    typeControlPartCode = 'cprt',
    typeEventHotKeyID = 'hkid',
    typeCFStringRef = 'cfst',
    typeCFMutableStringRef = 'cfms',
    typeCFArrayRef = 'cfar',
    typeCFMutableArrayRef = 'cfma',
    typeCFDictionaryRef = 'cfdc',
    typeCFMutableDictionaryRef = 'cfmd',
    typeCFTypeRef = 'cfty',
    typeEventRef = 'evrf',
    typeMenuItemIndex = 'midx',
    typeMenuCommand = 'mcmd',
    typeMouseTrackingRef = 'mtrf',
    typeMenuEventOptions = 'meop',
    typeEventTargetRef = 'etrg',
    typeHIObjectRef = 'hobj',
};

typedef UInt16 EventMouseButton;

enum {
    kEventMouseButtonPrimary = 1,
    kEventMouseButtonSecondary = 2,
    kEventMouseButtonTertiary = 3,
};

typedef UInt16 EventMouseWheelAxis;

enum {
    kEventMouseWheelAxisX = 0,
    kEventMouseWheelAxisY = 1,
};

typedef UInt16 MouseTrackingResult;

enum {
    kMouseTrackingMouseDown = 1,
    kMouseTrackingMouseUp = 2,
    kMouseTrackingMouseExited = 3,
    kMouseTrackingMouseEntered = 4,
    kMouseTrackingMouseDragged = 5,
    kMouseTrackingKeyModifiersChanged = 6,
    kMouseTrackingUserCancelled = 7,
    kMouseTrackingTimedOut = 8,
    kMouseTrackingMouseMoved = 9,
};

enum {
    kHICommandFromMenu = 1 << 0,
    kHICommandFromControl = 1 << 1,
    kHICommandFromWindow = 1 << 2,
};

struct HICommand {
    UInt32 attributes;
    UInt32 commandID;
    struct {
        MenuRef menuRef;
        MenuItemIndex menuItemIndex;
    } menu;
};

struct HICommandExtended {
    UInt32 attributes;
    UInt32 commandID;
    union {
        ControlRef control;
        WindowRef window;
        struct {
            MenuRef menuRef;
            MenuItemIndex menuItemIndex;
        } menu;
    } source;
};

extern EventTargetRef GetWindowEventTarget(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventTargetRef GetControlEventTarget(ControlRef inControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventTargetRef GetMenuEventTarget(MenuRef inMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventTargetRef GetApplicationEventTarget(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventTargetRef GetUserFocusEventTarget(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventTargetRef GetEventDispatcherTarget(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventTargetRef GetEventMonitorTarget(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#define InstallApplicationEventHandler(h, n, l, u, r) InstallEventHandler(GetApplicationEventTarget(), (h), (n), (l), (u), (r))

#define InstallWindowEventHandler(t, h, n, l, u, r) InstallEventHandler(GetWindowEventTarget(t), (h), (n), (l), (u), (r))

#define InstallControlEventHandler(t, h, n, l, u, r) InstallEventHandler(GetControlEventTarget(t), (h), (n), (l), (u), (r))

#define InstallMenuEventHandler(t, h, n, l, u, r) InstallEventHandler(GetMenuEventTarget(t), (h), (n), (l), (u), (r))

extern void RunApplicationEventLoop(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void QuitApplicationEventLoop(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RunAppModalLoopForWindow(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus QuitAppModalLoopForWindow(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus BeginAppModalStateForWindow(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus EndAppModalStateForWindow(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetUserFocusWindow(WindowRef inWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowRef GetUserFocusWindow(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ProcessHICommand(const HICommand *inCommand) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean ConvertEventRefToEventRecord(EventRef inEvent, EventRecord *outEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsEventInMask(EventRef inEvent, EventMask inMask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern EventTime GetLastUserEventTime(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsMouseCoalescingEnabled(void) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus SetMouseCoalescingEnabled(Boolean inNewState, Boolean *outOldState) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus TrackMouseLocation(GrafPtr inPort, Point *outPt, MouseTrackingResult *outResult) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TrackMouseLocationWithOptions(GrafPtr inPort, OptionBits inOptions, EventTimeout inTimeout, Point *outPt, UInt32 *outModifiers, MouseTrackingResult *outResult) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TrackMouseRegion(GrafPtr inPort, RgnHandle inRegion, Boolean *ioWasInRgn, MouseTrackingResult *outResult) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsUserCancelEventRef(EventRef event) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean CheckEventQueueForUserCancel(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetGlobalMouse(Point *globalMouse) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kHICommandOK = 'ok  ',
    kHICommandCancel = 'not!',
    kHICommandQuit = 'quit',
    kHICommandUndo = 'undo',
    kHICommandRedo = 'redo',
    kHICommandCut = 'cut ',
    kHICommandCopy = 'copy',
    kHICommandPaste = 'past',
    kHICommandClear = 'clea',
    kHICommandSelectAll = 'sall',
    kHICommandHide = 'hide',
    kHICommandHideOthers = 'hido',
    kHICommandShowAll = 'shal',
    kHICommandPreferences = 'pref',
    kHICommandZoomWindow = 'zoom',
    kHICommandMinimizeWindow = 'mini',
    kHICommandMinimizeAll = 'mina',
    kHICommandMaximizeWindow = 'maxi',
    kHICommandMaximizeAll = 'maxa',
    kHICommandArrangeInFront = 'frnt',
    kHICommandBringAllToFront = 'bfrt',
    kHICommandWindowListSeparator = 'wldv',
    kHICommandWindowListTerminator = 'wlst',
    kHICommandSelectWindow = 'swin',
    kHICommandRotateWindowsForward = 'rotw',
    kHICommandRotateWindowsBackward = 'rotb',
    kHICommandRotateFloatingWindowsForward = 'rtfw',
    kHICommandRotateFloatingWindowsBackward = 'rtfb',
    kHICommandAbout = 'abou',
    kHICommandNew = 'new ',
    kHICommandOpen = 'open',
    kHICommandClose = 'clos',
    kHICommandSave = 'save',
    kHICommandSaveAs = 'svas',
    kHICommandRevert = 'rvrt',
    kHICommandPrint = 'prnt',
    kHICommandPageSetup = 'page',
    kHICommandAppHelp = 'ahlp',
};

typedef struct OpaqueMouseTrackingRef *MouseTrackingRef;

typedef UInt32 MouseTrackingOptions;

enum {
    kMouseTrackingOptionsLocalClip = 0,
    kMouseTrackingOptionsGlobalClip = 1,
    kMouseTrackingOptionsStandard = 0,
};

#if !__LP64__
struct MouseTrackingRegionID {
    OSType signature;
    SInt32 id;
};
#endif

extern OSStatus CreateMouseTrackingRegion(WindowRef inWindow, RgnHandle inRegion, RgnHandle inClip, MouseTrackingOptions inOptions, MouseTrackingRegionID inID, void *inRefCon, EventTargetRef inTargetToNotify, MouseTrackingRef *outTrackingRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RetainMouseTrackingRegion(MouseTrackingRef inMouseRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ReleaseMouseTrackingRegion(MouseTrackingRef inMouseRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ChangeMouseTrackingRegion(MouseTrackingRef inMouseRef, RgnHandle inRegion, RgnHandle inClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ClipMouseTrackingRegion(MouseTrackingRef inMouseRef, RgnHandle inRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMouseTrackingRegionID(MouseTrackingRef inMouseRef, MouseTrackingRegionID *outID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMouseTrackingRegionRefCon(MouseTrackingRef inMouseRef, void **outRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MoveMouseTrackingRegion(MouseTrackingRef inMouseRef, SInt16 deltaH, SInt16 deltaV, RgnHandle inClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetMouseTrackingRegionEnabled(MouseTrackingRef inMouseRef, Boolean inEnabled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ClipWindowMouseTrackingRegions(WindowRef inWindow, OSType inSignature, RgnHandle inClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MoveWindowMouseTrackingRegions(WindowRef inWindow, OSType inSignature, SInt16 deltaH, SInt16 deltaV, RgnHandle inClip) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetWindowMouseTrackingRegionsEnabled(WindowRef inWindow, OSType inSignature, Boolean inEnabled) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ReleaseWindowMouseTrackingRegions(WindowRef inWindow, OSType inSignature) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kMouseParamsSticky = 'stic',
    kMouseParamsDragInitiation = 'drag',
    kMouseParamsClickAndHold = 'clhd',
    kMouseParamsProxyIcon = 'prxy',
};

extern OSStatus HIMouseTrackingGetParameters(OSType inSelector, EventTime *outTime, HISize *outDistance) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus EnableSecureEventInput(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus DisableSecureEventInput(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean IsSecureEventInputEnabled(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef struct OpaqueToolboxObjectClassRef *ToolboxObjectClassRef;

extern OSStatus RegisterToolboxObjectClass(CFStringRef inClassID, ToolboxObjectClassRef inBaseClass, UInt32 inNumEvents, const EventTypeSpec *inEventList, EventHandlerUPP inEventHandler, void *inEventHandlerData, ToolboxObjectClassRef *outClassRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UnregisterToolboxObjectClass(ToolboxObjectClassRef inClassRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kEventTabletPoint = 1,
    kEventTabletProximity = 2,
    kEventTabletPointer = 1,
};

enum {
    kEventParamTabletPointRec = 'tbrc',
    kEventParamTabletProximityRec = 'tbpx',
    typeTabletPointRec = 'tbrc',
    typeTabletProximityRec = 'tbpx',
    kEventParamTabletPointerRec = 'tbrc',
    typeTabletPointerRec = 'tbrc',
};

struct TabletPointRec {
    SInt32 absX;
    SInt32 absY;
    SInt32 absZ;
    UInt16 buttons;
    UInt16 pressure;
    SInt16 tiltX;
    SInt16 tiltY;
    UInt16 rotation;
    SInt16 tangentialPressure;
    UInt16 deviceID;
    SInt16 vendor1;
    SInt16 vendor2;
    SInt16 vendor3;
};

typedef TabletPointRec TabletPointerRec;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __CARBONEVENTS__ */
