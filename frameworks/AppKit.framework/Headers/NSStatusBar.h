/*
 * NSStatusBar.h: the bar of status items at the right of the menu bar.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

@class NSStatusItem;

/* The lengths of a status item. */
#define NSVariableStatusItemLength (-1)
#define NSSquareStatusItemLength (-2)

/* The status bar. */
@interface NSStatusBar : NSObject {
@private
	void *_retro_NSStatusBar_reserved[4];
}
+ (NSStatusBar *)systemStatusBar;
- (NSStatusItem *)statusItemWithLength:(float)length;
- (void)removeStatusItem:(NSStatusItem *)item;
- (BOOL)isVertical;
- (float)thickness;
@end
