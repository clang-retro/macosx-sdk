/*
 * GLKMatrix4.h: the functions of a 4x4 matrix.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#ifndef __GLK_MATRIX_4_H
#define __GLK_MATRIX_4_H

#include <math.h>
#include <stdbool.h>
#import <GLKit/GLKitBase.h>
#import <GLKit/GLKMathTypes.h>
#import <GLKit/GLKVector3.h>
#import <GLKit/GLKVector4.h>
#import <GLKit/GLKQuaternion.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The identity matrix. */
GLK_EXTERN const GLKMatrix4 GLKMatrix4Identity;

/* Return a matrix with the values in row-major order. */
GLK_INLINE GLKMatrix4 GLKMatrix4Make(float m00, float m01, float m02, float m03,
                                     float m10, float m11, float m12, float m13,
                                     float m20, float m21, float m22, float m23,
                                     float m30, float m31, float m32, float m33)
{
	GLKMatrix4 m = { { m00, m01, m02, m03, m10, m11, m12, m13,
	                   m20, m21, m22, m23, m30, m31, m32, m33 } };
	return m;
}

/* Return a matrix with the 16 values of VALUES. */
GLK_INLINE GLKMatrix4 GLKMatrix4MakeWithArray(float values[16])
{
	GLKMatrix4 m;
	int i;
	for (i = 0; i < 16; i++)
		m.m[i] = values[i];
	return m;
}

/* Return the transpose of MATRIX. */
GLK_INLINE GLKMatrix4 GLKMatrix4Transpose(GLKMatrix4 matrix)
{
	GLKMatrix4 m;
	int c, r;
	for (c = 0; c < 4; c++)
		for (r = 0; r < 4; r++)
			m.m[c * 4 + r] = matrix.m[r * 4 + c];
	return m;
}

/* Return the product of the matrices. */
GLK_INLINE GLKMatrix4 GLKMatrix4Multiply(GLKMatrix4 matrixLeft, GLKMatrix4 matrixRight)
{
	GLKMatrix4 m;
	int c, r;
	for (c = 0; c < 4; c++)
		for (r = 0; r < 4; r++)
			m.m[c * 4 + r] = matrixLeft.m[r] * matrixRight.m[c * 4] +
			                 matrixLeft.m[4 + r] * matrixRight.m[c * 4 + 1] +
			                 matrixLeft.m[8 + r] * matrixRight.m[c * 4 + 2] +
			                 matrixLeft.m[12 + r] * matrixRight.m[c * 4 + 3];
	return m;
}

/* Return the matrix of a translation. */
GLK_INLINE GLKMatrix4 GLKMatrix4MakeTranslation(float tx, float ty, float tz)
{
	GLKMatrix4 m = GLKMatrix4Identity;
	m.m[12] = tx;
	m.m[13] = ty;
	m.m[14] = tz;
	return m;
}

/* Return the matrix of a scale. */
GLK_INLINE GLKMatrix4 GLKMatrix4MakeScale(float sx, float sy, float sz)
{
	GLKMatrix4 m = GLKMatrix4Identity;
	m.m[0] = sx;
	m.m[5] = sy;
	m.m[10] = sz;
	return m;
}

/* Return the matrix of a rotation of RADIANS around the axis X, Y, Z. */
GLK_INLINE GLKMatrix4 GLKMatrix4MakeRotation(float radians, float x, float y, float z)
{
	GLKVector3 v = GLKVector3Normalize(GLKVector3Make(x, y, z));
	float cos = cosf(radians), cosp = 1.0f - cos, sin = sinf(radians);
	GLKMatrix4 m = { { cos + cosp * v.v[0] * v.v[0],
	                   cosp * v.v[0] * v.v[1] + v.v[2] * sin,
	                   cosp * v.v[0] * v.v[2] - v.v[1] * sin,
	                   0.0f,
	                   cosp * v.v[0] * v.v[1] - v.v[2] * sin,
	                   cos + cosp * v.v[1] * v.v[1],
	                   cosp * v.v[1] * v.v[2] + v.v[0] * sin,
	                   0.0f,
	                   cosp * v.v[0] * v.v[2] + v.v[1] * sin,
	                   cosp * v.v[1] * v.v[2] - v.v[0] * sin,
	                   cos + cosp * v.v[2] * v.v[2],
	                   0.0f, 0.0f, 0.0f, 0.0f, 1.0f } };
	return m;
}

