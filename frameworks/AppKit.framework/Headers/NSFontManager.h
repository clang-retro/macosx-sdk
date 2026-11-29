/*
 * NSFontManager.h: the font manager, which finds fonts and changes
 * their traits.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

@class NSArray, NSDictionary, NSFont, NSFontDescriptor, NSFontPanel, NSMenu;

/* The traits of a font. */
typedef unsigned int NSFontTraitMask;
enum {
	NSItalicFontMask = 0x00000001,
	NSBoldFontMask = 0x00000002,
	NSUnboldFontMask = 0x00000004,
	NSNonStandardCharacterSetFontMask = 0x00000008,
	NSNarrowFontMask = 0x00000010,
	NSExpandedFontMask = 0x00000020,
	NSCondensedFontMask = 0x00000040,
	NSSmallCapsFontMask = 0x00000080,
	NSPosterFontMask = 0x00000100,
	NSCompressedFontMask = 0x00000200,
	NSFixedPitchFontMask = 0x00000400,
	NSUnitalicFontMask = 0x01000000
};

/* The options of the font collections (10.3 and later). */
enum {
	NSFontCollectionApplicationOnlyMask = 1 << 0
};

/* The tags of the font actions, for -modifyFont:. */
typedef enum {
	NSNoFontChangeAction = 0,
	NSViaPanelFontAction = 1,
	NSAddTraitFontAction = 2,
	NSSizeUpFontAction = 3,
	NSSizeDownFontAction = 4,
	NSHeavierFontAction = 5,
	NSLighterFontAction = 6,
	NSRemoveTraitFontAction = 7
} NSFontAction;

/* The object that keeps the selected font and changes fonts. */
@interface NSFontManager : NSObject {
@private
	void *_retro_NSFontManager_reserved[12];
}
+ (void)setFontPanelFactory:(Class)factoryId;
+ (void)setFontManagerFactory:(Class)factoryId;
+ (NSFontManager *)sharedFontManager;
- (BOOL)isMultiple;
- (NSFont *)selectedFont;
- (void)setSelectedFont:(NSFont *)fontObj isMultiple:(BOOL)flag;
- (void)setFontMenu:(NSMenu *)newMenu;
- (NSMenu *)fontMenu:(BOOL)create;
- (NSFontPanel *)fontPanel:(BOOL)create;
- (NSFont *)fontWithFamily:(NSString *)family traits:(NSFontTraitMask)traits weight:(int)weight size:(float)size;
- (NSFontTraitMask)traitsOfFont:(NSFont *)fontObj;
- (int)weightOfFont:(NSFont *)fontObj;
- (NSArray *)availableFonts;
- (NSArray *)availableFontFamilies;
- (NSArray *)availableMembersOfFontFamily:(NSString *)fam;
- (NSFont *)convertFont:(NSFont *)fontObj;
- (NSFont *)convertFont:(NSFont *)fontObj toSize:(float)size;
- (NSFont *)convertFont:(NSFont *)fontObj toFace:(NSString *)typeface;
- (NSFont *)convertFont:(NSFont *)fontObj toFamily:(NSString *)family;
- (NSFont *)convertFont:(NSFont *)fontObj toHaveTrait:(NSFontTraitMask)trait;
- (NSFont *)convertFont:(NSFont *)fontObj toNotHaveTrait:(NSFontTraitMask)trait;
- (NSFont *)convertWeight:(BOOL)upFlag ofFont:(NSFont *)fontObj;
- (BOOL)isEnabled;
- (void)setEnabled:(BOOL)flag;
- (SEL)action;
- (void)setAction:(SEL)aSelector;
- (BOOL)sendAction;
- (void)setDelegate:(id)anObject;
- (id)delegate;
- (NSString *)localizedNameForFamily:(NSString *)family face:(NSString *)faceKey;
- (void)setSelectedAttributes:(NSDictionary *)attributes isMultiple:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSDictionary *)convertAttributes:(NSDictionary *)attributes AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSArray *)availableFontNamesMatchingFontDescriptor:(NSFontDescriptor *)descriptor AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSArray *)collectionNames AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSArray *)fontDescriptorsInCollection:(NSString *)collectionNames AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)addCollection:(NSString *)collectionName options:(int)collectionOptions AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (BOOL)removeCollection:(NSString *)collectionName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)addFontDescriptors:(NSArray *)descriptors toCollection:(NSString *)collectionName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)removeFontDescriptor:(NSFontDescriptor *)descriptor fromCollection:(NSString *)collection AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSFontAction)currentFontAction AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSFontTraitMask)convertFontTraits:(NSFontTraitMask)traits AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setTarget:(id)aTarget AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)target AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)fontNamed:(NSString *)fName hasTraits:(NSFontTraitMask)someTraits;
- (NSArray *)availableFontNamesWithTraits:(NSFontTraitMask)someTraits;
- (void)addFontTrait:(id)sender;
- (void)removeFontTrait:(id)sender;
- (void)modifyFontViaPanel:(id)sender;
- (void)modifyFont:(id)sender;
- (void)orderFrontFontPanel:(id)sender;
- (void)orderFrontStylesPanel:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
@end

/* The methods that the delegate of the font manager can have. */
@interface NSObject (NSFontManagerDelegate)
- (BOOL)fontManager:(id)sender willIncludeFont:(NSString *)fontName;
@end

/* The method that the font manager sends to change the font. */
@interface NSObject (NSFontManagerResponderMethod)
- (void)changeFont:(id)sender;
@end
