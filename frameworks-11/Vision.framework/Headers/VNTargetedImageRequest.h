/*
 * VNTargetedImageRequest.h: the base class of the requests that compare
 * the image of the handler with a second (targeted) image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNRequest.h>
#import <QuartzCore/CoreVideo.h>
#import <QuartzCore/CIImage.h>

@interface VNTargetedImageRequest : VNImageBasedRequest
- (instancetype)initWithTargetedCVPixelBuffer:(CVPixelBufferRef)pixelBuffer
		options:(NSDictionary *)options;
- (instancetype)initWithTargetedCVPixelBuffer:(CVPixelBufferRef)pixelBuffer
		options:(NSDictionary *)options
		completionHandler:(VNRequestCompletionHandler)completionHandler;
- (instancetype)initWithTargetedCGImage:(CGImageRef)cgImage options:(NSDictionary *)options;
- (instancetype)initWithTargetedCGImage:(CGImageRef)cgImage options:(NSDictionary *)options
		completionHandler:(VNRequestCompletionHandler)completionHandler;
- (instancetype)initWithTargetedCIImage:(CIImage *)ciImage options:(NSDictionary *)options;
- (instancetype)initWithTargetedImageURL:(NSURL *)imageURL options:(NSDictionary *)options;
- (instancetype)initWithTargetedImageData:(NSData *)imageData options:(NSDictionary *)options;
@end
