/*
 * NSStatusItem.h: an item of the status bar.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

@class NSAttributedString, NSImage, NSMenu, NSStatusBar, NSString,
	NSView, NSWindow;

/* An item of the status bar: a title, an image, a menu or a view. */
@interface NSStatusItem : NSObject {
@private
	void *_retro_NSStatusItem_reserved[10];
}
- (NSStatusBar *)statusBar;
- (float)length;
- (void)setLength:(float)length;
- (SEL)action;
- (void)setAction:(SEL)action;
- (SEL)doubleAction AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setDoubleAction:(SEL)action AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)target;
- (void)setTarget:(id)target;
- (NSString *)title;
- (void)setTitle:(NSString *)title;
- (NSAttributedString *)attributedTitle;
- (void)setAttributedTitle:(NSAttributedString *)title;
- (NSImage *)image;
- (void)setImage:(NSImage *)image;
- (NSImage *)alternateImage;
- (void)setAlternateImage:(NSImage *)image;
- (NSMenu *)menu;
- (void)setMenu:(NSMenu *)menu;
- (BOOL)isEnabled;
- (void)setEnabled:(BOOL)enabled;
- (NSString *)toolTip;
- (void)setToolTip:(NSString *)toolTip;
- (void)setHighlightMode:(BOOL)highlightMode;
- (BOOL)highlightMode;
- (void)sendActionOn:(int)mask;
- (void)popUpStatusItemMenu:(NSMenu *)menu;
- (void)drawStatusBarBackgroundInRect:(NSRect)rect withHighlight:(BOOL)highlight;
- (NSView *)view;
- (void)setView:(NSView *)view;
@end
