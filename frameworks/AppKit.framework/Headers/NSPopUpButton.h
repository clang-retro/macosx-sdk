/*
 * NSPopUpButton.h: pop-up and pull-down menu buttons.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSButton.h>
#import <AppKit/NSPopUpButtonCell.h>

@class NSArray, NSMenu, NSMenuItem;

/* A button that shows a menu. */
@interface NSPopUpButton : NSButton {
@private
	void *_retro_NSPopUpButton_reserved[1];
}
- (id)initWithFrame:(NSRect)buttonFrame pullsDown:(BOOL)flag;
- (void)setMenu:(NSMenu *)menu;
- (NSMenu *)menu;
- (void)setPullsDown:(BOOL)flag;
- (BOOL)pullsDown;
- (void)setAutoenablesItems:(BOOL)flag;
- (BOOL)autoenablesItems;
- (void)setPreferredEdge:(NSRectEdge)edge;
- (NSRectEdge)preferredEdge;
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
@end

APPKIT_EXTERN NSString *NSPopUpButtonWillPopUpNotification;
