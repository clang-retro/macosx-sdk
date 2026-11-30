/*
 * CIImage.h: the images of Core Image (10.4 and later). An image is a
 * recipe: Core Image makes the pixels only when a context draws it.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#import <Foundation/Foundation.h>
#import <ApplicationServices/ApplicationServices.h>
#import <QuartzCore/CoreVideo.h>

@class CIColor, CIFilterShape;

/* The pixel format of the bitmap data of an image. */
typedef int CIFormat;

extern CIFormat kCIFormatARGB8;
extern CIFormat kCIFormatRGBA16;
extern CIFormat kCIFormatRGBAf;
extern CIFormat kCIFormatRGBAh;
extern CIFormat kCIFormatRGBA8;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern CIFormat kCIFormatBGRA8 AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The key of the options dictionary for the color space of the image
 * (a CGColorSpaceRef, or NSNull for no color matching). */
extern NSString *kCIImageColorSpace;

/* An image. */
@interface CIImage : NSObject <NSCoding, NSCopying> {
	void *_state;
	void *_priv;
}
+ (CIImage *)imageWithCGImage:(CGImageRef)image;
+ (CIImage *)imageWithCGImage:(CGImageRef)image options:(NSDictionary *)d;
+ (CIImage *)imageWithCGLayer:(CGLayerRef)layer;
+ (CIImage *)imageWithCGLayer:(CGLayerRef)layer options:(NSDictionary *)d;
+ (CIImage *)imageWithBitmapData:(NSData *)d bytesPerRow:(size_t)bpr size:(CGSize)size
                          format:(CIFormat)f colorSpace:(CGColorSpaceRef)c;
+ (CIImage *)imageWithTexture:(unsigned int)name size:(CGSize)size flipped:(BOOL)flag
                   colorSpace:(CGColorSpaceRef)cs;
+ (CIImage *)imageWithContentsOfURL:(NSURL *)url;
+ (CIImage *)imageWithContentsOfURL:(NSURL *)url options:(NSDictionary *)d;
+ (CIImage *)imageWithData:(NSData *)data;
+ (CIImage *)imageWithData:(NSData *)data options:(NSDictionary *)d;
+ (CIImage *)imageWithCVImageBuffer:(CVImageBufferRef)imageBuffer;
+ (CIImage *)imageWithCVImageBuffer:(CVImageBufferRef)imageBuffer options:(NSDictionary *)dict;
+ (CIImage *)imageWithColor:(CIColor *)color;
+ (CIImage *)emptyImage;
- (id)initWithCGImage:(CGImageRef)image;
- (id)initWithCGImage:(CGImageRef)image options:(NSDictionary *)d;
- (id)initWithCGLayer:(CGLayerRef)layer;
- (id)initWithCGLayer:(CGLayerRef)layer options:(NSDictionary *)d;
- (id)initWithData:(NSData *)data;
- (id)initWithData:(NSData *)data options:(NSDictionary *)d;
- (id)initWithBitmapData:(NSData *)d bytesPerRow:(size_t)bpr size:(CGSize)size
                  format:(CIFormat)f colorSpace:(CGColorSpaceRef)c;
- (id)initWithTexture:(unsigned int)name size:(CGSize)size flipped:(BOOL)flag colorSpace:(CGColorSpaceRef)cs;
- (id)initWithContentsOfURL:(NSURL *)url;
- (id)initWithContentsOfURL:(NSURL *)url options:(NSDictionary *)d;
- (id)initWithCVImageBuffer:(CVImageBufferRef)imageBuffer;
- (id)initWithCVImageBuffer:(CVImageBufferRef)imageBuffer options:(NSDictionary *)dict;
- (id)initWithColor:(CIColor *)color;
- (CIImage *)imageByApplyingTransform:(CGAffineTransform)matrix;
- (CIImage *)imageByCroppingToRect:(CGRect)r;
- (CGRect)extent;
- (CIFilterShape *)definition;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSURL *)url AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (CGColorSpaceRef)colorSpace AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
