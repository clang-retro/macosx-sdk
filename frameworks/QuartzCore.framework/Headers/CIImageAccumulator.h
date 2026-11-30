/*
 * CIImageAccumulator.h: an image that a program changes step by step,
 * for example in a paint program (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#import <QuartzCore/CIImage.h>

/* An image buffer that keeps its contents between changes. */
@interface CIImageAccumulator : NSObject {
	void *_state;
}
+ (id)imageAccumulatorWithExtent:(CGRect)r format:(CIFormat)f;
- (id)initWithExtent:(CGRect)r format:(CIFormat)f;
- (CGRect)extent;
- (CIFormat)format;
- (CIImage *)image;
- (void)setImage:(CIImage *)im;
- (void)setImage:(CIImage *)im dirtyRect:(CGRect)r;
- (void)clear;
@end
