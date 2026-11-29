/*
 * NSBrowser.h: a control that shows a tree in columns.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSControl.h>

@class NSArray, NSEvent, NSImage, NSIndexSet, NSMatrix, NSNotification,
	NSScroller, NSString;

/* How the user can change the width of the columns (10.3 and later). */
typedef enum _NSBrowserColumnResizingType {
	NSBrowserNoColumnResizing = 0,
	NSBrowserAutoColumnResizing = 1,
	NSBrowserUserColumnResizing = 2
} NSBrowserColumnResizingType;

/* A tree in columns. Each column is a matrix of browser cells. */
@interface NSBrowser : NSControl {
@private
	void *_retro_NSBrowser_reserved[17];
}
+ (Class)cellClass;
- (void)loadColumnZero;
- (BOOL)isLoaded;
- (void)setDoubleAction:(SEL)aSelector;
- (SEL)doubleAction;
- (void)setMatrixClass:(Class)factoryId;
- (Class)matrixClass;
- (void)setCellClass:(Class)factoryId;
- (void)setCellPrototype:(NSCell *)aCell;
- (id)cellPrototype;
- (void)setDelegate:(id)anObject;
- (id)delegate;
- (void)setReusesColumns:(BOOL)flag;
- (BOOL)reusesColumns;
- (void)setHasHorizontalScroller:(BOOL)flag;
- (BOOL)hasHorizontalScroller;
- (void)setSeparatesColumns:(BOOL)flag;
- (BOOL)separatesColumns;
- (void)setTitled:(BOOL)flag;
- (BOOL)isTitled;
- (void)setMinColumnWidth:(float)columnWidth;
- (float)minColumnWidth;
- (void)setMaxVisibleColumns:(int)columnCount;
- (int)maxVisibleColumns;
- (void)setAllowsMultipleSelection:(BOOL)flag;
- (BOOL)allowsMultipleSelection;
- (void)setAllowsBranchSelection:(BOOL)flag;
- (BOOL)allowsBranchSelection;
- (void)setAllowsEmptySelection:(BOOL)flag;
- (BOOL)allowsEmptySelection;
- (void)setTakesTitleFromPreviousColumn:(BOOL)flag;
- (BOOL)takesTitleFromPreviousColumn;
- (void)setAcceptsArrowKeys:(BOOL)flag;
- (BOOL)acceptsArrowKeys;
- (void)setSendsActionOnArrowKeys:(BOOL)flag;
- (BOOL)sendsActionOnArrowKeys;
- (void)setTitle:(NSString *)aString ofColumn:(int)column;
- (NSString *)titleOfColumn:(int)column;
- (void)setPathSeparator:(NSString *)newString;
- (NSString *)pathSeparator;
- (BOOL)setPath:(NSString *)path;
- (NSString *)path;
- (NSString *)pathToColumn:(int)columnIndex;
- (int)selectedColumn;
- (id)selectedCell;
- (id)selectedCellInColumn:(int)column;
- (NSArray *)selectedCells;
- (void)selectRow:(int)row inColumn:(int)column;
- (int)selectedRowInColumn:(int)column;
- (void)selectAll:(id)sender;
- (void)reloadColumn:(int)column;
- (void)validateVisibleColumns;
- (void)scrollColumnsRightBy:(int)shiftAmount;
- (void)scrollColumnsLeftBy:(int)shiftAmount;
- (void)scrollColumnToVisible:(int)column;
- (int)lastColumn;
- (void)setLastColumn:(int)column;
- (void)addColumn;
- (int)numberOfVisibleColumns;
- (int)firstVisibleColumn;
- (int)lastVisibleColumn;
- (int)columnOfMatrix:(NSMatrix *)matrix;
- (NSMatrix *)matrixInColumn:(int)column;
- (id)loadedCellAtRow:(int)row column:(int)col;
- (void)tile;
- (void)doClick:(id)sender;
- (void)doDoubleClick:(id)sender;
- (BOOL)sendAction;
- (NSRect)titleFrameOfColumn:(int)column;
- (void)drawTitleOfColumn:(int)column inRect:(NSRect)aRect;
- (float)titleHeight;
- (NSRect)frameOfColumn:(int)column;
- (NSRect)frameOfInsideOfColumn:(int)column;
- (float)columnWidthForColumnContentWidth:(float)columnContentWidth AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (float)columnContentWidthForColumnWidth:(float)columnWidth AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setColumnResizingType:(NSBrowserColumnResizingType)columnResizingType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSBrowserColumnResizingType)columnResizingType AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setPrefersAllColumnUserResizing:(BOOL)prefer AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)prefersAllColumnUserResizing AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setWidth:(float)columnWidth ofColumn:(int)columnIndex AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (float)widthOfColumn:(int)column AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setColumnsAutosaveName:(NSString *)name AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSString *)columnsAutosaveName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (void)removeSavedColumnsWithAutosaveName:(NSString *)name AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)canDragRowsWithIndexes:(NSIndexSet *)rowIndexes inColumn:(int)column withEvent:(NSEvent *)event AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

/* Posted when the user changes the width of a column (10.3 and later). */
APPKIT_EXTERN NSString *NSBrowserColumnConfigurationDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* The methods that a delegate of a browser can have. A delegate is
   active or passive: it implements browser:numberOfRowsInColumn: or
   browser:createRowsForColumn:inMatrix:, not both. */
@interface NSObject (NSBrowserDelegate)
- (int)browser:(NSBrowser *)sender numberOfRowsInColumn:(int)column;
- (void)browser:(NSBrowser *)sender createRowsForColumn:(int)column inMatrix:(NSMatrix *)matrix;
- (void)browser:(NSBrowser *)sender willDisplayCell:(id)cell atRow:(int)row column:(int)column;
- (NSString *)browser:(NSBrowser *)sender titleOfColumn:(int)column;
- (BOOL)browser:(NSBrowser *)sender selectCellWithString:(NSString *)title inColumn:(int)column;
- (BOOL)browser:(NSBrowser *)sender selectRow:(int)row inColumn:(int)column;
- (BOOL)browser:(NSBrowser *)sender isColumnValid:(int)column;
- (void)browserWillScroll:(NSBrowser *)sender;
- (void)browserDidScroll:(NSBrowser *)sender;
- (float)browser:(NSBrowser *)browser shouldSizeColumn:(int)columnIndex forUserResize:(BOOL)forUserResize toWidth:(float)suggestedWidth AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (float)browser:(NSBrowser *)browser sizeToFitWidthOfColumn:(int)columnIndex AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)browserColumnConfigurationDidChange:(NSNotification *)notification AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
@end
