/*
 * CGAffineTransform.h: affine transformation matrices of Quartz 2D.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGAFFINETRANSFORM_H_
#define CGAFFINETRANSFORM_H_

#include <CoreGraphics/CGGeometry.h>

CG_EXTERN_C_BEGIN

/* The matrix [a b 0; c d 0; tx ty 1]. */
struct CGAffineTransform {
	float a, b, c, d;
	float tx, ty;
};
typedef struct CGAffineTransform CGAffineTransform;

CG_EXTERN const CGAffineTransform CGAffineTransformIdentity;

CG_EXTERN CGAffineTransform CGAffineTransformMake(float a, float b, float c, float d, float tx, float ty);
CG_EXTERN CGAffineTransform CGAffineTransformMakeTranslation(float tx, float ty);
CG_EXTERN CGAffineTransform CGAffineTransformMakeScale(float sx, float sy);
CG_EXTERN CGAffineTransform CGAffineTransformMakeRotation(float angle);
CG_EXTERN CGAffineTransform CGAffineTransformTranslate(CGAffineTransform t, float tx, float ty);
CG_EXTERN CGAffineTransform CGAffineTransformScale(CGAffineTransform t, float sx, float sy);
CG_EXTERN CGAffineTransform CGAffineTransformRotate(CGAffineTransform t, float angle);
CG_EXTERN CGAffineTransform CGAffineTransformInvert(CGAffineTransform t);
CG_EXTERN CGAffineTransform CGAffineTransformConcat(CGAffineTransform t1, CGAffineTransform t2);
CG_EXTERN CGPoint CGPointApplyAffineTransform(CGPoint point, CGAffineTransform t);
CG_EXTERN CGSize CGSizeApplyAffineTransform(CGSize size, CGAffineTransform t);
CG_EXTERN bool CGAffineTransformIsIdentity(CGAffineTransform t);
CG_EXTERN bool CGAffineTransformEqualToTransform(CGAffineTransform t1, CGAffineTransform t2) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGRect CGRectApplyAffineTransform(CGRect rect, CGAffineTransform t);

CG_EXTERN_C_END

#endif
