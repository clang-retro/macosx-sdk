/*
 * NSView.h: the rectangles of a window that draw and take events.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <AppKit/NSResponder.h>
#import <AppKit/NSGraphics.h>
#import <Foundation/NSGeometry.h>

@class NSWindow, NSImage, NSPasteboard, NSEvent, NSArray, NSCursor, NSTrackingArea;

/* The flags of -setAutoresizingMask:. */
enum {
	NSViewNotSizable = 0,
	NSViewMinXMargin = 1,
	NSViewWidthSizable = 2,
	NSViewMaxXMargin = 4,
	NSViewMinYMargin = 8,
	NSViewHeightSizable = 16,
	NSViewMaxYMargin = 32
};

/* The kinds of borders of the views that have one. */
typedef enum _NSBorderType {
	NSNoBorder = 0,
	NSLineBorder = 1,
	NSBezelBorder = 2,
	NSGrooveBorder = 3
} NSBorderType;

typedef int NSTrackingRectTag;
typedef int NSToolTipTag;

/* A view. */
@interface NSView : NSResponder {
@private
	void *_retro_NSView_reserved[18];
}
- (id)initWithFrame:(NSRect)frameRect;
- (NSWindow *)window;
- (NSView *)superview;
- (NSArray *)subviews;
- (BOOL)isDescendantOf:(NSView *)aView;
- (NSView *)ancestorSharedWithView:(NSView *)aView;
- (NSView *)opaqueAncestor;
- (BOOL)isHidden AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setHidden:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)addSubview:(NSView *)aView;
- (void)addSubview:(NSView *)aView positioned:(NSWindowOrderingMode)place relativeTo:(NSView *)otherView;
- (void)viewWillMoveToWindow:(NSWindow *)newWindow;
- (void)viewDidMoveToWindow;
- (void)viewWillMoveToSuperview:(NSView *)newSuperview;
- (void)viewDidMoveToSuperview;
- (void)didAddSubview:(NSView *)subview;
- (void)willRemoveSubview:(NSView *)subview;
- (void)removeFromSuperview;
- (void)replaceSubview:(NSView *)oldView with:(NSView *)newView;
- (void)removeFromSuperviewWithoutNeedingDisplay;
- (void)setPostsFrameChangedNotifications:(BOOL)flag;
- (BOOL)postsFrameChangedNotifications;
- (void)resizeSubviewsWithOldSize:(NSSize)oldSize;
- (void)resizeWithOldSuperviewSize:(NSSize)oldSize;
- (void)setAutoresizesSubviews:(BOOL)flag;
- (BOOL)autoresizesSubviews;
- (void)setAutoresizingMask:(unsigned int)mask;
- (unsigned int)autoresizingMask;
- (void)setFrameOrigin:(NSPoint)newOrigin;
- (void)setFrameSize:(NSSize)newSize;
- (void)setFrame:(NSRect)frameRect;
- (NSRect)frame;
- (void)setBoundsOrigin:(NSPoint)newOrigin;
- (void)setBoundsSize:(NSSize)newSize;
- (void)setBounds:(NSRect)aRect;
- (NSRect)bounds;
- (BOOL)isFlipped;
- (BOOL)isRotatedFromBase;
- (BOOL)isRotatedOrScaledFromBase;
- (BOOL)isOpaque;
- (NSPoint)convertPoint:(NSPoint)aPoint fromView:(NSView *)aView;
- (NSPoint)convertPoint:(NSPoint)aPoint toView:(NSView *)aView;
- (NSSize)convertSize:(NSSize)aSize fromView:(NSView *)aView;
- (NSSize)convertSize:(NSSize)aSize toView:(NSView *)aView;
- (NSRect)convertRect:(NSRect)aRect fromView:(NSView *)aView;
- (NSRect)convertRect:(NSRect)aRect toView:(NSView *)aView;
- (NSRect)centerScanRect:(NSRect)aRect;
- (BOOL)canDraw;
- (void)setNeedsDisplay:(BOOL)flag;
- (void)setNeedsDisplayInRect:(NSRect)invalidRect;
- (BOOL)needsDisplay;
- (void)lockFocus;
- (void)unlockFocus;
- (BOOL)lockFocusIfCanDraw;
+ (NSView *)focusView;
- (NSRect)visibleRect;
- (void)display;
- (void)displayIfNeeded;
- (void)displayRect:(NSRect)rect;
- (void)displayIfNeededInRect:(NSRect)rect;
- (void)drawRect:(NSRect)rect;
- (void)viewWillDraw AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (int)gState;
- (void)allocateGState;
- (void)releaseGState;
- (void)setUpGState;
- (void)renewGState;
- (void)scrollPoint:(NSPoint)aPoint;
- (BOOL)scrollRectToVisible:(NSRect)aRect;
- (BOOL)autoscroll:(NSEvent *)theEvent;
- (void)scrollRect:(NSRect)aRect by:(NSSize)delta;
- (NSView *)hitTest:(NSPoint)aPoint;
- (BOOL)mouse:(NSPoint)aPoint inRect:(NSRect)aRect;
- (id)viewWithTag:(int)aTag;
- (int)tag;
- (BOOL)performKeyEquivalent:(NSEvent *)theEvent;
- (BOOL)acceptsFirstMouse:(NSEvent *)theEvent;
- (BOOL)shouldDelayWindowOrderingForEvent:(NSEvent *)theEvent;
- (BOOL)needsPanelToBecomeKey;
- (BOOL)mouseDownCanMoveWindow;
- (void)addCursorRect:(NSRect)aRect cursor:(NSCursor *)anObj;
- (void)removeCursorRect:(NSRect)aRect cursor:(NSCursor *)anObj;
- (void)discardCursorRects;
- (void)resetCursorRects;
- (NSTrackingRectTag)addTrackingRect:(NSRect)aRect owner:(id)anObject userData:(void *)data assumeInside:(BOOL)flag;
- (void)removeTrackingRect:(NSTrackingRectTag)tag;
- (void)setToolTip:(NSString *)string;
- (NSString *)toolTip;
- (void)addTrackingArea:(NSTrackingArea *)trackingArea AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)removeTrackingArea:(NSTrackingArea *)trackingArea AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)trackingAreas AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)updateTrackingAreas AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

