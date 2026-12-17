/*
 * NSWindow.h: the windows of an application.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <AppKit/NSResponder.h>
#import <AppKit/NSGraphics.h>
#import <Foundation/NSGeometry.h>
#import <ApplicationServices/ApplicationServices.h>

@class NSColor, NSDate, NSEvent, NSImage, NSScreen, NSView, NSGraphicsContext, NSString, NSNotification, NSButton,
    NSPasteboard;

/* The style of a window: its title bar and its border. */
enum {
	NSBorderlessWindowMask = 0,
	NSTitledWindowMask = 1 << 0,
	NSClosableWindowMask = 1 << 1,
	NSMiniaturizableWindowMask = 1 << 2,
	NSResizableWindowMask = 1 << 3,
	NSTexturedBackgroundWindowMask = 1 << 8,
	NSUnifiedTitleAndToolbarWindowMask = 1 << 12
};

/* The levels of the windows. A window shows above the windows of a lower
 * level. */
#define NSNormalWindowLevel kCGNormalWindowLevel
#define NSFloatingWindowLevel kCGFloatingWindowLevel
#define NSSubmenuWindowLevel kCGTornOffMenuWindowLevel
#define NSTornOffMenuWindowLevel kCGTornOffMenuWindowLevel
#define NSMainMenuWindowLevel kCGMainMenuWindowLevel
#define NSStatusWindowLevel kCGStatusWindowLevel
#define NSModalPanelWindowLevel kCGModalPanelWindowLevel
#define NSPopUpMenuWindowLevel kCGPopUpMenuWindowLevel
#define NSScreenSaverWindowLevel kCGScreenSaverWindowLevel

/* A window. */
@interface NSWindow : NSResponder {
@private
	void *_retro_NSWindow_reserved[31];
}
+ (NSRect)frameRectForContentRect:(NSRect)cRect styleMask:(unsigned int)aStyle;
+ (NSRect)contentRectForFrameRect:(NSRect)fRect styleMask:(unsigned int)aStyle;
- (id)initWithContentRect:(NSRect)contentRect styleMask:(unsigned int)aStyle backing:(NSBackingStoreType)bufferingType
		    defer:(BOOL)flag;
- (id)initWithContentRect:(NSRect)contentRect styleMask:(unsigned int)aStyle backing:(NSBackingStoreType)bufferingType
		    defer:(BOOL)flag screen:(NSScreen *)screen;
- (NSString *)title;
- (void)setTitle:(NSString *)aString;
- (void)setContentView:(NSView *)aView;
- (id)contentView;
- (void)setDelegate:(id)anObject;
- (id)delegate;
- (int)windowNumber;
- (unsigned int)styleMask;
- (NSRect)frame;
- (void)setFrame:(NSRect)frameRect display:(BOOL)flag;
- (void)setFrame:(NSRect)frameRect display:(BOOL)displayFlag animate:(BOOL)animateFlag;
- (void)setFrameOrigin:(NSPoint)aPoint;
- (void)setFrameTopLeftPoint:(NSPoint)aPoint;
- (void)setContentSize:(NSSize)aSize;
- (void)center;
- (void)setMinSize:(NSSize)size;
- (void)setMaxSize:(NSSize)size;
- (void)useOptimizedDrawing:(BOOL)flag;
- (void)disableFlushWindow;
- (void)enableFlushWindow;
- (void)flushWindow;
- (void)flushWindowIfNeeded;
- (void)setViewsNeedDisplay:(BOOL)flag;
- (BOOL)viewsNeedDisplay;
- (void)displayIfNeeded;
- (void)display;
- (void)setAutodisplay:(BOOL)flag;
- (BOOL)isAutodisplay;
- (BOOL)makeFirstResponder:(NSResponder *)aResponder;
- (NSResponder *)firstResponder;
- (void)close;
- (void)setReleasedWhenClosed:(BOOL)flag;
- (BOOL)isReleasedWhenClosed;
- (void)miniaturize:(id)sender;
- (void)deminiaturize:(id)sender;
- (BOOL)isZoomed;
- (void)zoom:(id)sender;
- (BOOL)isMiniaturized;
- (void)setBackgroundColor:(NSColor *)color;
- (NSColor *)backgroundColor;
- (void)setHasShadow:(BOOL)hasShadow;
- (BOOL)hasShadow;
- (void)setAlphaValue:(float)windowAlpha;
- (float)alphaValue;
- (void)setOpaque:(BOOL)isOpaque;
- (BOOL)isOpaque;
- (void)setIgnoresMouseEvents:(BOOL)flag;
- (BOOL)ignoresMouseEvents;
- (void)setAcceptsMouseMovedEvents:(BOOL)flag;
- (BOOL)acceptsMouseMovedEvents;
- (NSPoint)convertBaseToScreen:(NSPoint)aPoint;
- (NSPoint)convertScreenToBase:(NSPoint)aPoint;
- (NSPoint)mouseLocationOutsideOfEventStream;
- (void)performClose:(id)sender;
- (void)performMiniaturize:(id)sender;
- (void)performZoom:(id)sender;
- (void)orderOut:(id)sender;
- (void)orderBack:(id)sender;
- (void)orderFront:(id)sender;
- (void)orderWindow:(NSWindowOrderingMode)place relativeTo:(int)otherWin;
- (void)orderFrontRegardless;
- (void)makeKeyAndOrderFront:(id)sender;
- (void)makeKeyWindow;
- (void)makeMainWindow;
- (void)becomeKeyWindow;
- (void)resignKeyWindow;
- (void)becomeMainWindow;
- (void)resignMainWindow;
- (BOOL)canBecomeKeyWindow;
- (BOOL)canBecomeMainWindow;
- (BOOL)isKeyWindow;
- (BOOL)isMainWindow;
- (BOOL)isVisible;
- (void)setLevel:(int)newLevel;
- (int)level;
- (void)sendEvent:(NSEvent *)theEvent;
- (NSEvent *)currentEvent;
- (NSEvent *)nextEventMatchingMask:(unsigned int)mask;
- (NSEvent *)nextEventMatchingMask:(unsigned int)mask untilDate:(NSDate *)expiration inMode:(NSString *)mode
			 dequeue:(BOOL)deqFlag;
