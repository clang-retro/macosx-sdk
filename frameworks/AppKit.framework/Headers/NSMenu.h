/*
 * NSMenu.h: menus.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

@class NSArray, NSEvent, NSMenuItem, NSString, NSView;

/* A menu: a list of menu items. */
@interface NSMenu : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSMenu_reserved[6];
}
- (id)initWithTitle:(NSString *)aTitle;
- (void)setTitle:(NSString *)aString;
- (NSString *)title;
- (NSMenu *)supermenu;
- (void)insertItem:(NSMenuItem *)newItem atIndex:(int)index;
- (void)addItem:(NSMenuItem *)newItem;
- (NSMenuItem *)insertItemWithTitle:(NSString *)aString action:(SEL)aSelector keyEquivalent:(NSString *)charCode
			    atIndex:(int)index;
- (NSMenuItem *)addItemWithTitle:(NSString *)aString action:(SEL)aSelector keyEquivalent:(NSString *)charCode;
- (void)removeItemAtIndex:(int)index;
- (void)removeItem:(NSMenuItem *)item;
- (void)setSubmenu:(NSMenu *)aMenu forItem:(NSMenuItem *)anItem;
- (NSArray *)itemArray;
- (int)numberOfItems;
- (int)indexOfItem:(NSMenuItem *)index;
- (int)indexOfItemWithTitle:(NSString *)aTitle;
- (NSMenuItem *)itemAtIndex:(int)index;
- (NSMenuItem *)itemWithTitle:(NSString *)aTitle;
- (void)setAutoenablesItems:(BOOL)flag;
- (BOOL)autoenablesItems;
- (BOOL)performKeyEquivalent:(NSEvent *)theEvent;
- (void)update;
- (void)setDelegate:(id)anObject;
- (id)delegate;
+ (void)popUpContextMenu:(NSMenu *)menu withEvent:(NSEvent *)event forView:(NSView *)view;
@end

/* The notifications of a menu. */
APPKIT_EXTERN NSString *NSMenuWillSendActionNotification;
APPKIT_EXTERN NSString *NSMenuDidSendActionNotification;
APPKIT_EXTERN NSString *NSMenuDidAddItemNotification;
APPKIT_EXTERN NSString *NSMenuDidRemoveItemNotification;
APPKIT_EXTERN NSString *NSMenuDidChangeItemNotification;
APPKIT_EXTERN NSString *NSMenuDidBeginTrackingNotification AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSMenuDidEndTrackingNotification AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
