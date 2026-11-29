/*
 * NSPopUpButtonCell.h: the cells of pop-up buttons.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSMenuItemCell.h>
#import <AppKit/NSMenu.h>

@class NSArray, NSMenu, NSMenuItem;

/* Where the arrow of a pop-up button is. */
typedef enum {
	NSPopUpNoArrow = 0,
	NSPopUpArrowAtCenter = 1,
	NSPopUpArrowAtBottom = 2
} NSPopUpArrowPosition;

/* The cell of a pop-up button: a menu and its selected item. */
@interface NSPopUpButtonCell : NSMenuItemCell {
@private
	void *_retro_NSPopUpButtonCell_reserved[3];
}
- (id)initTextCell:(NSString *)stringValue pullsDown:(BOOL)pullDown;
- (void)setMenu:(NSMenu *)menu;
- (NSMenu *)menu;
- (void)setPullsDown:(BOOL)flag;
- (BOOL)pullsDown;
- (void)setAutoenablesItems:(BOOL)flag;
- (BOOL)autoenablesItems;
- (void)setPreferredEdge:(NSRectEdge)edge;
- (NSRectEdge)preferredEdge;
- (void)setUsesItemFromMenu:(BOOL)flag;
- (BOOL)usesItemFromMenu;
- (void)setAltersStateOfSelectedItem:(BOOL)flag;
- (BOOL)altersStateOfSelectedItem;
- (void)addItemWithTitle:(NSString *)title;
- (void)addItemsWithTitles:(NSArray *)itemTitles;
- (void)insertItemWithTitle:(NSString *)title atIndex:(int)index;
- (void)removeItemWithTitle:(NSString *)title;
- (void)removeItemAtIndex:(int)index;
- (void)removeAllItems;
- (NSArray *)itemArray;
- (int)numberOfItems;
- (int)indexOfItem:(NSMenuItem *)item;
- (int)indexOfItemWithTitle:(NSString *)title;
- (int)indexOfItemWithTag:(int)tag;
- (int)indexOfItemWithRepresentedObject:(id)obj;
- (int)indexOfItemWithTarget:(id)target andAction:(SEL)actionSelector;
- (NSMenuItem *)itemAtIndex:(int)index;
- (NSMenuItem *)itemWithTitle:(NSString *)title;
- (NSMenuItem *)lastItem;
- (void)selectItem:(NSMenuItem *)item;
- (void)selectItemAtIndex:(int)index;
- (void)selectItemWithTitle:(NSString *)title;
- (BOOL)selectItemWithTag:(int)tag AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setTitle:(NSString *)aString;
- (NSMenuItem *)selectedItem;
- (int)indexOfSelectedItem;
- (void)synchronizeTitleAndSelectedItem;
- (NSString *)itemTitleAtIndex:(int)index;
- (NSArray *)itemTitles;
- (NSString *)titleOfSelectedItem;
- (void)attachPopUpWithFrame:(NSRect)cellFrame inView:(NSView *)controlView;
- (void)dismissPopUp;
- (void)performClickWithFrame:(NSRect)frame inView:(NSView *)controlView;
- (NSPopUpArrowPosition)arrowPosition;
- (void)setArrowPosition:(NSPopUpArrowPosition)position;
- (id)objectValue;
- (void)setObjectValue:(id)obj;
@end

APPKIT_EXTERN NSString *NSPopUpButtonCellWillPopUpNotification;
