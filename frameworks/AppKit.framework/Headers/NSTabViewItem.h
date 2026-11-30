/*
 * NSTabViewItem.h: the items (tabs) of a tab view.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

@class NSColor, NSTabView, NSView;

/* The states of a tab. */
typedef enum _NSTabState {
	NSSelectedTab = 0,
	NSBackgroundTab = 1,
	NSPressedTab = 2
} NSTabState;

/* A tab of a tab view: a label and a view. */
@interface NSTabViewItem : NSObject <NSCoding> {
@private
	void *_retro_NSTabViewItem_reserved[17];
}
- (id)initWithIdentifier:(id)identifier;
- (id)identifier;
- (id)view;
- (id)initialFirstResponder;
- (NSString *)label;
- (NSColor *)color;
- (NSTabState)tabState;
- (NSTabView *)tabView;
- (void)setIdentifier:(id)identifier;
- (void)setLabel:(NSString *)label;
- (void)setColor:(NSColor *)color;
- (void)setView:(NSView *)view;
- (void)setInitialFirstResponder:(NSView *)view;
- (void)drawLabel:(BOOL)shouldTruncateLabel inRect:(NSRect)labelRect;
- (NSSize)sizeOfLabel:(BOOL)computeMin;
@end
