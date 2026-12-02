/*
 * NSTableView.h: a view that shows rows and columns of values.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSControl.h>
#import <AppKit/NSDragging.h>
#import <AppKit/NSUserInterfaceValidation.h>
#import <Foundation/NSIndexSet.h>

@class NSArray, NSCell, NSColor, NSEnumerator, NSEvent, NSImage, NSIndexSet,
	NSMutableIndexSet, NSNotification, NSPasteboard, NSString,
	NSTableColumn, NSTableHeaderView, NSURL;

/* Where a drop goes: on a row or above it. */
typedef enum {
	NSTableViewDropOn,
	NSTableViewDropAbove
} NSTableViewDropOperation;

/* The masks of the grid lines. */
enum {
	NSTableViewGridNone = 0,
	NSTableViewSolidVerticalGridLineMask = 1 << 0,
	NSTableViewSolidHorizontalGridLineMask = 1 << 1
};

/* How the columns change size when the table changes size (10.4 and
   later). */
enum {
	NSTableViewNoColumnAutoresizing = 0,
	NSTableViewUniformColumnAutoresizingStyle,
	NSTableViewSequentialColumnAutoresizingStyle,
	NSTableViewReverseSequentialColumnAutoresizingStyle,
	NSTableViewLastColumnOnlyAutoresizingStyle,
	NSTableViewFirstColumnOnlyAutoresizingStyle
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* How the table draws the selected rows (10.5 and later). */
enum {
	NSTableViewSelectionHighlightStyleRegular = 0,
	NSTableViewSelectionHighlightStyleSourceList = 1
};
typedef int NSTableViewSelectionHighlightStyle;
#endif

/* A table of rows and columns. A data source gives the values. */
@interface NSTableView : NSControl <NSUserInterfaceValidations> {
@private
	void *_retro_NSTableView_reserved[34];
}
- (void)setDataSource:(id)aSource;
- (id)dataSource;
- (void)setDelegate:(id)delegate;
- (id)delegate;
- (void)setHeaderView:(NSTableHeaderView *)headerView;
- (NSTableHeaderView *)headerView;
- (void)setCornerView:(NSView *)cornerView;
- (NSView *)cornerView;
- (void)setAllowsColumnReordering:(BOOL)flag;
- (BOOL)allowsColumnReordering;
- (void)setAllowsColumnResizing:(BOOL)flag;
- (BOOL)allowsColumnResizing;
- (void)setColumnAutoresizingStyle:(unsigned)style AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (unsigned)columnAutoresizingStyle AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setGridStyleMask:(unsigned int)gridType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (unsigned int)gridStyleMask AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setIntercellSpacing:(NSSize)aSize;
- (NSSize)intercellSpacing;
- (void)setUsesAlternatingRowBackgroundColors:(BOOL)useAlternatingRowColors AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)usesAlternatingRowBackgroundColors AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setBackgroundColor:(NSColor *)color;
- (NSColor *)backgroundColor;
- (void)setGridColor:(NSColor *)color;
- (NSColor *)gridColor;
- (void)setRowHeight:(float)rowHeight;
- (float)rowHeight;
- (void)noteHeightOfRowsWithIndexesChanged:(NSIndexSet *)indexSet AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)tableColumns;
- (int)numberOfColumns;
- (int)numberOfRows;
- (void)addTableColumn:(NSTableColumn *)column;
- (void)removeTableColumn:(NSTableColumn *)column;
- (int)columnWithIdentifier:(id)identifier;
- (NSTableColumn *)tableColumnWithIdentifier:(id)identifier;
- (void)tile;
- (void)sizeToFit;
- (void)sizeLastColumnToFit;
- (void)scrollRowToVisible:(int)row;
- (void)scrollColumnToVisible:(int)column;
- (void)moveColumn:(int)column toColumn:(int)newIndex;
- (void)reloadData;
- (void)noteNumberOfRowsChanged;
- (int)editedColumn;
- (int)editedRow;
- (int)clickedColumn;
- (int)clickedRow;
- (void)setDoubleAction:(SEL)aSelector;
- (SEL)doubleAction;
- (void)setSortDescriptors:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSArray *)sortDescriptors AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setIndicatorImage:(NSImage *)anImage inTableColumn:(NSTableColumn *)tc;
- (NSImage *)indicatorImageInTableColumn:(NSTableColumn *)tc;
- (void)setHighlightedTableColumn:(NSTableColumn *)tc;
- (NSTableColumn *)highlightedTableColumn;
- (void)setVerticalMotionCanBeginDrag:(BOOL)flag;
- (BOOL)verticalMotionCanBeginDrag;
- (BOOL)canDragRowsWithIndexes:(NSIndexSet *)rowIndexes atPoint:(NSPoint)mouseDownPoint AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSImage *)dragImageForRowsWithIndexes:(NSIndexSet *)dragRows tableColumns:(NSArray *)tableColumns event:(NSEvent *)dragEvent offset:(NSPointPointer)dragImageOffset AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setDraggingSourceOperationMask:(NSDragOperation)mask forLocal:(BOOL)isLocal AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setDropRow:(int)row dropOperation:(NSTableViewDropOperation)op;
- (void)setAllowsMultipleSelection:(BOOL)flag;
- (BOOL)allowsMultipleSelection;
- (void)setAllowsEmptySelection:(BOOL)flag;
- (BOOL)allowsEmptySelection;
- (void)setAllowsColumnSelection:(BOOL)flag;
- (BOOL)allowsColumnSelection;
- (void)selectAll:(id)sender;
- (void)deselectAll:(id)sender;
- (void)selectColumnIndexes:(NSIndexSet *)indexes byExtendingSelection:(BOOL)extend AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)selectRowIndexes:(NSIndexSet *)indexes byExtendingSelection:(BOOL)extend AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSIndexSet *)selectedColumnIndexes AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSIndexSet *)selectedRowIndexes AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)deselectColumn:(int)column;
- (void)deselectRow:(int)row;
- (int)selectedColumn;
- (int)selectedRow;
- (BOOL)isColumnSelected:(int)column;
- (BOOL)isRowSelected:(int)row;
- (int)numberOfSelectedColumns;
- (int)numberOfSelectedRows;
- (NSRect)rectOfColumn:(int)column;
- (NSRect)rectOfRow:(int)row;
- (NSRange)columnsInRect:(NSRect)rect;
- (NSRange)rowsInRect:(NSRect)rect;
- (int)columnAtPoint:(NSPoint)point;
- (int)rowAtPoint:(NSPoint)point;
- (NSRect)frameOfCellAtColumn:(int)column row:(int)row;
- (void)setAutosaveName:(NSString *)name;
- (NSString *)autosaveName;
- (void)setAutosaveTableColumns:(BOOL)save;
- (BOOL)autosaveTableColumns;
- (void)editColumn:(int)column row:(int)row withEvent:(NSEvent *)theEvent select:(BOOL)select;
- (void)drawRow:(int)row clipRect:(NSRect)clipRect;
- (void)highlightSelectionInClipRect:(NSRect)clipRect;
- (void)drawGridInClipRect:(NSRect)clipRect;
- (void)drawBackgroundInClipRect:(NSRect)clipRect AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)selectColumn:(int)column byExtendingSelection:(BOOL)extend DEPRECATED_IN_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)selectRow:(int)row byExtendingSelection:(BOOL)extend DEPRECATED_IN_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSEnumerator *)selectedColumnEnumerator DEPRECATED_IN_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSEnumerator *)selectedRowEnumerator DEPRECATED_IN_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setDrawsGrid:(BOOL)flag DEPRECATED_IN_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)drawsGrid DEPRECATED_IN_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setAutoresizesAllColumnsToFit:(BOOL)flag DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)autoresizesAllColumnsToFit DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (BOOL)allowsTypeSelect AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setAllowsTypeSelect:(BOOL)value AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSTableViewSelectionHighlightStyle)selectionHighlightStyle AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setSelectionHighlightStyle:(NSTableViewSelectionHighlightStyle)selectionHighlightStyle AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSIndexSet *)columnIndexesInRect:(NSRect)rect AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSCell *)preparedCellAtColumn:(NSInteger)column row:(NSInteger)row AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

