/*
 * CISampler.h: the samplers that read the pixels of an image for a
 * kernel (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#import <Foundation/Foundation.h>
#import <ApplicationServices/ApplicationServices.h>

@class CIImage, CIFilterShape;

/* A sampler of an image. */
@interface CISampler : NSObject <NSCopying> {
	void *_priv;
}
+ (CISampler *)samplerWithImage:(CIImage *)im;
+ (CISampler *)samplerWithImage:(CIImage *)im keysAndValues:(id)key0, ...;
+ (CISampler *)samplerWithImage:(CIImage *)im options:(NSDictionary *)dict;
- (id)initWithImage:(CIImage *)im;
- (id)initWithImage:(CIImage *)im keysAndValues:(id)key0, ...;
- (id)initWithImage:(CIImage *)im options:(NSDictionary *)dict;
- (CIFilterShape *)definition;
- (CGRect)extent;
@end

/* The keys of the options of a sampler and their values. */
extern NSString *kCISamplerAffineMatrix;
extern NSString *kCISamplerWrapMode;
extern NSString *kCISamplerFilterMode;
extern NSString *kCISamplerWrapBlack;
extern NSString *kCISamplerWrapClamp;
extern NSString *kCISamplerFilterNearest;
extern NSString *kCISamplerFilterLinear;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The key of the color space of a sampler: a CGColorSpaceRef (10.5). */
extern NSString *kCISamplerColorSpace AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
