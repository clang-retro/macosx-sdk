/*
 * matrix_types.h: the matrix and quaternion types of simd. A matrix is
 * a struct of column vectors: simd_floatCxR has C columns of R rows.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#ifndef SIMD_MATRIX_TYPES
#define SIMD_MATRIX_TYPES

#include <simd/vector_types.h>

typedef struct { simd_float2 columns[2]; } simd_float2x2;
typedef struct { simd_float3 columns[2]; } simd_float2x3;
typedef struct { simd_float4 columns[2]; } simd_float2x4;
typedef struct { simd_float2 columns[3]; } simd_float3x2;
typedef struct { simd_float3 columns[3]; } simd_float3x3;
typedef struct { simd_float4 columns[3]; } simd_float3x4;
typedef struct { simd_float2 columns[4]; } simd_float4x2;
typedef struct { simd_float3 columns[4]; } simd_float4x3;
typedef struct { simd_float4 columns[4]; } simd_float4x4;
typedef simd_float2x2 matrix_float2x2;
typedef simd_float2x3 matrix_float2x3;
typedef simd_float2x4 matrix_float2x4;
typedef simd_float3x2 matrix_float3x2;
typedef simd_float3x3 matrix_float3x3;
typedef simd_float3x4 matrix_float3x4;
typedef simd_float4x2 matrix_float4x2;
typedef simd_float4x3 matrix_float4x3;
typedef simd_float4x4 matrix_float4x4;

typedef struct { simd_double2 columns[2]; } simd_double2x2;
typedef struct { simd_double3 columns[2]; } simd_double2x3;
typedef struct { simd_double4 columns[2]; } simd_double2x4;
typedef struct { simd_double2 columns[3]; } simd_double3x2;
typedef struct { simd_double3 columns[3]; } simd_double3x3;
typedef struct { simd_double4 columns[3]; } simd_double3x4;
typedef struct { simd_double2 columns[4]; } simd_double4x2;
typedef struct { simd_double3 columns[4]; } simd_double4x3;
typedef struct { simd_double4 columns[4]; } simd_double4x4;
typedef simd_double2x2 matrix_double2x2;
typedef simd_double2x3 matrix_double2x3;
typedef simd_double2x4 matrix_double2x4;
typedef simd_double3x2 matrix_double3x2;
typedef simd_double3x3 matrix_double3x3;
typedef simd_double3x4 matrix_double3x4;
typedef simd_double4x2 matrix_double4x2;
typedef simd_double4x3 matrix_double4x3;
typedef simd_double4x4 matrix_double4x4;

/* A quaternion: the vector part in ix, iy and iz, the real part in r. */
typedef struct { simd_float4 vector; } simd_quatf;
typedef struct { simd_double4 vector; } simd_quatd;

#endif
