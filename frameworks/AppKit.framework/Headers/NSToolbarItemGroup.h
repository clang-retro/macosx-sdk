/*
 * NSToolbarItemGroup.h: a toolbar item that holds other items (10.5
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSToolbarItem.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSArray;

/* A group of toolbar items that show as one item. */
@interface NSToolbarItemGroup : NSToolbarItem {
@private
	void *_retro_NSToolbarItemGroup_reserved[3];
}
- (void)setSubitems:(NSArray *)subitems;
- (NSArray *)subitems;
@end
#endif
