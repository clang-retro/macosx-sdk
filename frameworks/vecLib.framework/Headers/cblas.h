/*
 * cblas.h: the C interface to the BLAS (Basic Linear Algebra
 * Subprograms) of vecLib.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the CBLAS interface of the BLAS Technical Forum standard.
 */
#ifndef CBLAS_H
#define CBLAS_H

#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The type of the index that the i?amax functions return. */
#define CBLAS_INDEX int

/* The storage order of a matrix. */
enum CBLAS_ORDER { CblasRowMajor = 101, CblasColMajor = 102 };
/* Use the matrix, its transpose or its conjugate transpose. */
enum CBLAS_TRANSPOSE { CblasNoTrans = 111, CblasTrans = 112, CblasConjTrans = 113, AtlasConj = 114 };
/* Use the upper or the lower triangle of a matrix. */
enum CBLAS_UPLO { CblasUpper = 121, CblasLower = 122 };
/* The diagonal of a triangular matrix is all ones (unit) or not. */
enum CBLAS_DIAG { CblasNonUnit = 131, CblasUnit = 132 };
/* The symmetric or triangular matrix is on the left or on the right. */
enum CBLAS_SIDE { CblasLeft = 141, CblasRight = 142 };


/* Level 1: vector operations. */
float cblas_sdot(const int N, const float *X, const int incX, const float *Y, const int incY);
double cblas_ddot(const int N, const double *X, const int incX, const double *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
float cblas_sdsdot(const int N, const float alpha, const float *X, const int incX, const float *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
double cblas_dsdot(const int N, const float *X, const int incX, const float *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_cdotu_sub(const int N, const void *X, const int incX, const void *Y, const int incY, void *dotu) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_cdotc_sub(const int N, const void *X, const int incX, const void *Y, const int incY, void *dotc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zdotu_sub(const int N, const void *X, const int incX, const void *Y, const int incY, void *dotu) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zdotc_sub(const int N, const void *X, const int incX, const void *Y, const int incY, void *dotc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
float cblas_snrm2(const int N, const float *X, const int incX);
float cblas_sasum(const int N, const float *X, const int incX);
double cblas_dnrm2(const int N, const double *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
double cblas_dasum(const int N, const double *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
float cblas_scnrm2(const int N, const void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
float cblas_scasum(const int N, const void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
double cblas_dznrm2(const int N, const void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
double cblas_dzasum(const int N, const void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CBLAS_INDEX cblas_isamax(const int N, const float *X, const int incX);
CBLAS_INDEX cblas_idamax(const int N, const double *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CBLAS_INDEX cblas_icamax(const int N, const void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CBLAS_INDEX cblas_izamax(const int N, const void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_sswap(const int N, float *X, const int incX, float *Y, const int incY);
void cblas_scopy(const int N, const float *X, const int incX, float *Y, const int incY);
void cblas_saxpy(const int N, const float alpha, const float *X, const int incX, float *Y, const int incY);
void cblas_dswap(const int N, double *X, const int incX, double *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dcopy(const int N, const double *X, const int incX, double *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_daxpy(const int N, const double alpha, const double *X, const int incX, double *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_cswap(const int N, void *X, const int incX, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ccopy(const int N, const void *X, const int incX, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_caxpy(const int N, const void *alpha, const void *X, const int incX, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zswap(const int N, void *X, const int incX, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zcopy(const int N, const void *X, const int incX, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zaxpy(const int N, const void *alpha, const void *X, const int incX, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_srotg(float *a, float *b, float *c, float *s) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_srotmg(float *d1, float *d2, float *b1, const float b2, float *P) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_srot(const int N, float *X, const int incX, float *Y, const int incY, const float c, const float s);
void cblas_srotm(const int N, float *X, const int incX, float *Y, const int incY, const float *P) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_drotg(double *a, double *b, double *c, double *s) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_drotmg(double *d1, double *d2, double *b1, const double b2, double *P) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_drot(const int N, double *X, const int incX, double *Y, const int incY, const double c, const double s) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_drotm(const int N, double *X, const int incX, double *Y, const int incY, const double *P) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_crotg(void *a, void *b, void *c, void *s) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zrotg(void *a, void *b, void *c, void *s) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_csrot(const int N, void *X, const int incX, void *Y, const int incY, const float c, const float s) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zdrot(const int N, void *X, const int incX, void *Y, const int incY, const double c, const double s) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_sscal(const int N, const float alpha, float *X, const int incX);
void cblas_dscal(const int N, const double alpha, double *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_cscal(const int N, const void *alpha, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zscal(const int N, const void *alpha, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_csscal(const int N, const float alpha, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zdscal(const int N, const double alpha, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

/* Level 2: matrix-vector operations. */
void cblas_sgemv(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA, const int M, const int N, const float alpha, const float *A, const int lda, const float *X, const int incX, const float beta, float *Y, const int incY);
void cblas_sgbmv(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA, const int M, const int N, const int KL, const int KU, const float alpha, const float *A, const int lda, const float *X, const int incX, const float beta, float *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_strmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const float *A, const int lda, float *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_stbmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const int K, const float *A, const int lda, float *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_stpmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const float *Ap, float *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_strsv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const float *A, const int lda, float *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_stbsv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const int K, const float *A, const int lda, float *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_stpsv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const float *Ap, float *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dgemv(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA, const int M, const int N, const double alpha, const double *A, const int lda, const double *X, const int incX, const double beta, double *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dgbmv(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA, const int M, const int N, const int KL, const int KU, const double alpha, const double *A, const int lda, const double *X, const int incX, const double beta, double *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dtrmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const double *A, const int lda, double *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dtbmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const int K, const double *A, const int lda, double *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dtpmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const double *Ap, double *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dtrsv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const double *A, const int lda, double *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dtbsv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const int K, const double *A, const int lda, double *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dtpsv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const double *Ap, double *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_cgemv(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA, const int M, const int N, const void *alpha, const void *A, const int lda, const void *X, const int incX, const void *beta, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_cgbmv(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA, const int M, const int N, const int KL, const int KU, const void *alpha, const void *A, const int lda, const void *X, const int incX, const void *beta, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ctrmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const void *A, const int lda, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ctbmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const int K, const void *A, const int lda, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ctpmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const void *Ap, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ctrsv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const void *A, const int lda, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ctbsv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const int K, const void *A, const int lda, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ctpsv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const void *Ap, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zgemv(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA, const int M, const int N, const void *alpha, const void *A, const int lda, const void *X, const int incX, const void *beta, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zgbmv(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA, const int M, const int N, const int KL, const int KU, const void *alpha, const void *A, const int lda, const void *X, const int incX, const void *beta, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ztrmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const void *A, const int lda, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ztbmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const int K, const void *A, const int lda, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ztpmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const void *Ap, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ztrsv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const void *A, const int lda, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ztbsv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const int K, const void *A, const int lda, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ztpsv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int N, const void *Ap, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ssymv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const float alpha, const float *A, const int lda, const float *X, const int incX, const float beta, float *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ssbmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const int K, const float alpha, const float *A, const int lda, const float *X, const int incX, const float beta, float *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_sspmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const float alpha, const float *Ap, const float *X, const int incX, const float beta, float *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_sger(const enum CBLAS_ORDER Order, const int M, const int N, const float alpha, const float *X, const int incX, const float *Y, const int incY, float *A, const int lda) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ssyr(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const float alpha, const float *X, const int incX, float *A, const int lda) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_sspr(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const float alpha, const float *X, const int incX, float *Ap) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ssyr2(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const float alpha, const float *X, const int incX, const float *Y, const int incY, float *A, const int lda) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_sspr2(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const float alpha, const float *X, const int incX, const float *Y, const int incY, float *A) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dsymv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const double alpha, const double *A, const int lda, const double *X, const int incX, const double beta, double *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dsbmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const int K, const double alpha, const double *A, const int lda, const double *X, const int incX, const double beta, double *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dspmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const double alpha, const double *Ap, const double *X, const int incX, const double beta, double *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dger(const enum CBLAS_ORDER Order, const int M, const int N, const double alpha, const double *X, const int incX, const double *Y, const int incY, double *A, const int lda) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dsyr(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const double alpha, const double *X, const int incX, double *A, const int lda) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dspr(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const double alpha, const double *X, const int incX, double *Ap) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dsyr2(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const double alpha, const double *X, const int incX, const double *Y, const int incY, double *A, const int lda) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dspr2(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const double alpha, const double *X, const int incX, const double *Y, const int incY, double *A) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_chemv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const void *alpha, const void *A, const int lda, const void *X, const int incX, const void *beta, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_chbmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const int K, const void *alpha, const void *A, const int lda, const void *X, const int incX, const void *beta, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_chpmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const void *alpha, const void *Ap, const void *X, const int incX, const void *beta, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_cgeru(const enum CBLAS_ORDER Order, const int M, const int N, const void *alpha, const void *X, const int incX, const void *Y, const int incY, void *A, const int lda) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_cgerc(const enum CBLAS_ORDER Order, const int M, const int N, const void *alpha, const void *X, const int incX, const void *Y, const int incY, void *A, const int lda) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_cher(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const float alpha, const void *X, const int incX, void *A, const int lda) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_chpr(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const float alpha, const void *X, const int incX, void *A) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_cher2(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const void *alpha, const void *X, const int incX, const void *Y, const int incY, void *A, const int lda) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_chpr2(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const void *alpha, const void *X, const int incX, const void *Y, const int incY, void *Ap) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zhemv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const void *alpha, const void *A, const int lda, const void *X, const int incX, const void *beta, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zhbmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const int K, const void *alpha, const void *A, const int lda, const void *X, const int incX, const void *beta, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zhpmv(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const void *alpha, const void *Ap, const void *X, const int incX, const void *beta, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zgeru(const enum CBLAS_ORDER Order, const int M, const int N, const void *alpha, const void *X, const int incX, const void *Y, const int incY, void *A, const int lda) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zgerc(const enum CBLAS_ORDER Order, const int M, const int N, const void *alpha, const void *X, const int incX, const void *Y, const int incY, void *A, const int lda) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zher(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const double alpha, const void *X, const int incX, void *A, const int lda) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zhpr(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const double alpha, const void *X, const int incX, void *A) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zher2(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const void *alpha, const void *X, const int incX, const void *Y, const int incY, void *A, const int lda) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zhpr2(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const int N, const void *alpha, const void *X, const int incX, const void *Y, const int incY, void *Ap) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

/* Level 3: matrix-matrix operations. */
void cblas_sgemm(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_TRANSPOSE TransB, const int M, const int N, const int K, const float alpha, const float *A, const int lda, const float *B, const int ldb, const float beta, float *C, const int ldc);
void cblas_ssymm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo, const int M, const int N, const float alpha, const float *A, const int lda, const float *B, const int ldb, const float beta, float *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ssyrk(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE Trans, const int N, const int K, const float alpha, const float *A, const int lda, const float beta, float *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ssyr2k(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE Trans, const int N, const int K, const float alpha, const float *A, const int lda, const float *B, const int ldb, const float beta, float *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_strmm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int M, const int N, const float alpha, const float *A, const int lda, float *B, const int ldb) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_strsm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int M, const int N, const float alpha, const float *A, const int lda, float *B, const int ldb) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dgemm(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_TRANSPOSE TransB, const int M, const int N, const int K, const double alpha, const double *A, const int lda, const double *B, const int ldb, const double beta, double *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dsymm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo, const int M, const int N, const double alpha, const double *A, const int lda, const double *B, const int ldb, const double beta, double *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dsyrk(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE Trans, const int N, const int K, const double alpha, const double *A, const int lda, const double beta, double *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dsyr2k(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE Trans, const int N, const int K, const double alpha, const double *A, const int lda, const double *B, const int ldb, const double beta, double *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dtrmm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int M, const int N, const double alpha, const double *A, const int lda, double *B, const int ldb) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_dtrsm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int M, const int N, const double alpha, const double *A, const int lda, double *B, const int ldb) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_cgemm(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_TRANSPOSE TransB, const int M, const int N, const int K, const void *alpha, const void *A, const int lda, const void *B, const int ldb, const void *beta, void *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_csymm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo, const int M, const int N, const void *alpha, const void *A, const int lda, const void *B, const int ldb, const void *beta, void *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_csyrk(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE Trans, const int N, const int K, const void *alpha, const void *A, const int lda, const void *beta, void *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_csyr2k(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE Trans, const int N, const int K, const void *alpha, const void *A, const int lda, const void *B, const int ldb, const void *beta, void *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ctrmm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int M, const int N, const void *alpha, const void *A, const int lda, void *B, const int ldb) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ctrsm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int M, const int N, const void *alpha, const void *A, const int lda, void *B, const int ldb) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zgemm(const enum CBLAS_ORDER Order, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_TRANSPOSE TransB, const int M, const int N, const int K, const void *alpha, const void *A, const int lda, const void *B, const int ldb, const void *beta, void *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zsymm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo, const int M, const int N, const void *alpha, const void *A, const int lda, const void *B, const int ldb, const void *beta, void *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zsyrk(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE Trans, const int N, const int K, const void *alpha, const void *A, const int lda, const void *beta, void *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zsyr2k(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE Trans, const int N, const int K, const void *alpha, const void *A, const int lda, const void *B, const int ldb, const void *beta, void *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ztrmm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int M, const int N, const void *alpha, const void *A, const int lda, void *B, const int ldb) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_ztrsm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE TransA, const enum CBLAS_DIAG Diag, const int M, const int N, const void *alpha, const void *A, const int lda, void *B, const int ldb) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_chemm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo, const int M, const int N, const void *alpha, const void *A, const int lda, const void *B, const int ldb, const void *beta, void *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_cherk(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE Trans, const int N, const int K, const float alpha, const void *A, const int lda, const float beta, void *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_cher2k(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE Trans, const int N, const int K, const void *alpha, const void *A, const int lda, const void *B, const int ldb, const float beta, void *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zhemm(const enum CBLAS_ORDER Order, const enum CBLAS_SIDE Side, const enum CBLAS_UPLO Uplo, const int M, const int N, const void *alpha, const void *A, const int lda, const void *B, const int ldb, const void *beta, void *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zherk(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE Trans, const int N, const int K, const double alpha, const void *A, const int lda, const double beta, void *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_zher2k(const enum CBLAS_ORDER Order, const enum CBLAS_UPLO Uplo, const enum CBLAS_TRANSPOSE Trans, const int N, const int K, const void *alpha, const void *A, const int lda, const void *B, const int ldb, const double beta, void *C, const int ldc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

/*
 * The ATLAS extensions (10.4 and later). catlas_?axpby: Y = alpha * X
 * + beta * Y. catlas_?set: each element of X = alpha. The complex
 * forms take alpha and beta by address.
 */
void catlas_saxpby(const int N, const float alpha, const float *X, const int incX, const float beta, float *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void catlas_daxpby(const int N, const double alpha, const double *X, const int incX, const double beta, double *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void catlas_caxpby(const int N, const void *alpha, const void *X, const int incX, const void *beta, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void catlas_zaxpby(const int N, const void *alpha, const void *X, const int incX, const void *beta, void *Y, const int incY) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void catlas_sset(const int N, const float alpha, float *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void catlas_dset(const int N, const double alpha, double *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void catlas_cset(const int N, const void *alpha, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void catlas_zset(const int N, const void *alpha, void *X, const int incX) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/*
 * The function that the BLAS calls when an argument is not correct:
 * the name of the function, the name of the argument, its position
 * and its value. SetBLASParamErrorProc sets it.
 */
typedef void (*BLASParamErrorProc)(const char *funcName, const char *paramName, const int *paramPos, const int *paramValue);
void SetBLASParamErrorProc(BLASParamErrorProc ErrorProc);

/* The error handlers. */
void cblas_xerbla(int p, const char *rout, const char *form, ...) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void cblas_errprn(int ierr, int info, char *form, ...) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

/* Releases the memory that the BLAS uses for the threads of the caller (Mac OS X 10.4 and later). */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
void ATLU_DestroyThreadMemory() AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif
