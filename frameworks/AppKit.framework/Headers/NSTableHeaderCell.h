/*
 * NSTableHeaderCell.h: the cell that draws the header of a table column.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSTextFieldCell.h>

/* The cell of a column header. */
@interface NSTableHeaderCell : NSTextFieldCell
- (void)drawSortIndicatorWithFrame:(NSRect)cellFrame inView:(NSView *)controlView ascending:(BOOL)ascending priority:(int)priority AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSRect)sortIndicatorRectForBounds:(NSRect)theRect AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
@end