/* Return the matrix of a rotation around one axis. */
GLK_INLINE GLKMatrix4 GLKMatrix4MakeXRotation(float radians) { return GLKMatrix4MakeRotation(radians, 1.0f, 0.0f, 0.0f); }
GLK_INLINE GLKMatrix4 GLKMatrix4MakeYRotation(float radians) { return GLKMatrix4MakeRotation(radians, 0.0f, 1.0f, 0.0f); }
GLK_INLINE GLKMatrix4 GLKMatrix4MakeZRotation(float radians) { return GLKMatrix4MakeRotation(radians, 0.0f, 0.0f, 1.0f); }

/* Return the matrix of QUATERNION. */
GLK_INLINE GLKMatrix4 GLKMatrix4MakeWithQuaternion(GLKQuaternion quaternion)
{
	GLKQuaternion q = GLKQuaternionNormalize(quaternion);
	float x = q.q[0], y = q.q[1], z = q.q[2], w = q.q[3];
	GLKMatrix4 m = { { 1.0f - 2.0f * (y * y + z * z), 2.0f * (x * y + z * w), 2.0f * (x * z - y * w), 0.0f,
	                   2.0f * (x * y - z * w), 1.0f - 2.0f * (x * x + z * z), 2.0f * (y * z + x * w), 0.0f,
	                   2.0f * (x * z + y * w), 2.0f * (y * z - x * w), 1.0f - 2.0f * (x * x + y * y), 0.0f,
	                   0.0f, 0.0f, 0.0f, 1.0f } };
	return m;
}

/* Return a perspective projection matrix. */
GLK_INLINE GLKMatrix4 GLKMatrix4MakePerspective(float fovyRadians, float aspect, float nearZ, float farZ)
{
	float cotan = 1.0f / tanf(fovyRadians / 2.0f);
	GLKMatrix4 m = { { cotan / aspect, 0.0f, 0.0f, 0.0f,
	                   0.0f, cotan, 0.0f, 0.0f,
	                   0.0f, 0.0f, (farZ + nearZ) / (nearZ - farZ), -1.0f,
	                   0.0f, 0.0f, (2.0f * farZ * nearZ) / (nearZ - farZ), 0.0f } };
	return m;
}

/* Return a perspective projection matrix for a frustum. */
GLK_INLINE GLKMatrix4 GLKMatrix4MakeFrustum(float left, float right, float bottom, float top, float nearZ, float farZ)
{
	float ral = right + left, rsl = right - left;
	float tsb = top - bottom, tab = top + bottom;
	float fan = farZ + nearZ, fsn = farZ - nearZ;
	GLKMatrix4 m = { { 2.0f * nearZ / rsl, 0.0f, 0.0f, 0.0f,
	                   0.0f, 2.0f * nearZ / tsb, 0.0f, 0.0f,
	                   ral / rsl, tab / tsb, -fan / fsn, -1.0f,
	                   0.0f, 0.0f, (-2.0f * farZ * nearZ) / fsn, 0.0f } };
	return m;
}

/* Return an orthographic projection matrix. */
GLK_INLINE GLKMatrix4 GLKMatrix4MakeOrtho(float left, float right, float bottom, float top, float nearZ, float farZ)
{
	float ral = right + left, rsl = right - left;
	float tab = top + bottom, tsb = top - bottom;
	float fan = farZ + nearZ, fsn = farZ - nearZ;
	GLKMatrix4 m = { { 2.0f / rsl, 0.0f, 0.0f, 0.0f,
	                   0.0f, 2.0f / tsb, 0.0f, 0.0f,
	                   0.0f, 0.0f, -2.0f / fsn, 0.0f,
	                   -ral / rsl, -tab / tsb, -fan / fsn, 1.0f } };
	return m;
}

/* Return a viewing matrix from an eye point, a center point and an up vector. */
GLK_INLINE GLKMatrix4 GLKMatrix4MakeLookAt(float eyeX, float eyeY, float eyeZ,
                                           float centerX, float centerY, float centerZ,
                                           float upX, float upY, float upZ)
{
	GLKVector3 ev = { eyeX, eyeY, eyeZ };
	GLKVector3 cv = { centerX, centerY, centerZ };
	GLKVector3 uv = { upX, upY, upZ };
	GLKVector3 n = GLKVector3Normalize(GLKVector3Add(ev, GLKVector3Negate(cv)));
	GLKVector3 u = GLKVector3Normalize(GLKVector3CrossProduct(uv, n));
	GLKVector3 v = GLKVector3CrossProduct(n, u);
	GLKMatrix4 m = { { u.v[0], v.v[0], n.v[0], 0.0f,
	                   u.v[1], v.v[1], n.v[1], 0.0f,
	                   u.v[2], v.v[2], n.v[2], 0.0f,
	                   GLKVector3DotProduct(GLKVector3Negate(u), ev),
	                   GLKVector3DotProduct(GLKVector3Negate(v), ev),
	                   GLKVector3DotProduct(GLKVector3Negate(n), ev),
	                   1.0f } };
	return m;
}

