/*
 * NSAffineTransform.h: two-dimensional affine transformations.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>

/* The matrix [m11 m12 0; m21 m22 0; tX tY 1]. */
typedef struct {
	float m11, m12, m21, m22;
	float tX, tY;
} NSAffineTransformStruct;

/* A transformation of the coordinates of a plane. */
@interface NSAffineTransform : NSObject <NSCopying, NSCoding> {
@private
	NSAffineTransformStruct _retro_transformStruct;
}
+ (NSAffineTransform *)transform;
- (id)initWithTransform:(NSAffineTransform *)transform;
- (void)translateXBy:(float)deltaX yBy:(float)deltaY;
- (void)rotateByDegrees:(float)angle;
- (void)rotateByRadians:(float)angle;
- (void)scaleBy:(float)scale;
- (void)scaleXBy:(float)scaleX yBy:(float)scaleY;
- (void)invert;
- (void)appendTransform:(NSAffineTransform *)transform;
- (void)prependTransform:(NSAffineTransform *)transform;
- (NSPoint)transformPoint:(NSPoint)aPoint;
- (NSSize)transformSize:(NSSize)aSize;
- (NSAffineTransformStruct)transformStruct;
- (void)setTransformStruct:(NSAffineTransformStruct)transformStruct;
@end
