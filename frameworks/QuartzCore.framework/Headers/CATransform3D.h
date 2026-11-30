/*
 * CATransform3D.h: the 4x4 transforms of the layers of Core Animation
 * (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#ifndef CATRANSFORM_H
#define CATRANSFORM_H

#include <QuartzCore/CABase.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* A homogeneous 4x4 matrix. A point is a row vector, multiplied on the
 * left of the matrix. */
struct CATransform3D {
	CGFloat m11, m12, m13, m14;
	CGFloat m21, m22, m23, m24;
	CGFloat m31, m32, m33, m34;
	CGFloat m41, m42, m43, m44;
};
typedef struct CATransform3D CATransform3D;

/* The identity transform. */
CA_EXTERN const CATransform3D CATransform3DIdentity AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CA_EXTERN bool CATransform3DIsIdentity(CATransform3D t) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN bool CATransform3DEqualToTransform(CATransform3D a, CATransform3D b)
	AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN CATransform3D CATransform3DMakeTranslation(CGFloat tx, CGFloat ty, CGFloat tz)
	AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN CATransform3D CATransform3DMakeScale(CGFloat sx, CGFloat sy, CGFloat sz)
	AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
/* Rotate by ANGLE radians about the vector (X, Y, Z). */
CA_EXTERN CATransform3D CATransform3DMakeRotation(CGFloat angle, CGFloat x, CGFloat y, CGFloat z)
	AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN CATransform3D CATransform3DTranslate(CATransform3D t, CGFloat tx, CGFloat ty, CGFloat tz)
	AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN CATransform3D CATransform3DScale(CATransform3D t, CGFloat sx, CGFloat sy, CGFloat sz)
	AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN CATransform3D CATransform3DRotate(CATransform3D t, CGFloat angle, CGFloat x, CGFloat y, CGFloat z)
	AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
/* Return A followed by B: A * B. */
CA_EXTERN CATransform3D CATransform3DConcat(CATransform3D a, CATransform3D b)
	AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
/* Return the inverse of T, or T when T has no inverse. */
CA_EXTERN CATransform3D CATransform3DInvert(CATransform3D t) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN CATransform3D CATransform3DMakeAffineTransform(CGAffineTransform m)
	AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN bool CATransform3DIsAffine(CATransform3D t) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CA_EXTERN CGAffineTransform CATransform3DGetAffineTransform(CATransform3D t)
	AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#ifdef __OBJC__
#import <Foundation/NSValue.h>

/* Transforms in NSValue objects, for key-value coding. */
@interface NSValue (CATransform3DAdditions)
+ (NSValue *)valueWithCATransform3D:(CATransform3D)t;
- (CATransform3D)CATransform3DValue;
@end
#endif

#endif /* 10.5 */

#endif