- (void)postEvent:(NSEvent *)event atStart:(BOOL)flag;
- (NSScreen *)screen;
- (NSGraphicsContext *)graphicsContext;
- (void)invalidateCursorRectsForView:(NSView *)aView;
- (void)setHidesOnDeactivate:(BOOL)flag;
- (BOOL)hidesOnDeactivate;
- (void)setMiniwindowImage:(NSImage *)image;
- (void)setMiniwindowTitle:(NSString *)title;
- (void)registerForDraggedTypes:(NSArray *)newTypes;
- (void)unregisterDraggedTypes;
@end

/* The messages that a window sends to its delegate. */
@interface NSObject (NSWindowNotifications)
- (void)windowDidBecomeKey:(NSNotification *)notification;
- (void)windowDidResignKey:(NSNotification *)notification;
- (void)windowDidBecomeMain:(NSNotification *)notification;
- (void)windowDidResignMain:(NSNotification *)notification;
- (void)windowDidResize:(NSNotification *)notification;
- (void)windowDidMove:(NSNotification *)notification;
- (void)windowWillClose:(NSNotification *)notification;
- (BOOL)windowShouldClose:(id)sender;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1040
/* The default sizes of an icon and of a token (Mac OS X 10.0 to 10.3). */
APPKIT_EXTERN NSSize NSIconSize;
APPKIT_EXTERN NSSize NSTokenSize;
#endif

