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
