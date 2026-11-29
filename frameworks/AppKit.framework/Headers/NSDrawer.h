/*
 * NSDrawer.h: a panel that slides out from an edge of a window.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSResponder.h>
#import <AppKit/NSWindow.h>

@class NSNotification, NSView, NSWindow;

/* The states of a drawer. */
enum {
	NSDrawerClosedState = 0,
	NSDrawerOpeningState = 1,
	NSDrawerOpenState = 2,
	NSDrawerClosingState = 3
};

/* A view that slides out from an edge of its parent window. */
@interface NSDrawer : NSResponder {
@private
	void *_retro_NSDrawer_reserved[23];
}
- (id)initWithContentSize:(NSSize)contentSize preferredEdge:(NSRectEdge)edge;
- (void)setParentWindow:(NSWindow *)parent;
- (NSWindow *)parentWindow;
- (void)setContentView:(NSView *)aView;
- (NSView *)contentView;
- (void)setPreferredEdge:(NSRectEdge)edge;
- (NSRectEdge)preferredEdge;
- (void)setDelegate:(id)anObject;
- (id)delegate;
- (void)open;
- (void)openOnEdge:(NSRectEdge)edge;
- (void)close;
- (void)open:(id)sender;
- (void)close:(id)sender;
- (void)toggle:(id)sender;
- (int)state;
- (NSRectEdge)edge;
- (void)setContentSize:(NSSize)size;
- (NSSize)contentSize;
- (void)setMinContentSize:(NSSize)size;
- (NSSize)minContentSize;
- (void)setMaxContentSize:(NSSize)size;
- (NSSize)maxContentSize;
- (void)setLeadingOffset:(float)offset;
- (float)leadingOffset;
- (void)setTrailingOffset:(float)offset;
- (float)trailingOffset;
@end

/* The drawers of a window. */
@interface NSWindow (NSDrawers)
- (NSArray *)drawers;
@end

/* The methods that a delegate of a drawer can have. */
@interface NSObject (NSDrawerDelegate)
- (BOOL)drawerShouldOpen:(NSDrawer *)sender;
- (BOOL)drawerShouldClose:(NSDrawer *)sender;
- (NSSize)drawerWillResizeContents:(NSDrawer *)sender toSize:(NSSize)contentSize;
- (void)drawerWillOpen:(NSNotification *)notification;
- (void)drawerDidOpen:(NSNotification *)notification;
- (void)drawerWillClose:(NSNotification *)notification;
- (void)drawerDidClose:(NSNotification *)notification;
@end

APPKIT_EXTERN NSString *NSDrawerWillOpenNotification;
APPKIT_EXTERN NSString *NSDrawerDidOpenNotification;
APPKIT_EXTERN NSString *NSDrawerWillCloseNotification;
APPKIT_EXTERN NSString *NSDrawerDidCloseNotification;