/* Return the upper-left 3x3 part of MATRIX. */
GLK_INLINE GLKMatrix3 GLKMatrix4GetMatrix3(GLKMatrix4 matrix)
{
	GLKMatrix3 m = { { matrix.m[0], matrix.m[1], matrix.m[2],
	                   matrix.m[4], matrix.m[5], matrix.m[6],
	                   matrix.m[8], matrix.m[9], matrix.m[10] } };
	return m;
}

/* Apply a translation, a scale or a rotation to MATRIX. */
GLK_INLINE GLKMatrix4 GLKMatrix4Translate(GLKMatrix4 matrix, float tx, float ty, float tz)
{
	return GLKMatrix4Multiply(matrix, GLKMatrix4MakeTranslation(tx, ty, tz));
}
GLK_INLINE GLKMatrix4 GLKMatrix4Scale(GLKMatrix4 matrix, float sx, float sy, float sz)
{
	return GLKMatrix4Multiply(matrix, GLKMatrix4MakeScale(sx, sy, sz));
}
GLK_INLINE GLKMatrix4 GLKMatrix4Rotate(GLKMatrix4 matrix, float radians, float x, float y, float z)
{
	return GLKMatrix4Multiply(matrix, GLKMatrix4MakeRotation(radians, x, y, z));
}
GLK_INLINE GLKMatrix4 GLKMatrix4RotateX(GLKMatrix4 matrix, float radians) { return GLKMatrix4Rotate(matrix, radians, 1.0f, 0.0f, 0.0f); }
GLK_INLINE GLKMatrix4 GLKMatrix4RotateY(GLKMatrix4 matrix, float radians) { return GLKMatrix4Rotate(matrix, radians, 0.0f, 1.0f, 0.0f); }
GLK_INLINE GLKMatrix4 GLKMatrix4RotateZ(GLKMatrix4 matrix, float radians) { return GLKMatrix4Rotate(matrix, radians, 0.0f, 0.0f, 1.0f); }

/* Return the product of MATRIXLEFT and VECTORRIGHT. */
GLK_INLINE GLKVector4 GLKMatrix4MultiplyVector4(GLKMatrix4 matrixLeft, GLKVector4 vectorRight)
{
	GLKVector4 v;
	int r;
	for (r = 0; r < 4; r++)
		v.v[r] = matrixLeft.m[r] * vectorRight.v[0] + matrixLeft.m[4 + r] * vectorRight.v[1] +
		         matrixLeft.m[8 + r] * vectorRight.v[2] + matrixLeft.m[12 + r] * vectorRight.v[3];
	return v;
}

/* Return the product of MATRIXLEFT and VECTORRIGHT with w = 0. */
GLK_INLINE GLKVector3 GLKMatrix4MultiplyVector3(GLKMatrix4 matrixLeft, GLKVector3 vectorRight)
{
	GLKVector4 v = GLKMatrix4MultiplyVector4(matrixLeft, GLKVector4Make(vectorRight.v[0], vectorRight.v[1], vectorRight.v[2], 0.0f));
	return GLKVector3Make(v.v[0], v.v[1], v.v[2]);
}

/* Return the product of MATRIXLEFT and VECTORRIGHT with w = 1. */
GLK_INLINE GLKVector3 GLKMatrix4MultiplyVector3WithTranslation(GLKMatrix4 matrixLeft, GLKVector3 vectorRight)
{
	GLKVector4 v = GLKMatrix4MultiplyVector4(matrixLeft, GLKVector4Make(vectorRight.v[0], vectorRight.v[1], vectorRight.v[2], 1.0f));
	return GLKVector3Make(v.v[0], v.v[1], v.v[2]);
}

/* Return the inverse of MATRIX; ISINVERTIBLE is false when it has none. */
GLKMatrix4 GLKMatrix4Invert(GLKMatrix4 matrix, bool *isInvertible);
/* Return the transpose of the inverse of MATRIX. */
GLKMatrix4 GLKMatrix4InvertAndTranspose(GLKMatrix4 matrix, bool *isInvertible);

#ifdef __cplusplus
}
#endif

#endif
