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

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
@class CIFilter;
@protocol MTLTexture;

/* The images and changes of images of 10.8 to 10.13. */
@interface CIImage (RetroNewerImages)
/* The metadata (for example the EXIF data) of the image (10.8). */
- (NSDictionary *)properties;
/* Clamp the image to its extent: the edge pixels repeat to infinity. */
- (CIImage *)imageByClampingToExtent;
/* Apply a filter with the image as its input image. */
- (CIImage *)imageByApplyingFilter:(NSString *)filterName
		withInputParameters:(NSDictionary *)params;
/* Put the image over DEST. */
- (CIImage *)imageByCompositingOverImage:(CIImage *)dest;
/* Return the change of position of a point that ORIENTATION gives. */
- (CGAffineTransform)imageTransformForOrientation:(int)orientation;
/* Turn the image as the EXIF orientation (1 to 8) tells. */
- (CIImage *)imageByApplyingOrientation:(int)orientation;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101100
/* Make an image from a Metal texture (10.11). */
+ (CIImage *)imageWithMTLTexture:(id <MTLTexture>)texture options:(NSDictionary *)options;
- (id)initWithMTLTexture:(id <MTLTexture>)texture options:(NSDictionary *)options;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101300
/* Apply a filter with the image as its input image (10.13). */
- (CIImage *)imageByApplyingFilter:(NSString *)filterName;
/* Make the alpha of each pixel 1 (10.13). */
- (CIImage *)imageBySettingAlphaOneInExtent:(CGRect)extent;
/* Blur the image with a Gaussian blur of SIGMA (10.13). */
- (CIImage *)imageByApplyingGaussianBlurWithSigma:(double)sigma;
/* Turn the image as the image property orientation tells (10.13). */
- (CIImage *)imageByApplyingCGOrientation:(CGImagePropertyOrientation)orientation;
- (CGAffineTransform)imageTransformForCGOrientation:(CGImagePropertyOrientation)orientation;
#endif
@end

/* The keys of the options of the image (10.8 to 10.13). */
extern NSString * const kCIImageProperties;
extern NSString * const kCIImageApplyOrientationProperty;
extern NSString * const kCIImageNearestSampling;
#endif
