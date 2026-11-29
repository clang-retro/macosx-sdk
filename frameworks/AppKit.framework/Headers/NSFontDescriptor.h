/*
 * NSFontDescriptor.h: descriptions of fonts by their attributes (10.3
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

@class NSAffineTransform, NSArray, NSDictionary, NSSet, NSString;

/* The symbolic traits of a font (10.4 and later). */
typedef uint32_t NSFontSymbolicTraits;

/* The classes of a font family (10.4 and later). */
typedef unsigned int NSFontFamilyClass;
enum {
	NSFontUnknownClass = 0 << 28,
	NSFontOldStyleSerifsClass = 1 << 28,
	NSFontTransitionalSerifsClass = 2 << 28,
	NSFontModernSerifsClass = 3 << 28,
	NSFontClarendonSerifsClass = 4 << 28,
	NSFontSlabSerifsClass = 5 << 28,
	NSFontFreeformSerifsClass = 7 << 28,
	NSFontSansSerifClass = 8U << 28,
	NSFontOrnamentalsClass = 9U << 28,
	NSFontScriptsClass = 10U << 28,
	NSFontSymbolicClass = 12U << 28
};
enum {
	NSFontFamilyClassMask = 0xF0000000
};

/* The symbolic traits (10.4 and later). */
enum {
	NSFontItalicTrait = (1 << 0),
	NSFontBoldTrait = (1 << 1),
	NSFontExpandedTrait = (1 << 5),
	NSFontCondensedTrait = (1 << 6),
	NSFontMonoSpaceTrait = (1 << 10),
	NSFontVerticalTrait = (1 << 11),
	NSFontUIOptimizedTrait = (1 << 12)
};

/* A description of a font: a dictionary of attributes. */
@interface NSFontDescriptor : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSFontDescriptor_reserved[6];
}
- (NSString *)postscriptName AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (float)pointSize AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSAffineTransform *)matrix AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSFontSymbolicTraits)symbolicTraits AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)objectForKey:(NSString *)anAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSDictionary *)fontAttributes;
+ (NSFontDescriptor *)fontDescriptorWithFontAttributes:(NSDictionary *)attributes;
+ (NSFontDescriptor *)fontDescriptorWithName:(NSString *)fontName size:(float)size;
+ (NSFontDescriptor *)fontDescriptorWithName:(NSString *)fontName matrix:(NSAffineTransform *)matrix AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)initWithFontAttributes:(NSDictionary *)attributes;
- (NSArray *)matchingFontDescriptorsWithMandatoryKeys:(NSSet *)mandatoryKeys AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSFontDescriptor *)matchingFontDescriptorWithMandatoryKeys:(NSSet *)mandatoryKeys AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSFontDescriptor *)fontDescriptorByAddingAttributes:(NSDictionary *)attributes AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSFontDescriptor *)fontDescriptorWithSymbolicTraits:(NSFontSymbolicTraits)symbolicTraits AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSFontDescriptor *)fontDescriptorWithSize:(float)newPointSize AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSFontDescriptor *)fontDescriptorWithMatrix:(NSAffineTransform *)matrix AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSFontDescriptor *)fontDescriptorWithFace:(NSString *)newFace AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSFontDescriptor *)fontDescriptorWithFamily:(NSString *)newFamily AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
@end

/* The keys of the attributes of a font descriptor. */
APPKIT_EXTERN NSString *NSFontFamilyAttribute;
APPKIT_EXTERN NSString *NSFontNameAttribute;
APPKIT_EXTERN NSString *NSFontFaceAttribute;
APPKIT_EXTERN NSString *NSFontSizeAttribute;
APPKIT_EXTERN NSString *NSFontVisibleNameAttribute;
APPKIT_EXTERN NSString *NSFontColorAttribute;
APPKIT_EXTERN NSString *NSFontMatrixAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSFontVariationAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSFontCharacterSetAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSFontCascadeListAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSFontTraitsAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSFontFixedAdvanceAttribute AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSFontFeatureSettingsAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *NSFontSymbolicTrait AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSFontWeightTrait AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSFontWidthTrait AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSFontSlantTrait AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSFontVariationAxisIdentifierKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSFontVariationAxisMinimumValueKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSFontVariationAxisMaximumValueKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSFontVariationAxisDefaultValueKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSFontVariationAxisNameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSFontFeatureTypeIdentifierKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
APPKIT_EXTERN NSString *NSFontFeatureSelectorIdentifierKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
