/*
 * CIKernel.h: the kernels of Core Image, small programs in the Core
 * Image kernel language that compute one pixel (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#import <Foundation/Foundation.h>

/* A kernel routine. */
@interface CIKernel : NSObject {
	void *_priv;
}
/* Compile the kernels in the string S; return an array of CIKernel. */
+ (NSArray *)kernelsWithString:(NSString *)s;
- (NSString *)name;
/* Set the method of the filter that computes the region of interest. */
- (void)setROISelector:(SEL)method;
@end
