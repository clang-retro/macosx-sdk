/*
 * CIColor.h: a color with a Quartz color space for Core Image (10.4 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#import <Foundation/Foundation.h>
#import <ApplicationServices/ApplicationServices.h>

/* The color components and the color space of a Core Image color. */
@interface CIColor : NSObject <NSCoding, NSCopying> {
	void *_priv;
	void *_pad[3];
}
+ (CIColor *)colorWithCGColor:(CGColorRef)c;
+ (CIColor *)colorWithRed:(CGFloat)r green:(CGFloat)g blue:(CGFloat)b alpha:(CGFloat)a;
+ (CIColor *)colorWithRed:(CGFloat)r green:(CGFloat)g blue:(CGFloat)b;
+ (CIColor *)colorWithString:(NSString *)representation;
- (id)initWithCGColor:(CGColorRef)c;
- (size_t)numberOfComponents;
- (const CGFloat *)components;
- (CGFloat)alpha;
- (CGColorSpaceRef)colorSpace;
- (CGFloat)red;
- (CGFloat)green;
- (CGFloat)blue;
- (NSString *)stringRepresentation;
@end
