/*
 * NSTableRowView.h: the view of one row of a view-based table view
 * (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>
#import <AppKit/NSView.h>
#import <AppKit/NSCell.h>
#import <ApplicationServices/ApplicationServices.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class NSColor;

/* The view of one row. It draws the selection, the separator and the
   background of the row. */
@interface NSTableRowView : NSView {
@private
	void *_retro_NSTableRowView_reserved[8];
}
/* Get and set the selection highlight style of the table view. */
- (NSInteger)selectionHighlightStyle;
- (void)setSelectionHighlightStyle:(NSInteger)style;
/* Get and set whether the row is emphasized. */
- (BOOL)isEmphasized;
- (void)setEmphasized:(BOOL)flag;
/* Get and set whether the row is a group row. */
- (BOOL)isGroupRowStyle;
- (void)setGroupRowStyle:(BOOL)flag;
/* Get and set whether the row is selected. */
- (BOOL)isSelected;
- (void)setSelected:(BOOL)flag;
/* Get and set whether the row floats above the other rows. */
- (BOOL)isFloating;
- (void)setFloating:(BOOL)flag;
/* Get and set whether the row is the target of a drop. */
- (BOOL)isTargetForDropOperation;
- (void)setTargetForDropOperation:(BOOL)flag;
/* Get and set the style of the drop feedback. */
- (NSInteger)draggingDestinationFeedbackStyle;
- (void)setDraggingDestinationFeedbackStyle:(NSInteger)style;
/* Get and set the indentation of the drop feedback. */
- (CGFloat)indentationForDropOperation;
- (void)setIndentationForDropOperation:(CGFloat)indentation;
/* Return the style of the background of the subviews. */
- (NSBackgroundStyle)interiorBackgroundStyle;
/* Get and set the background color. */
- (NSColor *)backgroundColor;
- (void)setBackgroundColor:(NSColor *)color;
/* Draw the parts of the row. Subclasses override these methods. */
- (void)drawBackgroundInRect:(NSRect)dirtyRect;
- (void)drawSelectionInRect:(NSRect)dirtyRect;
- (void)drawSeparatorInRect:(NSRect)dirtyRect;
- (void)drawDraggingDestinationFeedbackInRect:(NSRect)dirtyRect;
/* Return the view of column COLUMN, or nil. */
- (id)viewAtColumn:(NSInteger)column;
/* Return the number of columns. */
- (NSInteger)numberOfColumns;
@end
#endif
