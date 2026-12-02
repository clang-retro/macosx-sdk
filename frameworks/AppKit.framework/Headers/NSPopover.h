/*
 * NSPopover.h: a view that shows content above other content, with an
 * arrow to the content it relates to (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>
#import <AppKit/NSResponder.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class NSNotification, NSString, NSView, NSViewController, NSWindow;
@protocol NSPopoverDelegate;

/* The appearances of a popover. */
enum {
	NSPopoverAppearanceMinimal = 0,
	NSPopoverAppearanceHUD = 1
};
typedef NSInteger NSPopoverAppearance;

/* When a popover closes by itself. */
enum {
	NSPopoverBehaviorApplicationDefined = 0,
	NSPopoverBehaviorTransient = 1,
	NSPopoverBehaviorSemitransient = 2
};
typedef NSInteger NSPopoverBehavior;

/* A popover. */
@interface NSPopover : NSResponder {
@private
	void *_retro_NSPopover_reserved[24];
}
/* Make a popover. */
- (id)init;
/* Get and set the delegate. */
- (id <NSPopoverDelegate>)delegate;
- (void)setDelegate:(id <NSPopoverDelegate>)delegate;
/* Get and set the appearance. */
- (NSPopoverAppearance)appearance;
- (void)setAppearance:(NSPopoverAppearance)appearance;
/* Get and set the behavior. */
- (NSPopoverBehavior)behavior;
- (void)setBehavior:(NSPopoverBehavior)behavior;
/* Get and set whether the popover animates when it shows or closes. */
- (BOOL)animates;
- (void)setAnimates:(BOOL)animates;
/* Get and set the view controller of the content. */
- (NSViewController *)contentViewController;
- (void)setContentViewController:(NSViewController *)contentViewController;
/* Get and set the size of the content. */
- (NSSize)contentSize;
- (void)setContentSize:(NSSize)contentSize;
/* Return YES while the popover is on the screen. */
- (BOOL)isShown;
/* Get and set the rectangle, in the positioning view, that the arrow
   points to. */
- (NSRect)positioningRect;
- (void)setPositioningRect:(NSRect)positioningRect;
/* Show the popover next to POSITIONINGRECT of POSITIONINGVIEW, on the
   side PREFERREDEDGE when there is space. */
- (void)showRelativeToRect:(NSRect)positioningRect ofView:(NSView *)positioningView preferredEdge:(NSRectEdge)preferredEdge;
/* Close the popover as if the user closed it. The delegate can refuse. */
- (void)performClose:(id)sender;
/* Close the popover at once. */
- (void)close;
@end

/* The keys and values of the userInfo of NSPopoverWillCloseNotification. */
APPKIT_EXTERN NSString *const NSPopoverCloseReasonKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
APPKIT_EXTERN NSString *const NSPopoverCloseReasonStandard AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
APPKIT_EXTERN NSString *const NSPopoverCloseReasonDetachToWindow AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Posted before and after a popover shows and closes. */
APPKIT_EXTERN NSString *const NSPopoverWillShowNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
APPKIT_EXTERN NSString *const NSPopoverDidShowNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
APPKIT_EXTERN NSString *const NSPopoverWillCloseNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
APPKIT_EXTERN NSString *const NSPopoverDidCloseNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The delegate of a popover. */
@protocol NSPopoverDelegate <NSObject>
@optional
/* Return NO to keep POPOVER on the screen. */
- (BOOL)popoverShouldClose:(NSPopover *)popover;
/* Return a window that shows the content when the user drags POPOVER
   away, or nil. */
- (NSWindow *)detachableWindowForPopover:(NSPopover *)popover;
/* Receive the notifications of the popover. */
- (void)popoverWillShow:(NSNotification *)notification;
- (void)popoverDidShow:(NSNotification *)notification;
- (void)popoverWillClose:(NSNotification *)notification;
- (void)popoverDidClose:(NSNotification *)notification;
@end
#endif