/* Drags that start in a view. */
@interface NSView (NSDrag)
- (void)dragImage:(NSImage *)anImage at:(NSPoint)viewLocation offset:(NSSize)initialOffset event:(NSEvent *)event
       pasteboard:(NSPasteboard *)pboard source:(id)sourceObj slideBack:(BOOL)slideFlag;
- (void)registerForDraggedTypes:(NSArray *)newTypes;
- (void)unregisterDraggedTypes;
- (BOOL)dragFile:(NSString *)filename fromRect:(NSRect)rect slideBack:(BOOL)aFlag event:(NSEvent *)event;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The keys of the options of -enterFullScreenMode:withOptions: (10.5
   and later). */
APPKIT_EXTERN NSString *NSFullScreenModeAllScreens AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *NSFullScreenModeSetting AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *NSFullScreenModeWindowLevel AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

@class NSScreen, NSDictionary;

/* Show a view on the full screen (10.5 and later). */
@interface NSView (NSFullScreenMode)
- (BOOL)enterFullScreenMode:(NSScreen *)screen withOptions:(NSDictionary *)options AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)exitFullScreenModeWithOptions:(NSDictionary *)options AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isInFullScreenMode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end
#endif

/* The notifications of a view. */
APPKIT_EXTERN NSString *NSViewFrameDidChangeNotification;
APPKIT_EXTERN NSString *NSViewFocusDidChangeNotification;
APPKIT_EXTERN NSString *NSViewBoundsDidChangeNotification;
APPKIT_EXTERN NSString *NSViewGlobalFrameDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
APPKIT_EXTERN NSString *NSViewDidUpdateTrackingAreasNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The full screen mode option for the presentation options (10.6). */
APPKIT_EXTERN NSString *const NSFullScreenModeApplicationPresentationOptions AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The key and values of the presentation type of a definition (10.6). */
APPKIT_EXTERN NSString *const NSDefinitionPresentationTypeKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSDefinitionPresentationTypeOverlay AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSDefinitionPresentationTypeDictionaryApplication AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class CALayer;

/* A view that a Core Animation layer backs (10.5 and later). */
@interface NSView (NSLayerBacking)
- (void)setWantsLayer:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)wantsLayer AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setLayer:(CALayer *)newLayer AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (CALayer *)layer AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1090
#import <AppKit/NSAppearance.h>

/* A view has an appearance (10.9 and later). */
@interface NSView (NSAppearanceCustomization) <NSAppearanceCustomization>
@end
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
@class NSGestureRecognizer;

/* The gesture recognizers of a view (10.10 and later). */
@interface NSView (NSGestureRecognizers)
- (void)addGestureRecognizer:(NSGestureRecognizer *)gestureRecognizer;
- (void)removeGestureRecognizer:(NSGestureRecognizer *)gestureRecognizer;
- (NSArray *)gestureRecognizers;
- (void)setGestureRecognizers:(NSArray *)gestureRecognizers;
@end
#endif
