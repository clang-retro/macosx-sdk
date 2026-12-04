/*
 * vBLAS.h: the BLAS of vecLib. This header includes cblas.h.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 *
 * vecLib also has the single precision BLAS functions
 * with upper case names and the Fortran calling convention: each
 * argument is a pointer. Written from the published BLAS reference.
 */
#ifndef __VBLAS__
#define __VBLAS__
#include <vecLib/cblas.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Returns the dot product of X and Y. */
extern float SDOT(const int *N, const float *X, const int *incX, const float *Y, const int *incY);

/* Returns the Euclidean norm of X. */
extern float SNRM2(const int *N, const float *X, const int *incX);

/* Returns the sum of the absolute values of X. */
extern float SASUM(const int *N, const float *X, const int *incX);

/* Returns the index (from 1) of the element of X with the largest absolute value. */
extern int ISAMAX(const int *N, const float *X, const int *incX);

/* Swaps X and Y. */
extern void SSWAP(const int *N, float *X, const int *incX, float *Y, const int *incY);

/* Copies X to Y. */
extern void SCOPY(const int *N, const float *X, const int *incX, float *Y, const int *incY);

/* Adds ALPHA times X to Y. */
extern void SAXPY(const int *N, const float *alpha, const float *X, const int *incX, float *Y, const int *incY);

/* Applies the plane rotation (C, S) to X and Y. */
extern void SROT(const int *N, float *X, const int *incX, float *Y, const int *incY, const float *c, const float *s);

/* Multiplies X by ALPHA. */
extern void SSCAL(const int *N, const float *alpha, float *X, const int *incX);

/* Calculates Y = ALPHA * op(A) * X + BETA * Y. */
extern void SGEMV(const char *transA, const int *M, const int *N, const float *alpha, const float *A, const int *lda, const float *X, const int *incX, const float *beta, float *Y, const int *incY);

/* Calculates C = ALPHA * op(A) * op(B) + BETA * C. */
extern void SGEMM(const char *transA, const char *transB, const int *M, const int *N, const int *K, const float *alpha, const float *A, const int *lda, const float *B, const int *ldb, const float *beta, float *C, const int *ldc);

#ifdef __cplusplus
}
#endif

#endif /* __VBLAS__ */
