/*
 * GLKQuaternion.h: the functions of a quaternion.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#ifndef __GLK_QUATERNION_H
#define __GLK_QUATERNION_H

#include <math.h>
#include <stddef.h>
#import <GLKit/GLKitBase.h>
#import <GLKit/GLKMathTypes.h>
#import <GLKit/GLKVector3.h>
#import <GLKit/GLKVector4.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The identity quaternion. */
GLK_EXTERN const GLKQuaternion GLKQuaternionIdentity;

/* Return a quaternion with the components X, Y, Z and W. */
GLK_INLINE GLKQuaternion GLKQuaternionMake(float x, float y, float z, float w)
{
	GLKQuaternion q = { { { x, y, z }, w } };
	return q;
}

/* Return a quaternion from VECTOR and SCALAR. */
GLK_INLINE GLKQuaternion GLKQuaternionMakeWithVector3(GLKVector3 vector, float scalar)
{
	GLKQuaternion q = { { vector, scalar } };
	return q;
}

/* Return a quaternion for a rotation of RADIANS around the axis X, Y, Z. */
GLK_INLINE GLKQuaternion GLKQuaternionMakeWithAngleAndAxis(float radians, float x, float y, float z)
{
	float halfAngle = radians * 0.5f;
	float scale = sinf(halfAngle);
	return GLKQuaternionMake(scale * x, scale * y, scale * z, cosf(halfAngle));
}

/* Return the sum, difference or product of the quaternions. */
GLK_INLINE GLKQuaternion GLKQuaternionAdd(GLKQuaternion quaternionLeft, GLKQuaternion quaternionRight)
{
	return GLKQuaternionMake(quaternionLeft.q[0] + quaternionRight.q[0], quaternionLeft.q[1] + quaternionRight.q[1],
	                         quaternionLeft.q[2] + quaternionRight.q[2], quaternionLeft.q[3] + quaternionRight.q[3]);
}
GLK_INLINE GLKQuaternion GLKQuaternionSubtract(GLKQuaternion quaternionLeft, GLKQuaternion quaternionRight)
{
	return GLKQuaternionMake(quaternionLeft.q[0] - quaternionRight.q[0], quaternionLeft.q[1] - quaternionRight.q[1],
	                         quaternionLeft.q[2] - quaternionRight.q[2], quaternionLeft.q[3] - quaternionRight.q[3]);
}
GLK_INLINE GLKQuaternion GLKQuaternionMultiply(GLKQuaternion l, GLKQuaternion r)
{
	return GLKQuaternionMake(l.q[3] * r.q[0] + l.q[0] * r.q[3] + l.q[1] * r.q[2] - l.q[2] * r.q[1],
	                         l.q[3] * r.q[1] + l.q[1] * r.q[3] + l.q[2] * r.q[0] - l.q[0] * r.q[2],
	                         l.q[3] * r.q[2] + l.q[2] * r.q[3] + l.q[0] * r.q[1] - l.q[1] * r.q[0],
	                         l.q[3] * r.q[3] - l.q[0] * r.q[0] - l.q[1] * r.q[1] - l.q[2] * r.q[2]);
}

/* Return the length of QUATERNION. */
GLK_INLINE float GLKQuaternionLength(GLKQuaternion quaternion)
{
	return sqrtf(quaternion.q[0] * quaternion.q[0] + quaternion.q[1] * quaternion.q[1] +
	             quaternion.q[2] * quaternion.q[2] + quaternion.q[3] * quaternion.q[3]);
}

/* Return the conjugate of QUATERNION. */
GLK_INLINE GLKQuaternion GLKQuaternionConjugate(GLKQuaternion quaternion)
{
	return GLKQuaternionMake(-quaternion.q[0], -quaternion.q[1], -quaternion.q[2], quaternion.q[3]);
}

/* Return the inverse of QUATERNION. */
GLK_INLINE GLKQuaternion GLKQuaternionInvert(GLKQuaternion quaternion)
{
	float scale = 1.0f / (quaternion.q[0] * quaternion.q[0] + quaternion.q[1] * quaternion.q[1] +
	                      quaternion.q[2] * quaternion.q[2] + quaternion.q[3] * quaternion.q[3]);
	return GLKQuaternionMake(-quaternion.q[0] * scale, -quaternion.q[1] * scale,
	                         -quaternion.q[2] * scale, quaternion.q[3] * scale);
}

/* Return QUATERNION with a length of 1. */
GLK_INLINE GLKQuaternion GLKQuaternionNormalize(GLKQuaternion quaternion)
{
	float scale = 1.0f / GLKQuaternionLength(quaternion);
	return GLKQuaternionMake(quaternion.q[0] * scale, quaternion.q[1] * scale,
	                         quaternion.q[2] * scale, quaternion.q[3] * scale);
}

/* Rotate VECTOR with QUATERNION. */
GLK_INLINE GLKVector3 GLKQuaternionRotateVector3(GLKQuaternion quaternion, GLKVector3 vector)
{
	GLKQuaternion rotated = GLKQuaternionMake(vector.v[0], vector.v[1], vector.v[2], 0.0f);
	rotated = GLKQuaternionMultiply(GLKQuaternionMultiply(quaternion, rotated), GLKQuaternionInvert(quaternion));
	return GLKVector3Make(rotated.q[0], rotated.q[1], rotated.q[2]);
}
GLK_INLINE GLKVector4 GLKQuaternionRotateVector4(GLKQuaternion quaternion, GLKVector4 vector)
{
	GLKQuaternion rotated = GLKQuaternionMake(vector.v[0], vector.v[1], vector.v[2], 0.0f);
	rotated = GLKQuaternionMultiply(GLKQuaternionMultiply(quaternion, rotated), GLKQuaternionInvert(quaternion));
	return GLKVector4Make(rotated.q[0], rotated.q[1], rotated.q[2], vector.v[3]);
}

/* Return a quaternion from a rotation matrix. */
GLKQuaternion GLKQuaternionMakeWithMatrix3(GLKMatrix3 matrix);
GLKQuaternion GLKQuaternionMakeWithMatrix4(GLKMatrix4 matrix);
/* Return the rotation angle of QUATERNION, in radians. */
float GLKQuaternionAngle(GLKQuaternion quaternion);
/* Return the rotation axis of QUATERNION. */
GLKVector3 GLKQuaternionAxis(GLKQuaternion quaternion);
/* Interpolate spherically between the quaternions. */
GLKQuaternion GLKQuaternionSlerp(GLKQuaternion quaternionStart, GLKQuaternion quaternionEnd, float t);
/* Rotate the COUNT vectors of VECTORS with QUATERNION. */
void GLKQuaternionRotateVector3Array(GLKQuaternion quaternion, GLKVector3 *vectors, size_t vectorCount);
void GLKQuaternionRotateVector4Array(GLKQuaternion quaternion, GLKVector4 *vectors, size_t vectorCount);

#ifdef __cplusplus
}
#endif

#endif
