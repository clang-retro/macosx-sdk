/*
 * vectorOps.h: matrix products and BLAS functions on arrays of vectors.
 *
 * A matrix of the vMult functions is in row-major order, with four
 * floats in each vector. The sMult and dMult functions do the same
 * products on float and double matrices. In the vS functions, the
 * counts are numbers of floats and must be multiples of 4. A form
 * argument is 'N' for the matrix or 'T' for its transpose. The vector
 * functions need AltiVec (-maltivec) on PowerPC and SSE2 on Intel.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published vecLib documentation.
 */
#ifndef __VECTOROPS__
#define __VECTOROPS__

#include <AvailabilityMacros.h>
#include <vecLib/vecLibTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Matrix products of float and double matrices. */
extern void sMultVecMat_4x4(const float X[4], const float A[4][4], float Y[4]) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void sMultMatVec_4x4(const float A[4][4], const float X[4], float Y[4]) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void sMultMatMat_4x4(const float A[4][4], const float B[4][4], float C[4][4]) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void sMultVecMat_8x8(const float X[8], const float A[8][8], float Y[8]) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void sMultMatVec_8x8(const float A[8][8], const float X[8], float Y[8]) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void sMultMatMat_8x8(const float A[8][8], const float B[8][8], float C[8][8]) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void sMultVecMat_16x16(const float X[16], const float A[16][16], float Y[16]) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void sMultMatVec_16x16(const float A[16][16], const float X[16], float Y[16]) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void sMultMatMat_16x16(const float A[16][16], const float B[16][16], float C[16][16]) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void sMultVecMat_32x32(const float X[32], const float A[32][32], float Y[32]) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void sMultMatVec_32x32(const float A[32][32], const float X[32], float Y[32]) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void sMultMatMat_32x32(const float A[32][32], const float B[32][32], float C[32][32]) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void dMultVecMat_4x4(const double X[4], const double A[4][4], double Y[4]) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void dMultMatVec_4x4(const double A[4][4], const double X[4], double Y[4]) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void dMultMatMat_4x4(const double A[4][4], const double B[4][4], double C[4][4]) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void dMultVecMat_8x8(const double X[8], const double A[8][8], double Y[8]) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void dMultMatVec_8x8(const double A[8][8], const double X[8], double Y[8]) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void dMultMatMat_8x8(const double A[8][8], const double B[8][8], double C[8][8]) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void dMultVecMat_16x16(const double X[16], const double A[16][16], double Y[16]) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void dMultMatVec_16x16(const double A[16][16], const double X[16], double Y[16]) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void dMultMatMat_16x16(const double A[16][16], const double B[16][16], double C[16][16]) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void dMultVecMat_32x32(const double X[32], const double A[32][32], double Y[32]) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void dMultMatVec_32x32(const double A[32][32], const double X[32], double Y[32]) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern void dMultMatMat_32x32(const double A[32][32], const double B[32][32], double C[32][32]) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#if defined(__VEC__) || defined(__SSE2__)

/* Matrix products of vector matrices. */
extern void vMultVecMat_4x4(const vFloat X[1], const vFloat A[4][1], vFloat Y[1]);
extern void vMultMatVec_4x4(const vFloat A[4][1], const vFloat X[1], vFloat Y[1]);
extern void vMultMatMat_4x4(const vFloat A[4][1], const vFloat B[4][1], vFloat C[4][1]);
extern void vMultVecMat_8x8(const vFloat X[2], const vFloat A[8][2], vFloat Y[2]);
extern void vMultMatVec_8x8(const vFloat A[8][2], const vFloat X[2], vFloat Y[2]);
extern void vMultMatMat_8x8(const vFloat A[8][2], const vFloat B[8][2], vFloat C[8][2]);
extern void vMultVecMat_16x16(const vFloat X[4], const vFloat A[16][4], vFloat Y[4]);
extern void vMultMatVec_16x16(const vFloat A[16][4], const vFloat X[4], vFloat Y[4]);
extern void vMultMatMat_16x16(const vFloat A[16][4], const vFloat B[16][4], vFloat C[16][4]);
extern void vMultVecMat_32x32(const vFloat X[8], const vFloat A[32][8], vFloat Y[8]);
extern void vMultMatVec_32x32(const vFloat A[32][8], const vFloat X[8], vFloat Y[8]);
extern void vMultMatMat_32x32(const vFloat A[32][8], const vFloat B[32][8], vFloat C[32][8]);

/* The BLAS on arrays of vectors. */
extern int vIsamax(int count, const vFloat x[]);
extern int vIsamin(int count, const vFloat x[]);
extern int vIsmax(int count, const vFloat x[]);
extern int vIsmin(int count, const vFloat x[]);
extern float vSasum(int count, const vFloat x[]);
extern float vSsum(int count, const vFloat x[]);
extern float vSdot(int n, const vFloat x[], const vFloat y[]);
extern float vSnrm2(int count, const vFloat x[]);
extern float vSnorm2(int count, const vFloat x[]);
extern void vSaxpy(int n, float alpha, const vFloat x[], vFloat y[]);
extern void vSyax(int n, float alpha, const vFloat x[], vFloat y[]);
extern void vSzaxpy(int n, float alpha, const vFloat x[], const vFloat y[], vFloat z[]);
extern void vSnaxpy(int n, int m, const vFloat a[], const vFloat x[], vFloat y[]);
extern void vSndot(int n, int m, float s[], int isw, const vFloat x[], const vFloat y[]);
extern void vScopy(int n, const vFloat x[], vFloat y[]);
extern void vSswap(int n, vFloat x[], vFloat y[]);
extern void vSscal(int n, float alpha, vFloat v[]);
extern void vSrot(int n, vFloat x[], vFloat y[], float c, float s);
extern void vSgemv(char forma, int m, int n, float alpha, const vFloat a[], const vFloat x[], float beta, vFloat y[]);
extern void vSgemx(int m, int n, float alpha, const vFloat a[], const vFloat x[], vFloat y[]);
extern void vSgemtx(int m, int n, float alpha, const vFloat a[], const vFloat x[], vFloat y[]);
extern void vSgeadd(int height, int width, const vFloat a[], char forma, const vFloat b[], char formb, vFloat c[]);
extern void vSgesub(int height, int width, const vFloat a[], char forma, const vFloat b[], char formb, vFloat c[]);
extern void vSgemul(int l, int m, int n, const vFloat a[], char forma, const vFloat b[], char formb, vFloat matrix[]);
extern void vSgemm(int l, int m, int n, const vFloat a[], char forma, const vFloat b[], char formb, vFloat c[], float alpha, float beta, vFloat matrix[]);
extern void vSgetmi(int size, vFloat x[]);
extern void vSgetmo(int height, int width, const vFloat x[], vFloat y[]);
extern void vSgevv(int l, int n, const vFloat a[], const vFloat b[], vFloat m[]);
#endif

#ifdef __cplusplus
}
#endif

#endif