APPKIT_EXTERN NSString *NSWindowDidBecomeKeyNotification;
APPKIT_EXTERN NSString *NSWindowDidResignKeyNotification;
APPKIT_EXTERN NSString *NSWindowDidBecomeMainNotification;
APPKIT_EXTERN NSString *NSWindowDidResignMainNotification;
APPKIT_EXTERN NSString *NSWindowDidResizeNotification;
APPKIT_EXTERN NSString *NSWindowDidMoveNotification;
APPKIT_EXTERN NSString *NSWindowWillCloseNotification;
APPKIT_EXTERN NSString *NSWindowWillMiniaturizeNotification;
APPKIT_EXTERN NSString *NSWindowDidMiniaturizeNotification;
APPKIT_EXTERN NSString *NSWindowDidDeminiaturizeNotification;
APPKIT_EXTERN NSString *NSWindowDidUpdateNotification;
APPKIT_EXTERN NSString *NSWindowDidChangeScreenNotification;
APPKIT_EXTERN NSString *NSWindowDidExposeNotification;
APPKIT_EXTERN NSString *NSWindowWillMoveNotification;
APPKIT_EXTERN NSString *NSWindowWillBeginSheetNotification AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
APPKIT_EXTERN NSString *NSWindowDidEndSheetNotification AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
APPKIT_EXTERN NSString *NSWindowDidChangeScreenProfileNotification AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Posted before and after a live resize of a window (10.6). */
APPKIT_EXTERN NSString *const NSWindowWillStartLiveResizeNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSWindowDidEndLiveResizeNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Posted when a window enters or exits full screen mode (10.7). */
APPKIT_EXTERN NSString *const NSWindowWillEnterFullScreenNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
APPKIT_EXTERN NSString *const NSWindowDidEnterFullScreenNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
APPKIT_EXTERN NSString *const NSWindowWillExitFullScreenNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
APPKIT_EXTERN NSString *const NSWindowDidExitFullScreenNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Posted when a window enters or exits the version browser (10.7). */
APPKIT_EXTERN NSString *const NSWindowWillEnterVersionBrowserNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
APPKIT_EXTERN NSString *const NSWindowDidEnterVersionBrowserNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
APPKIT_EXTERN NSString *const NSWindowWillExitVersionBrowserNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
APPKIT_EXTERN NSString *const NSWindowDidExitVersionBrowserNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* Posted when the scale factor or the color space of the backing store
   of a window changes (10.8 and later). */
APPKIT_EXTERN NSString *const NSWindowDidChangeBackingPropertiesNotification AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSBackingPropertyOldScaleFactorKey AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
APPKIT_EXTERN NSString *const NSBackingPropertyOldColorSpaceKey AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1090
#import <AppKit/NSAppearance.h>

/* A window has an appearance (10.9 and later). */
@interface NSWindow (NSAppearanceCustomization) <NSAppearanceCustomization>
@end
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
/* The content view fills the whole window, also below the title bar
   (10.10 and later). */
enum {
	NSFullSizeContentViewWindowMask = 1 << 15
};

/* Whether the window shows its title (10.10 and later). */
enum {
	NSWindowTitleVisible = 0,
	NSWindowTitleHidden = 1
};
typedef NSInteger NSWindowTitleVisibility;

/* The title bar of a window (10.10 and later). */
@interface NSWindow (NSTitlebar)
- (NSWindowTitleVisibility)titleVisibility;
- (void)setTitleVisibility:(NSWindowTitleVisibility)titleVisibility;
- (BOOL)titlebarAppearsTransparent;
- (void)setTitlebarAppearsTransparent:(BOOL)flag;
@end
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101200
/* The names of 10.12 for the style mask bits. */
enum {
	NSWindowStyleMaskBorderless = 0,
	NSWindowStyleMaskTitled = 1 << 0,
	NSWindowStyleMaskClosable = 1 << 1,
	NSWindowStyleMaskMiniaturizable = 1 << 2,
	NSWindowStyleMaskResizable = 1 << 3,
	NSWindowStyleMaskTexturedBackground = 1 << 8,
	NSWindowStyleMaskUnifiedTitleAndToolbar = 1 << 12,
	NSWindowStyleMaskFullScreen = 1 << 14,
	NSWindowStyleMaskFullSizeContentView = 1 << 15,
	NSWindowStyleMaskUtilityWindow = 1 << 4,
	NSWindowStyleMaskDocModalWindow = 1 << 6,
	NSWindowStyleMaskNonactivatingPanel = 1 << 7,
	NSWindowStyleMaskHUDWindow = 1 << 13
};
typedef NSUInteger NSWindowStyleMask;

/* How a window joins the tabs of other windows (10.12 and later). */
enum {
	NSWindowTabbingModeAutomatic = 0,
	NSWindowTabbingModePreferred = 1,
	NSWindowTabbingModeDisallowed = 2
};
typedef NSInteger NSWindowTabbingMode;

/* The window tabs (10.12 and later). */
@interface NSWindow (NSWindowTabbing)
+ (BOOL)allowsAutomaticWindowTabbing;
+ (void)setAllowsAutomaticWindowTabbing:(BOOL)flag;
- (NSWindowTabbingMode)tabbingMode;
- (void)setTabbingMode:(NSWindowTabbingMode)mode;
- (NSString *)tabbingIdentifier;
- (void)setTabbingIdentifier:(NSString *)identifier;
@end
#endif
