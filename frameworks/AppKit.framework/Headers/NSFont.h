/*
 * NSFont.h: the fonts of AppKit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSString.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

@class NSAffineTransform, NSArray, NSCharacterSet, NSDictionary, NSFontDescriptor, NSGraphicsContext;

/* A glyph number of a font. */
typedef unsigned int NSGlyph;

/* The special glyph numbers. */
enum {
	NSControlGlyph = 0x00FFFFFF,
	NSNullGlyph = 0x0
};

/* The rendering modes of a font (10.4 and later). */
typedef enum {
	NSFontDefaultRenderingMode = 0,
	NSFontAntialiasedRenderingMode = 1,
	NSFontIntegerAdvancementsRenderingMode = 2,
	NSFontAntialiasedIntegerAdvancementsRenderingMode = 3
} NSFontRenderingMode;

/* What a font does with a glyph that is not there. */
typedef enum {
	NSOneByteGlyphPacking,
	NSJapaneseEUCGlyphPacking,
	NSAsciiWithDoubleByteEUCGlyphPacking,
	NSTwoByteGlyphPacking,
	NSFourByteGlyphPacking,
	NSNativeShortGlyphPacking
} NSMultibyteGlyphPacking;

APPKIT_EXTERN const float *NSFontIdentityMatrix;

/* The keys of the global values of the Adobe Font Metrics (AFM) file of
 * a font. */
APPKIT_EXTERN NSString *NSAFMFamilyName;
APPKIT_EXTERN NSString *NSAFMFontName;
APPKIT_EXTERN NSString *NSAFMFormatVersion;
APPKIT_EXTERN NSString *NSAFMFullName;
APPKIT_EXTERN NSString *NSAFMNotice;
APPKIT_EXTERN NSString *NSAFMVersion;
APPKIT_EXTERN NSString *NSAFMWeight;
APPKIT_EXTERN NSString *NSAFMEncodingScheme;
APPKIT_EXTERN NSString *NSAFMCharacterSet;
APPKIT_EXTERN NSString *NSAFMCapHeight;
APPKIT_EXTERN NSString *NSAFMXHeight;
APPKIT_EXTERN NSString *NSAFMAscender;
APPKIT_EXTERN NSString *NSAFMDescender;
APPKIT_EXTERN NSString *NSAFMUnderlinePosition;
APPKIT_EXTERN NSString *NSAFMUnderlineThickness;
APPKIT_EXTERN NSString *NSAFMItalicAngle;
APPKIT_EXTERN NSString *NSAFMMappingScheme;

/* A font of a family, a face and a size. */
@interface NSFont : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSFont_reserved[5];
}
+ (NSFont *)fontWithName:(NSString *)fontName size:(float)fontSize;
+ (NSFont *)fontWithName:(NSString *)fontName matrix:(const float *)fontMatrix;
+ (NSFont *)fontWithDescriptor:(NSFontDescriptor *)fontDescriptor size:(float)fontSize AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (NSFont *)fontWithDescriptor:(NSFontDescriptor *)fontDescriptor textTransform:(NSAffineTransform *)textTransform AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
+ (NSFont *)userFontOfSize:(float)fontSize;
+ (NSFont *)userFixedPitchFontOfSize:(float)fontSize;
+ (void)setUserFont:(NSFont *)aFont;
+ (void)setUserFixedPitchFont:(NSFont *)aFont;
+ (NSFont *)systemFontOfSize:(float)fontSize;
+ (NSFont *)boldSystemFontOfSize:(float)fontSize;
+ (NSFont *)labelFontOfSize:(float)fontSize;
+ (NSFont *)titleBarFontOfSize:(float)fontSize;
+ (NSFont *)menuFontOfSize:(float)fontSize;
+ (NSFont *)menuBarFontOfSize:(float)fontSize AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
+ (NSFont *)messageFontOfSize:(float)fontSize;
+ (NSFont *)paletteFontOfSize:(float)fontSize;
+ (NSFont *)toolTipsFontOfSize:(float)fontSize;
+ (NSFont *)controlContentFontOfSize:(float)fontSize;
+ (float)systemFontSize;
+ (float)smallSystemFontSize;
+ (float)labelFontSize;
+ (float)systemFontSizeForControlSize:(int)controlSize AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (float)pointSize;
- (NSString *)fontName;
- (NSString *)familyName;
- (NSString *)displayName;
- (NSFontDescriptor *)fontDescriptor AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (const float *)matrix;
- (NSAffineTransform *)textTransform AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (unsigned)numberOfGlyphs;
- (float)underlinePosition;
- (float)underlineThickness;
- (float)italicAngle;
- (float)capHeight;
- (float)xHeight;
- (float)ascender;
- (float)descender;
- (float)leading AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)isFixedPitch;
- (NSRect)boundingRectForFont;
- (NSSize)maximumAdvancement;
- (NSCharacterSet *)coveredCharacterSet;
- (NSStringEncoding)mostCompatibleStringEncoding;
- (NSGlyph)glyphWithName:(NSString *)aName;
- (NSRect)boundingRectForGlyph:(NSGlyph)aGlyph;
- (NSSize)advancementForGlyph:(NSGlyph)ag;
- (void)getBoundingRects:(NSRectArray)bounds forGlyphs:(const NSGlyph *)glyphs count:(unsigned)glyphCount AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)getAdvancements:(NSSizeArray)advancements forGlyphs:(const NSGlyph *)glyphs count:(unsigned)glyphCount AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)getAdvancements:(NSSizeArray)advancements forPackedGlyphs:(const void *)packedGlyphs length:(unsigned)length AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)set;
- (void)setInContext:(NSGraphicsContext *)graphicsContext AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSFont *)printerFont;
- (NSFont *)screenFont;
- (NSFont *)screenFontWithRenderingMode:(NSFontRenderingMode)renderingMode AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSFontRenderingMode)renderingMode AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
@end

/* Convert glyphs into the packed form of a font. */
APPKIT_EXTERN int NSConvertGlyphsToPackedGlyphs(NSGlyph *glBuf, int count, NSMultibyteGlyphPacking packing, char *packedGlyphs);

/* The notification that a font is antialiased or not. */
APPKIT_EXTERN NSString *NSAntialiasThresholdChangedNotification AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
APPKIT_EXTERN NSString *NSFontSetChangedNotification AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
