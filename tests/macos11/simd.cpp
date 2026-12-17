/*
 * simd.cpp: use the clean-room simd headers of the macOS 11 sysroot
 * from C++. The program multiplies two matrices and returns 0 when the
 * result is correct.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#include <simd/simd.h>

/* Return 0 when the product of a scale matrix and the identity is the
 * scale matrix, and the cross product of x and y is z. */
int main()
{
	simd_float4x4 s = simd_diagonal_matrix(simd_make_float4(2, 2, 2, 1));
	simd_float4x4 p = simd_mul(s, matrix_identity_float4x4);
	simd_double3 z = simd_cross(simd_make_double3(1, 0, 0), simd_make_double3(0, 1, 0));
	return (p.columns[0].x == 2 && z.z == 1) ? 0 : 1;
}