/* The methods that a delegate of a table view can have. */
@interface NSObject (NSTableViewDelegate)
- (void)tableView:(NSTableView *)tableView willDisplayCell:(id)cell forTableColumn:(NSTableColumn *)tableColumn row:(int)row;
- (BOOL)tableView:(NSTableView *)tableView shouldEditTableColumn:(NSTableColumn *)tableColumn row:(int)row;
- (BOOL)selectionShouldChangeInTableView:(NSTableView *)aTableView;
- (BOOL)tableView:(NSTableView *)tableView shouldSelectRow:(int)row;
- (BOOL)tableView:(NSTableView *)tableView shouldSelectTableColumn:(NSTableColumn *)tableColumn;
- (void)tableView:(NSTableView *)tableView mouseDownInHeaderOfTableColumn:(NSTableColumn *)tableColumn AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)tableView:(NSTableView *)tableView didClickTableColumn:(NSTableColumn *)tableColumn AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)tableView:(NSTableView *)tableView didDragTableColumn:(NSTableColumn *)tableColumn AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSString *)tableView:(NSTableView *)aTableView toolTipForCell:(NSCell *)aCell rect:(NSRectPointer)rect tableColumn:(NSTableColumn *)aTableColumn row:(int)row mouseLocation:(NSPoint)mouseLocation AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (float)tableView:(NSTableView *)tableView heightOfRow:(int)row AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)tableViewSelectionDidChange:(NSNotification *)notification;
- (void)tableViewColumnDidMove:(NSNotification *)notification;
- (void)tableViewColumnDidResize:(NSNotification *)notification;
- (void)tableViewSelectionIsChanging:(NSNotification *)notification;
@end

