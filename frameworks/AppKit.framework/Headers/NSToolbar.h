/*
 * NSToolbar.h: the toolbar of a window.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>
#import <AppKit/NSWindow.h>

@class NSArray, NSDictionary, NSNotification, NSString, NSToolbarItem,
	NSView, NSWindow;

/* How the items show. */
typedef enum {
	NSToolbarDisplayModeDefault,
	NSToolbarDisplayModeIconAndLabel,
	NSToolbarDisplayModeIconOnly,
	NSToolbarDisplayModeLabelOnly
} NSToolbarDisplayMode;

/* The size of the items. */
typedef enum {
	NSToolbarSizeModeDefault,
	NSToolbarSizeModeRegular,
	NSToolbarSizeModeSmall
} NSToolbarSizeMode;

/* A toolbar. Toolbars of the same identifier share their
   configuration. */
@interface NSToolbar : NSObject {
@private
	void *_retro_NSToolbar_reserved[20];
}
- (id)initWithIdentifier:(NSString *)identifier;
- (void)insertItemWithItemIdentifier:(NSString *)itemIdentifier atIndex:(int)index;
- (void)removeItemAtIndex:(int)index;
- (void)setDelegate:(id)delegate;
- (id)delegate;
- (void)setVisible:(BOOL)shown;
- (BOOL)isVisible;
- (void)runCustomizationPalette:(id)sender;
- (BOOL)customizationPaletteIsRunning;
- (void)setDisplayMode:(NSToolbarDisplayMode)displayMode;
- (NSToolbarDisplayMode)displayMode;
- (void)setSelectedItemIdentifier:(NSString *)itemIdentifier AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSString *)selectedItemIdentifier AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setSizeMode:(NSToolbarSizeMode)sizeMode;
- (NSToolbarSizeMode)sizeMode;
- (void)setShowsBaselineSeparator:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)showsBaselineSeparator AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setAllowsUserCustomization:(BOOL)allowCustomization;
- (BOOL)allowsUserCustomization;
- (NSString *)identifier;
- (NSArray *)items;
- (NSArray *)visibleItems;
- (void)setAutosavesConfiguration:(BOOL)flag;
- (BOOL)autosavesConfiguration;
- (void)setConfigurationFromDictionary:(NSDictionary *)configDict;
- (NSDictionary *)configurationDictionary;
- (void)validateVisibleItems;
@end

/* The methods of the delegate of a toolbar. The delegate makes the
   items. */
@interface NSObject (NSToolbarDelegate)
- (NSToolbarItem *)toolbar:(NSToolbar *)toolbar itemForItemIdentifier:(NSString *)itemIdentifier willBeInsertedIntoToolbar:(BOOL)flag;
- (NSArray *)toolbarDefaultItemIdentifiers:(NSToolbar *)toolbar;
- (NSArray *)toolbarAllowedItemIdentifiers:(NSToolbar *)toolbar;
- (NSArray *)toolbarSelectableItemIdentifiers:(NSToolbar *)toolbar AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)toolbarWillAddItem:(NSNotification *)notification;
- (void)toolbarDidRemoveItem:(NSNotification *)notification;
@end

APPKIT_EXTERN NSString *NSToolbarWillAddItemNotification;
APPKIT_EXTERN NSString *NSToolbarDidRemoveItemNotification;

/* The toolbar methods of a window. */
@interface NSWindow (NSToolbarSupport)
- (void)setToolbar:(NSToolbar *)toolbar;
- (NSToolbar *)toolbar;
- (void)toggleToolbarShown:(id)sender;
- (void)runToolbarCustomizationPalette:(id)sender;
- (void)setShowsToolbarButton:(BOOL)show AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)showsToolbarButton AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
@end
