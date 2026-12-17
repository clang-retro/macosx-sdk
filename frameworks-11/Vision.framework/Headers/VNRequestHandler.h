/*
 * VNRequestHandler.h: the objects that do requests on one image, or on
 * a sequence of images.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Vision documentation.
 */
#import <Vision/VNDefines.h>
#import <ApplicationServices/ApplicationServices.h>
#import <QuartzCore/CoreVideo.h>
#import <QuartzCore/CIImage.h>

/* The keys of the options of a handler. */
typedef NSString *VNImageOption;
VN_EXPORT VNImageOption const VNImageOptionProperties;
VN_EXPORT VNImageOption const VNImageOptionCameraIntrinsics;
VN_EXPORT VNImageOption const VNImageOptionCIContext;

/* Do requests on one image. */
@interface VNImageRequestHandler : NSObject
- (instancetype)init UNAVAILABLE_ATTRIBUTE;
- (instancetype)initWithCVPixelBuffer:(CVPixelBufferRef)pixelBuffer options:(NSDictionary *)options;
- (instancetype)initWithCVPixelBuffer:(CVPixelBufferRef)pixelBuffer
		orientation:(CGImagePropertyOrientation)orientation options:(NSDictionary *)options;
- (instancetype)initWithCGImage:(CGImageRef)image options:(NSDictionary *)options;
- (instancetype)initWithCGImage:(CGImageRef)image
		orientation:(CGImagePropertyOrientation)orientation options:(NSDictionary *)options;
- (instancetype)initWithCIImage:(CIImage *)image options:(NSDictionary *)options;
- (instancetype)initWithCIImage:(CIImage *)image
		orientation:(CGImagePropertyOrientation)orientation options:(NSDictionary *)options;
- (instancetype)initWithURL:(NSURL *)imageURL options:(NSDictionary *)options;
- (instancetype)initWithURL:(NSURL *)imageURL
		orientation:(CGImagePropertyOrientation)orientation options:(NSDictionary *)options;
- (instancetype)initWithData:(NSData *)imageData options:(NSDictionary *)options;
- (instancetype)initWithData:(NSData *)imageData
		orientation:(CGImagePropertyOrientation)orientation options:(NSDictionary *)options;
/* Do the requests (VNRequest objects). Return NO on an error. */
- (BOOL)performRequests:(NSArray *)requests error:(NSError **)error;
@end

/* Do requests on a sequence of images, for example for tracking. */
@interface VNSequenceRequestHandler : NSObject
- (instancetype)init;
- (BOOL)performRequests:(NSArray *)requests onCVPixelBuffer:(CVPixelBufferRef)pixelBuffer
		error:(NSError **)error;
- (BOOL)performRequests:(NSArray *)requests onCVPixelBuffer:(CVPixelBufferRef)pixelBuffer
		orientation:(CGImagePropertyOrientation)orientation error:(NSError **)error;
- (BOOL)performRequests:(NSArray *)requests onCGImage:(CGImageRef)image error:(NSError **)error;
- (BOOL)performRequests:(NSArray *)requests onCGImage:(CGImageRef)image
		orientation:(CGImagePropertyOrientation)orientation error:(NSError **)error;
- (BOOL)performRequests:(NSArray *)requests onCIImage:(CIImage *)image error:(NSError **)error;
- (BOOL)performRequests:(NSArray *)requests onImageURL:(NSURL *)imageURL error:(NSError **)error;
- (BOOL)performRequests:(NSArray *)requests onImageData:(NSData *)imageData error:(NSError **)error;
@end
