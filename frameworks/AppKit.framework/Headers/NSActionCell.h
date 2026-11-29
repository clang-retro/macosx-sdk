/*
 * NSActionCell.h: the cells that send an action to a target.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSCell.h>

/* A cell with a tag, a target and an action. */
@interface NSActionCell : NSCell {
@private
	void *_retro_NSActionCell_reserved[4];
}
@end
