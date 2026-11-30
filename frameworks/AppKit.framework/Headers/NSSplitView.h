/*
 * NSSplitView.h: views that put their subviews side by side with
 * dividers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSView.h>

@class NSColor, NSNotification;

/* The styles of the dividers (10.5 and later). */
typedef enum {
	NSSplitViewDividerStyleThick = 1,
	NSSplitViewDividerStyleThin = 2
} NSSplitViewDividerStyle;

/* A view that puts its subviews in a row or a column, with dividers
   that the user can drag. */
@interface NSSplitView : NSView {
@private
	void *_retro_NSSplitView_reserved[1];
}
- (void)setVertical:(BOOL)flag;
- (BOOL)isVertical;
- (void)setDelegate:(id)anObject;
- (id)delegate;
- (void)adjustSubviews;
- (float)dividerThickness;
- (void)drawDividerInRect:(NSRect)aRect;
- (BOOL)isSubviewCollapsed:(NSView *)subview;
- (void)setIsPaneSplitter:(BOOL)flag;
- (BOOL)isPaneSplitter;
- (void)setDividerStyle:(NSSplitViewDividerStyle)dividerStyle AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSSplitViewDividerStyle)dividerStyle AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setAutosaveName:(NSString *)autosaveName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)autosaveName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSColor *)dividerColor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (float)minPossiblePositionOfDividerAtIndex:(int)dividerIndex AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (float)maxPossiblePositionOfDividerAtIndex:(int)dividerIndex AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setPosition:(float)position ofDividerAtIndex:(int)dividerIndex AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

/* The methods that the delegate of a split view can have. */
@interface NSObject (NSSplitViewDelegate)
- (void)splitView:(NSSplitView *)sender resizeSubviewsWithOldSize:(NSSize)oldSize;
- (BOOL)splitView:(NSSplitView *)sender canCollapseSubview:(NSView *)subview;
- (float)splitView:(NSSplitView *)sender constrainMinCoordinate:(float)proposedMin ofSubviewAt:(int)offset;
- (float)splitView:(NSSplitView *)sender constrainMaxCoordinate:(float)proposedMax ofSubviewAt:(int)offset;
- (float)splitView:(NSSplitView *)splitView constrainSplitPosition:(float)proposedPosition ofSubviewAt:(int)index;
- (void)splitViewWillResizeSubviews:(NSNotification *)notification;
- (void)splitViewDidResizeSubviews:(NSNotification *)notification;
@end

APPKIT_EXTERN NSString *NSSplitViewWillResizeSubviewsNotification;
APPKIT_EXTERN NSString *NSSplitViewDidResizeSubviewsNotification;
