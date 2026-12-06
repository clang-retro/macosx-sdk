/*
 * GLKMatrix3.h: the functions of a 3x3 matrix.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#ifndef __GLK_MATRIX_3_H
#define __GLK_MATRIX_3_H

#include <math.h>
#include <stdbool.h>
#import <GLKit/GLKitBase.h>
#import <GLKit/GLKMathTypes.h>
#import <GLKit/GLKVector3.h>
#import <GLKit/GLKQuaternion.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The identity matrix. */
GLK_EXTERN const GLKMatrix3 GLKMatrix3Identity;

/* Return a matrix with the values in row-major order. */
GLK_INLINE GLKMatrix3 GLKMatrix3Make(float m00, float m01, float m02,
                                     float m10, float m11, float m12,
                                     float m20, float m21, float m22)
{
	GLKMatrix3 m = { { m00, m01, m02, m10, m11, m12, m20, m21, m22 } };
	return m;
}

/* Return the transpose of MATRIX. */
GLK_INLINE GLKMatrix3 GLKMatrix3Transpose(GLKMatrix3 matrix)
{
	GLKMatrix3 m = { { matrix.m[0], matrix.m[3], matrix.m[6],
	                   matrix.m[1], matrix.m[4], matrix.m[7],
	                   matrix.m[2], matrix.m[5], matrix.m[8] } };
	return m;
}

/* Return the product of the matrices. */
GLK_INLINE GLKMatrix3 GLKMatrix3Multiply(GLKMatrix3 matrixLeft, GLKMatrix3 matrixRight)
{
	GLKMatrix3 m;
	int c, r;
	for (c = 0; c < 3; c++)
		for (r = 0; r < 3; r++)
			m.m[c * 3 + r] = matrixLeft.m[r] * matrixRight.m[c * 3] +
			                 matrixLeft.m[3 + r] * matrixRight.m[c * 3 + 1] +
			                 matrixLeft.m[6 + r] * matrixRight.m[c * 3 + 2];
	return m;
}

/* Return the matrix of a scale. */
GLK_INLINE GLKMatrix3 GLKMatrix3MakeScale(float sx, float sy, float sz)
{
	GLKMatrix3 m = GLKMatrix3Identity;
	m.m[0] = sx;
	m.m[4] = sy;
	m.m[8] = sz;
	return m;
}

/* Return the matrix of a rotation of RADIANS around the axis X, Y, Z. */
GLK_INLINE GLKMatrix3 GLKMatrix3MakeRotation(float radians, float x, float y, float z)
{
	GLKVector3 v = GLKVector3Normalize(GLKVector3Make(x, y, z));
	float cos = cosf(radians), cosp = 1.0f - cos, sin = sinf(radians);
	GLKMatrix3 m = { { cos + cosp * v.v[0] * v.v[0],
	                   cosp * v.v[0] * v.v[1] + v.v[2] * sin,
	                   cosp * v.v[0] * v.v[2] - v.v[1] * sin,
	                   cosp * v.v[0] * v.v[1] - v.v[2] * sin,
	                   cos + cosp * v.v[1] * v.v[1],
	                   cosp * v.v[1] * v.v[2] + v.v[0] * sin,
	                   cosp * v.v[0] * v.v[2] + v.v[1] * sin,
	                   cosp * v.v[1] * v.v[2] - v.v[0] * sin,
	                   cos + cosp * v.v[2] * v.v[2] } };
	return m;
}

/* Return the matrix of QUATERNION. */
GLK_INLINE GLKMatrix3 GLKMatrix3MakeWithQuaternion(GLKQuaternion quaternion)
{
	GLKQuaternion q = GLKQuaternionNormalize(quaternion);
	float x = q.q[0], y = q.q[1], z = q.q[2], w = q.q[3];
	GLKMatrix3 m = { { 1.0f - 2.0f * (y * y + z * z), 2.0f * (x * y + z * w), 2.0f * (x * z - y * w),
	                   2.0f * (x * y - z * w), 1.0f - 2.0f * (x * x + z * z), 2.0f * (y * z + x * w),
	                   2.0f * (x * z + y * w), 2.0f * (y * z - x * w), 1.0f - 2.0f * (x * x + y * y) } };
	return m;
}

/* Return the product of MATRIXLEFT and VECTORRIGHT. */
GLK_INLINE GLKVector3 GLKMatrix3MultiplyVector3(GLKMatrix3 matrixLeft, GLKVector3 vectorRight)
{
	GLKVector3 v = { matrixLeft.m[0] * vectorRight.v[0] + matrixLeft.m[3] * vectorRight.v[1] + matrixLeft.m[6] * vectorRight.v[2],
	                 matrixLeft.m[1] * vectorRight.v[0] + matrixLeft.m[4] * vectorRight.v[1] + matrixLeft.m[7] * vectorRight.v[2],
	                 matrixLeft.m[2] * vectorRight.v[0] + matrixLeft.m[5] * vectorRight.v[1] + matrixLeft.m[8] * vectorRight.v[2] };
	return v;
}

/* Return the inverse of MATRIX; ISINVERTIBLE is false when it has none. */
GLKMatrix3 GLKMatrix3Invert(GLKMatrix3 matrix, bool *isInvertible);
/* Return the transpose of the inverse of MATRIX. */
GLKMatrix3 GLKMatrix3InvertAndTranspose(GLKMatrix3 matrix, bool *isInvertible);

#ifdef __cplusplus
}
#endif

#endif
