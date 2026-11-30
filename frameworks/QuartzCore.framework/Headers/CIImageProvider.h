/*
 * CIImageProvider.h: images whose pixels come from a provider object
 * on request (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#import <QuartzCore/CIImage.h>

/* Make an image whose pixels the object P gives tile by tile. */
@interface CIImage (CIImageProvider)
+ (CIImage *)imageWithImageProvider:(id)p size:(size_t)width :(size_t)height format:(CIFormat)f
                         colorSpace:(CGColorSpaceRef)cs options:(NSDictionary *)dict;
- (id)initWithImageProvider:(id)p size:(size_t)width :(size_t)height format:(CIFormat)f
                 colorSpace:(CGColorSpaceRef)cs options:(NSDictionary *)dict;
@end

/* The method that the provider object of an image implements: write the
 * pixels of the rectangle to DATA. */
@interface NSObject (CIImageProvider)
- (void)provideImageData:(void *)data bytesPerRow:(size_t)rowbytes origin:(size_t)x :(size_t)y
                    size:(size_t)width :(size_t)height userInfo:(id)info;
@end

/* The keys of the options dictionary of an image provider: the size of
 * the tiles (an NSArray of two numbers, or NSNull for one tile) and the
 * object for the userInfo argument. */
extern NSString *kCIImageProviderTileSize;
extern NSString *kCIImageProviderUserInfo;
