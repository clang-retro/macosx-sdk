/*
 * NSTableHeaderView.h: the view that draws the column headers of a
 * table view.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSView.h>

@class NSTableView;

/* The header view above a table view. */
@interface NSTableHeaderView : NSView {
@private
	void *_retro_NSTableHeaderView_reserved[10];
}
- (void)setTableView:(NSTableView *)tableView;
- (NSTableView *)tableView;
- (int)draggedColumn;
- (float)draggedDistance;
- (int)resizedColumn;
- (NSRect)headerRectOfColumn:(int)column;
- (int)columnAtPoint:(NSPoint)point;
@end
