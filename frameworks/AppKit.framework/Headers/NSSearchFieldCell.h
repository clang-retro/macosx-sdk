/*
 * NSSearchFieldCell.h: the cells of search fields (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSTextFieldCell.h>

@class NSArray, NSButtonCell, NSMenu;

/* The tags of the menu items of the search menu template. */
#define NSSearchFieldRecentsTitleMenuItemTag 1000
#define NSSearchFieldRecentsMenuItemTag 1001
#define NSSearchFieldClearRecentsMenuItemTag 1002
#define NSSearchFieldNoRecentsMenuItemTag 1003

/* The cell of a search field: a text field with a search button, a
   cancel button and a menu of recent searches. */
@interface NSSearchFieldCell : NSTextFieldCell {
@private
	void *_retro_NSSearchFieldCell_reserved[12];
}
- (NSButtonCell *)searchButtonCell;
- (void)setSearchButtonCell:(NSButtonCell *)cell;
- (NSButtonCell *)cancelButtonCell;
- (void)setCancelButtonCell:(NSButtonCell *)cell;
- (void)resetSearchButtonCell;
- (void)resetCancelButtonCell;
- (NSRect)searchTextRectForBounds:(NSRect)rect;
- (NSRect)searchButtonRectForBounds:(NSRect)rect;
- (NSRect)cancelButtonRectForBounds:(NSRect)rect;
- (void)setSearchMenuTemplate:(NSMenu *)menu;
- (NSMenu *)searchMenuTemplate;
- (void)setSendsWholeSearchString:(BOOL)flag;
- (BOOL)sendsWholeSearchString;
- (void)setMaximumRecents:(int)maxRecents;
- (int)maximumRecents;
- (void)setRecentSearches:(NSArray *)searches;
- (NSArray *)recentSearches;
- (void)setRecentsAutosaveName:(NSString *)string;
- (NSString *)recentsAutosaveName;
- (BOOL)sendsSearchStringImmediately AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setSendsSearchStringImmediately:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
@end