/* The methods that a data source of a table view has. */
@interface NSObject (NSTableDataSource)
- (int)numberOfRowsInTableView:(NSTableView *)aTableView;
- (id)tableView:(NSTableView *)aTableView objectValueForTableColumn:(NSTableColumn *)aTableColumn row:(int)rowIndex;
- (void)tableView:(NSTableView *)aTableView setObjectValue:(id)anObject forTableColumn:(NSTableColumn *)aTableColumn row:(int)rowIndex;
- (void)tableView:(NSTableView *)tableView sortDescriptorsDidChange:(NSArray *)oldDescriptors AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)tableView:(NSTableView *)tv writeRowsWithIndexes:(NSIndexSet *)rowIndexes toPasteboard:(NSPasteboard *)pboard AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSDragOperation)tableView:(NSTableView *)tv validateDrop:(id <NSDraggingInfo>)info proposedRow:(int)row proposedDropOperation:(NSTableViewDropOperation)op;
- (BOOL)tableView:(NSTableView *)tv acceptDrop:(id <NSDraggingInfo>)info row:(int)row dropOperation:(NSTableViewDropOperation)op;
- (NSArray *)tableView:(NSTableView *)tv namesOfPromisedFilesDroppedAtDestination:(NSURL *)dropDestination forDraggedRowsWithIndexes:(NSIndexSet *)indexSet AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)tableView:(NSTableView *)tv writeRows:(NSArray *)rows toPasteboard:(NSPasteboard *)pboard DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
@end

APPKIT_EXTERN NSString *NSTableViewSelectionDidChangeNotification;
APPKIT_EXTERN NSString *NSTableViewColumnDidMoveNotification;
APPKIT_EXTERN NSString *NSTableViewColumnDidResizeNotification;
APPKIT_EXTERN NSString *NSTableViewSelectionIsChangingNotification;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The key of the row view in the nib of a view-based table (10.7). */
APPKIT_EXTERN NSString *const NSTableViewRowViewKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
