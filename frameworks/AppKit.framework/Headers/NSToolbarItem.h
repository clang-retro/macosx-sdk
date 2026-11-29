/*
 * NSToolbarItem.h: an item of a toolbar.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>
#import <AppKit/NSUserInterfaceValidation.h>

@class NSImage, NSMenuItem, NSString, NSToolbar, NSView;

/* The priorities of the items when the toolbar is too small (10.4 and
   later). */
enum {
	NSToolbarItemVisibilityPriorityStandard = 0,
	NSToolbarItemVisibilityPriorityLow = -1000,
	NSToolbarItemVisibilityPriorityHigh = 1000,
	NSToolbarItemVisibilityPriorityUser = 2000
};

/* An item of a toolbar: an image or a view, with a label. */
@interface NSToolbarItem : NSObject <NSCopying, NSValidatedUserInterfaceItem> {
@private
	void *_retro_NSToolbarItem_reserved[17];
}
- (id)initWithItemIdentifier:(NSString *)itemIdentifier;
- (NSString *)itemIdentifier;
- (NSToolbar *)toolbar;
- (void)setLabel:(NSString *)label;
- (NSString *)label;
- (void)setPaletteLabel:(NSString *)paletteLabel;
- (NSString *)paletteLabel;
- (void)setToolTip:(NSString *)toolTip;
- (NSString *)toolTip;
- (void)setMenuFormRepresentation:(NSMenuItem *)menuItem;
- (NSMenuItem *)menuFormRepresentation;
- (void)setTag:(int)tag;
- (int)tag;
- (void)setTarget:(id)target;
- (id)target;
- (void)setAction:(SEL)action;
- (SEL)action;
- (void)setEnabled:(BOOL)enabled;
- (BOOL)isEnabled;
- (void)setImage:(NSImage *)image;
- (NSImage *)image;
- (void)setView:(NSView *)view;
- (NSView *)view;
- (void)setMinSize:(NSSize)size;
- (NSSize)minSize;
- (void)setMaxSize:(NSSize)size;
- (NSSize)maxSize;
- (void)setVisibilityPriority:(int)visibilityPriority AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (int)visibilityPriority AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)validate;
- (void)setAutovalidates:(BOOL)resistance AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)autovalidates AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)allowsDuplicatesInToolbar;
@end

/* The method that a target of an item can have to enable it. */
@interface NSObject (NSToolbarItemValidation)
- (BOOL)validateToolbarItem:(NSToolbarItem *)theItem;
@end

/* The identifiers of the standard items. */
APPKIT_EXTERN NSString *NSToolbarSeparatorItemIdentifier;
APPKIT_EXTERN NSString *NSToolbarSpaceItemIdentifier;
APPKIT_EXTERN NSString *NSToolbarFlexibleSpaceItemIdentifier;
APPKIT_EXTERN NSString *NSToolbarShowColorsItemIdentifier;
APPKIT_EXTERN NSString *NSToolbarShowFontsItemIdentifier;
APPKIT_EXTERN NSString *NSToolbarCustomizeToolbarItemIdentifier;
APPKIT_EXTERN NSString *NSToolbarPrintItemIdentifier;
