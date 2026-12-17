/*
 * geometry.h: the geometric functions of simd for vectors of float and
 * double: dot product, length, distance, normalization and cross
 * product.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#ifndef SIMD_GEOMETRY
#define SIMD_GEOMETRY

#include <simd/vector_types.h>

/* SIMD_GEOMETRY_FUNCS(T, S, SQRT): the functions for vectors of 2, 3
 * and 4 elements of type T (scalar type S, square root function SQRT). */
#define SIMD_GEOMETRY_N(T, S, SQRT, N) \
	SIMD_CFUNC S simd_dot(simd_##T##N a, simd_##T##N b) \
	{ simd_##T##N p = a * b; S s = 0; for (int i = 0; i < N; i++) s += p[i]; return s; } \
	SIMD_CFUNC S simd_length_squared(simd_##T##N a) { return simd_dot(a, a); } \
	SIMD_CFUNC S simd_length(simd_##T##N a) { return SQRT(simd_dot(a, a)); } \
	SIMD_CFUNC S simd_distance(simd_##T##N a, simd_##T##N b) { return simd_length(a - b); } \
	SIMD_CFUNC simd_##T##N simd_normalize(simd_##T##N a) { return a / simd_length(a); }

#define SIMD_GEOMETRY_FUNCS(T, S, SQRT) \
	SIMD_GEOMETRY_N(T, S, SQRT, 2) \
	SIMD_GEOMETRY_N(T, S, SQRT, 3) \
	SIMD_GEOMETRY_N(T, S, SQRT, 4) \
	SIMD_CFUNC simd_##T##3 simd_cross(simd_##T##3 a, simd_##T##3 b) \
	{ return a.yzx * b.zxy - a.zxy * b.yzx; }

SIMD_GEOMETRY_FUNCS(float, float, __builtin_sqrtf)
SIMD_GEOMETRY_FUNCS(double, double, __builtin_sqrt)

#undef SIMD_GEOMETRY_FUNCS
#undef SIMD_GEOMETRY_N

/* The older names. */
#define vector_dot simd_dot
#define vector_length simd_length
#define vector_length_squared simd_length_squared
#define vector_distance simd_distance
#define vector_normalize simd_normalize
#define vector_cross simd_cross

#endif
