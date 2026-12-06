/*
 * GLKMathTypes.h: the vector, matrix and quaternion types of GLKit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#ifndef __GLK_MATH_TYPES_H
#define __GLK_MATH_TYPES_H

#include <stdbool.h>

/* A 2x2 matrix, in column-major order. */
union _GLKMatrix2 {
	struct {
		float m00, m01;
		float m10, m11;
	};
	float m2[2][2];
	float m[4];
};
typedef union _GLKMatrix2 GLKMatrix2;

/* A 3x3 matrix, in column-major order. */
union _GLKMatrix3 {
	struct {
		float m00, m01, m02;
		float m10, m11, m12;
		float m20, m21, m22;
	};
	float m[9];
};
typedef union _GLKMatrix3 GLKMatrix3;

/* A 4x4 matrix, in column-major order. */
union _GLKMatrix4 {
	struct {
		float m00, m01, m02, m03;
		float m10, m11, m12, m13;
		float m20, m21, m22, m23;
		float m30, m31, m32, m33;
	};
	float m[16];
} __attribute__((aligned(16)));
typedef union _GLKMatrix4 GLKMatrix4;

/* A vector of two components. */
union _GLKVector2 {
	struct { float x, y; };
	struct { float s, t; };
	float v[2];
};
typedef union _GLKVector2 GLKVector2;

/* A vector of three components. */
union _GLKVector3 {
	struct { float x, y, z; };
	struct { float r, g, b; };
	struct { float s, t, p; };
	float v[3];
};
typedef union _GLKVector3 GLKVector3;

/* A vector of four components. */
union _GLKVector4 {
	struct { float x, y, z, w; };
	struct { float r, g, b, a; };
	struct { float s, t, p, q; };
	float v[4];
} __attribute__((aligned(16)));
typedef union _GLKVector4 GLKVector4;

/* A quaternion: a vector part and a scalar part. */
union _GLKQuaternion {
	struct { GLKVector3 v; float s; };
	struct { float x, y, z, w; };
	float q[4];
} __attribute__((aligned(16)));
typedef union _GLKQuaternion GLKQuaternion;

#endif
