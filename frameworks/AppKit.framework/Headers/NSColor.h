/*
 * NSColor.h: colors.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

@class NSString;

/* A color. NSColor has no instance variables of its own: its
 * subclasses hold the components. */
@interface NSColor : NSObject <NSCopying, NSCoding>
+ (NSColor *)colorWithCalibratedWhite:(float)white alpha:(float)alpha;
+ (NSColor *)colorWithCalibratedRed:(float)red green:(float)green blue:(float)blue alpha:(float)alpha;
+ (NSColor *)colorWithDeviceWhite:(float)white alpha:(float)alpha;
+ (NSColor *)colorWithDeviceRed:(float)red green:(float)green blue:(float)blue alpha:(float)alpha;
+ (NSColor *)blackColor;
+ (NSColor *)darkGrayColor;
+ (NSColor *)lightGrayColor;
+ (NSColor *)whiteColor;
+ (NSColor *)grayColor;
+ (NSColor *)redColor;
+ (NSColor *)greenColor;
+ (NSColor *)blueColor;
+ (NSColor *)clearColor;
+ (NSColor *)windowBackgroundColor;
+ (NSColor *)controlColor;
+ (NSColor *)textColor;
+ (NSColor *)textBackgroundColor;
+ (NSColor *)selectedTextBackgroundColor;
- (void)set;
- (void)setFill AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setStroke AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSString *)colorSpaceName;
- (NSColor *)colorUsingColorSpaceName:(NSString *)colorSpace;
- (NSColor *)colorWithAlphaComponent:(float)alpha;
- (float)redComponent;
- (float)greenComponent;
- (float)blueComponent;
- (float)whiteComponent;
- (float)alphaComponent;
- (void)getRed:(float *)red green:(float *)green blue:(float *)blue alpha:(float *)alpha;
@end

/* Posted when the user changes a system color. */
APPKIT_EXTERN NSString *NSSystemColorsDidChangeNotification;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Colors in the sRGB and generic gamma 2.2 color spaces (10.7 and later). */
@interface NSColor (NSColorSpaces107)
+ (NSColor *)colorWithSRGBRed:(CGFloat)red green:(CGFloat)green blue:(CGFloat)blue alpha:(CGFloat)alpha;
+ (NSColor *)colorWithGenericGamma22White:(CGFloat)white alpha:(CGFloat)alpha;
@end
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
#import <ApplicationServices/ApplicationServices.h>

/* Core Graphics colors (10.8 and later). */
@interface NSColor (NSCGColor)
+ (NSColor *)colorWithCGColor:(CGColorRef)cgColor;
- (CGColorRef)CGColor;
@end
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1090
/* Colors in the generic RGB and gray color spaces (10.9 and later). */
@interface NSColor (NSGenericColors)
+ (NSColor *)colorWithWhite:(CGFloat)white alpha:(CGFloat)alpha;
+ (NSColor *)colorWithRed:(CGFloat)red green:(CGFloat)green blue:(CGFloat)blue alpha:(CGFloat)alpha;
+ (NSColor *)colorWithHue:(CGFloat)hue saturation:(CGFloat)saturation brightness:(CGFloat)brightness alpha:(CGFloat)alpha;
@end
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
/* The text colors and the system colors (10.10 and later). They change
 * with the appearance. */
@interface NSColor (NSSemanticColors)
+ (NSColor *)labelColor;
+ (NSColor *)secondaryLabelColor;
+ (NSColor *)tertiaryLabelColor;
+ (NSColor *)quaternaryLabelColor;
+ (NSColor *)linkColor;
+ (NSColor *)systemRedColor;
+ (NSColor *)systemGreenColor;
+ (NSColor *)systemBlueColor;
+ (NSColor *)systemOrangeColor;
+ (NSColor *)systemYellowColor;
+ (NSColor *)systemBrownColor;
+ (NSColor *)systemPinkColor;
+ (NSColor *)systemPurpleColor;
+ (NSColor *)systemGrayColor;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101300
/* A color of an asset catalog (10.13 and later). */
+ (NSColor *)colorNamed:(NSString *)name;
+ (NSColor *)findHighlightColor;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101400
/* The colors of the dark appearance and of the accent color
 * (10.14 and later). */
+ (NSColor *)controlAccentColor;
+ (NSColor *)separatorColor;
+ (NSColor *)selectedContentBackgroundColor;
+ (NSColor *)unemphasizedSelectedContentBackgroundColor;
+ (NSColor *)unemphasizedSelectedTextBackgroundColor;
+ (NSColor *)unemphasizedSelectedTextColor;
#endif
@end
#endif
