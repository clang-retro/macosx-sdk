/*
 * CIContext.h: the contexts that draw Core Image images into an OpenGL
 * context or a Quartz context (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#import <Foundation/Foundation.h>
#import <ApplicationServices/ApplicationServices.h>
#import <OpenGL/OpenGL.h>
#import <QuartzCore/CIImage.h>

/* The keys of the options dictionary of a context: the output and the
 * working color spaces (CGColorSpaceRef) and a request for the software
 * renderer (an NSNumber with a BOOL). */
extern NSString *kCIContextOutputColorSpace;
extern NSString *kCIContextWorkingColorSpace;
extern NSString *kCIContextUseSoftwareRenderer;

/* A destination for Core Image images. */
@interface CIContext : NSObject {
	void *_priv;
}
+ (CIContext *)contextWithCGLContext:(CGLContextObj)ctx pixelFormat:(CGLPixelFormatObj)pf
                             options:(NSDictionary *)dict;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
+ (CIContext *)contextWithCGLContext:(CGLContextObj)ctx pixelFormat:(CGLPixelFormatObj)pf
                          colorSpace:(CGColorSpaceRef)cs options:(NSDictionary *)dict
	AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
+ (CIContext *)contextWithCGContext:(CGContextRef)ctx options:(NSDictionary *)dict;
- (void)drawImage:(CIImage *)im atPoint:(CGPoint)p fromRect:(CGRect)src;
- (void)drawImage:(CIImage *)im inRect:(CGRect)dest fromRect:(CGRect)src;
- (CGImageRef)createCGImage:(CIImage *)im fromRect:(CGRect)r;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (CGImageRef)createCGImage:(CIImage *)im fromRect:(CGRect)r format:(CIFormat)f
                 colorSpace:(CGColorSpaceRef)cs AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
- (CGLayerRef)createCGLayerWithSize:(CGSize)size info:(CFDictionaryRef)d;
- (void)render:(CIImage *)im toBitmap:(void *)data rowBytes:(ptrdiff_t)rb bounds:(CGRect)r
        format:(CIFormat)f colorSpace:(CGColorSpaceRef)cs;
- (void)reclaimResources;
- (void)clearCaches;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101100
@protocol MTLCommandBuffer, MTLDevice, MTLTexture;

/* The contexts and the renders of 10.9 to 10.11. */
@interface CIContext (RetroNewerContext)
/* Make a context that uses the default GPU or the CPU (10.11). */
+ (CIContext *)context;
+ (CIContext *)contextWithOptions:(NSDictionary *)options;
/* Make a context that renders with a Metal device (10.11). */
+ (CIContext *)contextWithMTLDevice:(id <MTLDevice>)device;
+ (CIContext *)contextWithMTLDevice:(id <MTLDevice>)device options:(NSDictionary *)options;
/* Render an image to a Metal texture (10.11). */
- (void)render:(CIImage *)image toMTLTexture:(id <MTLTexture>)texture
		commandBuffer:(id <MTLCommandBuffer>)commandBuffer bounds:(CGRect)bounds
		colorSpace:(CGColorSpaceRef)colorSpace;
/* Render an image to a pixel buffer (10.11). */
- (void)render:(CIImage *)image toCVPixelBuffer:(CVPixelBufferRef)buffer;
- (void)render:(CIImage *)image toCVPixelBuffer:(CVPixelBufferRef)buffer bounds:(CGRect)bounds
		colorSpace:(CGColorSpaceRef)colorSpace;
/* The working color space and format of the context (10.11). */
- (CGColorSpaceRef)workingColorSpace;
- (CIFormat)workingFormat;
@end

/* The keys of the options of a context (10.9 to 10.12). */
extern NSString * const kCIContextWorkingFormat;
extern NSString * const kCIContextHighQualityDownsample;
extern NSString * const kCIContextOutputPremultiplied;
extern NSString * const kCIContextCacheIntermediates;
extern NSString * const kCIContextPriorityRequestLow;
#endif
