/*
 * CIVector.h: a vector of CGFloat values for the arguments of Core Image
 * filters and kernels (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#import <Foundation/Foundation.h>
#import <ApplicationServices/ApplicationServices.h>

/* A vector of one or more CGFloat values. */
@interface CIVector : NSObject <NSCopying, NSCoding> {
	size_t _count;
	union {
		CGFloat vec[4];
		CGFloat *ptr;
	} _u;
}
+ (CIVector *)vectorWithValues:(const CGFloat *)values count:(size_t)count;
+ (CIVector *)vectorWithX:(CGFloat)x;
+ (CIVector *)vectorWithX:(CGFloat)x Y:(CGFloat)y;
+ (CIVector *)vectorWithX:(CGFloat)x Y:(CGFloat)y Z:(CGFloat)z;
+ (CIVector *)vectorWithX:(CGFloat)x Y:(CGFloat)y Z:(CGFloat)z W:(CGFloat)w;
+ (CIVector *)vectorWithString:(NSString *)representation;
- (id)initWithValues:(const CGFloat *)values count:(size_t)count;
- (id)initWithX:(CGFloat)x;
- (id)initWithX:(CGFloat)x Y:(CGFloat)y;
- (id)initWithX:(CGFloat)x Y:(CGFloat)y Z:(CGFloat)z;
- (id)initWithX:(CGFloat)x Y:(CGFloat)y Z:(CGFloat)z W:(CGFloat)w;
- (id)initWithString:(NSString *)representation;
- (CGFloat)valueAtIndex:(size_t)index;
- (size_t)count;
- (CGFloat)X;
- (CGFloat)Y;
- (CGFloat)Z;
- (CGFloat)W;
- (NSString *)stringRepresentation;
@end
