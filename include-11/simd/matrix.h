/*
 * matrix.h: the matrix functions of simd for square matrices of float
 * and double: diagonal and identity matrices, matrix products,
 * transposes and the product of a matrix and a vector.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#ifndef SIMD_MATRIX
#define SIMD_MATRIX

#include <simd/matrix_types.h>

/* SIMD_MATRIX_N(T, N): the functions for N x N matrices of type T. */
#define SIMD_MATRIX_N(T, N) \
	SIMD_CFUNC simd_##T##N##x##N simd_diagonal_matrix(simd_##T##N d) \
	{ simd_##T##N##x##N m = { { { 0 } } }; \
	  for (int i = 0; i < N; i++) m.columns[i][i] = d[i]; return m; } \
	SIMD_CFUNC simd_##T##N simd_mul(simd_##T##N##x##N m, simd_##T##N v) \
	{ simd_##T##N r = 0; for (int i = 0; i < N; i++) r += m.columns[i] * v[i]; return r; } \
	SIMD_CFUNC simd_##T##N##x##N simd_mul(simd_##T##N##x##N a, simd_##T##N##x##N b) \
	{ simd_##T##N##x##N r; \
	  for (int i = 0; i < N; i++) r.columns[i] = simd_mul(a, b.columns[i]); return r; } \
	SIMD_CFUNC simd_##T##N##x##N simd_transpose(simd_##T##N##x##N m) \
	{ simd_##T##N##x##N r; \
	  for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) r.columns[i][j] = m.columns[j][i]; \
	  return r; } \
	SIMD_CFUNC simd_##T##N##x##N simd_matrix(simd_##T##N##x##N m) { return m; }

SIMD_MATRIX_N(float, 2)
SIMD_MATRIX_N(float, 3)
SIMD_MATRIX_N(float, 4)
SIMD_MATRIX_N(double, 2)
SIMD_MATRIX_N(double, 3)
SIMD_MATRIX_N(double, 4)

#undef SIMD_MATRIX_N

/* The identity matrices. */
static const simd_float2x2 matrix_identity_float2x2 = { { { 1, 0 }, { 0, 1 } } };
static const simd_float3x3 matrix_identity_float3x3 = { { { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 } } };
static const simd_float4x4 matrix_identity_float4x4 =
	{ { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 }, { 0, 0, 0, 1 } } };
static const simd_double2x2 matrix_identity_double2x2 = { { { 1, 0 }, { 0, 1 } } };
static const simd_double3x3 matrix_identity_double3x3 = { { { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 } } };
static const simd_double4x4 matrix_identity_double4x4 =
	{ { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 }, { 0, 0, 0, 1 } } };

/* The older names. */
#define matrix_multiply simd_mul
#define matrix_transpose simd_transpose
#define matrix_from_diagonal simd_diagonal_matrix

#endif
