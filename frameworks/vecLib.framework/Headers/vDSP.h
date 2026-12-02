/*
 * vDSP.h: the digital signal processing functions of vecLib: Fourier
 * transforms, convolution, and vector and matrix arithmetic.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published vDSP documentation.
 *
 * Mac OS X 10.4 added the names with the vDSP_ prefix. The names
 * without the prefix are in Mac OS X 10.0 and later. A function with
 * the D suffix works on double values.
 */
#ifndef __VDSP__
#define __VDSP__

#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The length of a vector, and the distance between two elements. */
typedef unsigned long vDSP_Length;
typedef long vDSP_Stride;

/* A complex number, and a vector of complex numbers as two arrays. */
typedef struct DSPComplex { float real; float imag; } DSPComplex;
typedef struct DSPSplitComplex { float *realp; float *imagp; } DSPSplitComplex;
typedef struct DSPDoubleComplex { double real; double imag; } DSPDoubleComplex;
typedef struct DSPDoubleSplitComplex { double *realp; double *imagp; } DSPDoubleSplitComplex;
/* The old names of the complex types. */
typedef DSPComplex COMPLEX;
typedef DSPSplitComplex COMPLEX_SPLIT;
typedef DSPDoubleComplex DOUBLE_COMPLEX;
typedef DSPDoubleSplitComplex DOUBLE_COMPLEX_SPLIT;

/* The weights of a Fourier transform, from create_fftsetup. */
typedef struct OpaqueFFTSetup *FFTSetup;
typedef struct OpaqueFFTSetupD *FFTSetupD;

/* The direction and the radix of a Fourier transform. */
typedef int FFTDirection;
typedef int FFTRadix;
enum { kFFTDirection_Forward = 1, kFFTDirection_Inverse = -1 };
enum { kFFTRadix2 = 0, kFFTRadix3 = 1, kFFTRadix5 = 2 };
enum { FFT_FORWARD = kFFTDirection_Forward, FFT_INVERSE = kFFTDirection_Inverse };
enum { FFT_RADIX2 = kFFTRadix2, FFT_RADIX3 = kFFTRadix3, FFT_RADIX5 = kFFTRadix5 };

/* The flags of the window functions. */
enum { vDSP_HALF_WINDOW = 1, vDSP_HANN_DENORM = 0, vDSP_HANN_NORM = 2 };


/* The functions with the vDSP_ prefix (10.4 and later, except as marked). */
void vDSP_blkman_window(float *C, vDSP_Length N, int Flag) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_blkman_windowD(double *C, vDSP_Length N, int Flag) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_conv(const float *A, vDSP_Stride IA, const float *F, vDSP_Stride IF, float *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_convD(const double *A, vDSP_Stride IA, const double *F, vDSP_Stride IF, double *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
FFTSetup vDSP_create_fftsetup(vDSP_Length Log2n, FFTRadix Radix) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
FFTSetupD vDSP_create_fftsetupD(vDSP_Length Log2n, FFTRadix Radix) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_ctoz(const DSPComplex *C, vDSP_Stride IC, DSPSplitComplex *Z, vDSP_Stride IZ, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_ctozD(const DSPDoubleComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *Z, vDSP_Stride IZ, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_deq22(const float *A, vDSP_Stride IA, const float *B, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_deq22D(const double *A, vDSP_Stride IA, const double *B, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_desamp(const float *A, vDSP_Stride DF, const float *F, float *C, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_desampD(const double *A, vDSP_Stride DF, const double *F, double *C, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_destroy_fftsetup(FFTSetup Setup) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_destroy_fftsetupD(FFTSetupD Setup) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_dotpr(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_dotprD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_f3x3(const float *A, vDSP_Length NR, vDSP_Length NC, const float *F, float *C) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_f3x3D(const double *A, vDSP_Length NR, vDSP_Length NC, const double *F, double *C) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_f5x5(const float *A, vDSP_Length NR, vDSP_Length NC, const float *F, float *C) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_f5x5D(const double *A, vDSP_Length NR, vDSP_Length NC, const double *F, double *C) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft2d_zip(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft2d_zipD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft2d_zipt(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC1, vDSP_Stride IC0, DSPSplitComplex *Buffer, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft2d_ziptD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC1, vDSP_Stride IC0, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft2d_zop(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA0, vDSP_Stride IA1, DSPSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft2d_zopD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA0, vDSP_Stride IA1, DSPDoubleSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft2d_zopt(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA0, vDSP_Stride IA1, DSPSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, DSPSplitComplex *Buffer, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft2d_zoptD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA0, vDSP_Stride IA1, DSPDoubleSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft2d_zrip(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft2d_zripD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft2d_zript(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC1, vDSP_Stride IC0, DSPSplitComplex *Buffer, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft2d_zriptD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC1, vDSP_Stride IC0, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft2d_zrop(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA0, vDSP_Stride IA1, DSPSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft2d_zropD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA0, vDSP_Stride IA1, DSPDoubleSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft2d_zropt(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA0, vDSP_Stride IA1, DSPSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, DSPSplitComplex *Buffer, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft2d_zroptD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA0, vDSP_Stride IA1, DSPDoubleSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft3_zop(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft3_zopD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft5_zop(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft5_zopD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft_zip(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft_zipD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft_zipt(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft_ziptD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft_zop(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft_zopD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft_zopt(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft_zoptD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft_zrip(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft_zripD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft_zript(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft_zriptD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft_zrop(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft_zropD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft_zropt(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fft_zroptD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fftm_zip(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Stride IM, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fftm_zipD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Stride IM, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fftm_zipt(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Stride IM, DSPSplitComplex *Buffer, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fftm_ziptD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Stride IM, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fftm_zop(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, vDSP_Stride IMA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Stride IMC, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fftm_zopD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, vDSP_Stride IMA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Stride IMC, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fftm_zopt(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, vDSP_Stride IMA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Stride IMC, DSPSplitComplex *Buffer, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fftm_zoptD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, vDSP_Stride IMA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Stride IMC, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fftm_zrip(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Stride IM, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fftm_zripD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Stride IM, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fftm_zript(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Stride IM, DSPSplitComplex *Buffer, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fftm_zriptD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Stride IM, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fftm_zrop(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, vDSP_Stride IMA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Stride IMC, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fftm_zropD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, vDSP_Stride IMA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Stride IMC, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fftm_zropt(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, vDSP_Stride IMA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Stride IMC, DSPSplitComplex *Buffer, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_fftm_zroptD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, vDSP_Stride IMA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Stride IMC, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_hamm_window(float *C, vDSP_Length N, int Flag) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_hamm_windowD(double *C, vDSP_Length N, int Flag) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_hann_window(float *C, vDSP_Length N, int Flag) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_hann_windowD(double *C, vDSP_Length N, int Flag) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_imgfir(const float *A, vDSP_Length NR, vDSP_Length NC, const float *F, float *C, vDSP_Length P, vDSP_Length Q) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_imgfirD(const double *A, vDSP_Length NR, vDSP_Length NC, const double *F, double *C, vDSP_Length P, vDSP_Length Q) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_maxmgv(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_maxmgvD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_maxmgvi(const float *A, vDSP_Stride IA, float *C, vDSP_Length *I, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_maxmgviD(const double *A, vDSP_Stride IA, double *C, vDSP_Length *I, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_maxv(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_maxvD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_maxvi(const float *A, vDSP_Stride IA, float *C, vDSP_Length *I, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_maxviD(const double *A, vDSP_Stride IA, double *C, vDSP_Length *I, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_meamgv(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_meamgvD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_meanv(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_meanvD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_measqv(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_measqvD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_minmgv(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_minmgvD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_minmgvi(const float *A, vDSP_Stride IA, float *C, vDSP_Length *I, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_minmgviD(const double *A, vDSP_Stride IA, double *C, vDSP_Length *I, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_minv(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_minvD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_minvi(const float *A, vDSP_Stride IA, float *C, vDSP_Length *I, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_minviD(const double *A, vDSP_Stride IA, double *C, vDSP_Length *I, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_mmov(const float *A, float *C, vDSP_Length NC, vDSP_Length NR, vDSP_Length TCA, vDSP_Length TCC) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_mmovD(const double *A, double *C, vDSP_Length NC, vDSP_Length NR, vDSP_Length TCA, vDSP_Length TCC) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_mmul(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_mmulD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_mtrans(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length M, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_mtransD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length M, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_mvessq(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_mvessqD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_nzcros(const float *A, vDSP_Stride IA, vDSP_Length B, vDSP_Length *C, vDSP_Length *D, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_nzcrosD(const double *A, vDSP_Stride IA, vDSP_Length B, vDSP_Length *C, vDSP_Length *D, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_polar(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_polarD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_rect(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_rectD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_rmsqv(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_rmsqvD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_svdiv(const float *A, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_svdivD(const double *A, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_sve(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_sveD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_svemg(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_svemgD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_svesq(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_svesqD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* The sum of the signed squares: *C = sum of A[n] * |A[n]|. */
void vDSP_svs(const float *A, vDSP_Stride IA, float *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_svsD(const double *A, vDSP_Stride IA, double *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vaam(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, vDSP_Stride IC, const float *D, vDSP_Stride ID, float *E, vDSP_Stride IE, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vaamD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, vDSP_Stride IC, const double *D, vDSP_Stride ID, double *E, vDSP_Stride IE, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vabs(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vabsD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vabsi(const int *A, vDSP_Stride IA, int *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vadd(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vaddD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vam(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, vDSP_Stride IC, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vamD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, vDSP_Stride IC, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vasbm(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, vDSP_Stride IC, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vasbmD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, vDSP_Stride IC, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vasm(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vasmD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vavlin(const float *A, vDSP_Stride IA, const float *B, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vavlinD(const double *A, vDSP_Stride IA, const double *B, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vclip(const float *A, vDSP_Stride IA, const float *B, const float *C, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vclipD(const double *A, vDSP_Stride IA, const double *B, const double *C, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vclipc(const float *A, vDSP_Stride IA, const float *B, const float *C, float *D, vDSP_Stride ID, vDSP_Length N, vDSP_Length *NLow, vDSP_Length *NHigh) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vclipcD(const double *A, vDSP_Stride IA, const double *B, const double *C, double *D, vDSP_Stride ID, vDSP_Length N, vDSP_Length *NLow, vDSP_Length *NHigh) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vclr(float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vclrD(double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vcmprs(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vcmprsD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vdbcon(const float *A, vDSP_Stride IA, const float *B, float *C, vDSP_Stride IC, vDSP_Length N, unsigned int F) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vdbconD(const double *A, vDSP_Stride IA, const double *B, double *C, vDSP_Stride IC, vDSP_Length N, unsigned int F) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vdist(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vdistD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vdiv(const float *B, vDSP_Stride IB, const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vdivD(const double *B, vDSP_Stride IB, const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vdivi(const int *B, vDSP_Stride IB, const int *A, vDSP_Stride IA, int *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vdpsp(const double *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_venvlp(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, vDSP_Stride IC, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_venvlpD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, vDSP_Stride IC, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_veqvi(const int *A, vDSP_Stride IA, const int *B, vDSP_Stride IB, int *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfill(const float *A, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfillD(const double *A, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfilli(const int *A, int *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfix16(const float *A, vDSP_Stride IA, short *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfix16D(const double *A, vDSP_Stride IA, short *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfix32(const float *A, vDSP_Stride IA, int *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfix32D(const double *A, vDSP_Stride IA, int *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfix8(const float *A, vDSP_Stride IA, char *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfix8D(const double *A, vDSP_Stride IA, char *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixr16(const float *A, vDSP_Stride IA, short *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixr16D(const double *A, vDSP_Stride IA, short *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixr32(const float *A, vDSP_Stride IA, int *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixr32D(const double *A, vDSP_Stride IA, int *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixr8(const float *A, vDSP_Stride IA, char *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixr8D(const double *A, vDSP_Stride IA, char *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixru16(const float *A, vDSP_Stride IA, unsigned short *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixru16D(const double *A, vDSP_Stride IA, unsigned short *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixru32(const float *A, vDSP_Stride IA, unsigned int *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixru32D(const double *A, vDSP_Stride IA, unsigned int *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixru8(const float *A, vDSP_Stride IA, unsigned char *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixru8D(const double *A, vDSP_Stride IA, unsigned char *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixu16(const float *A, vDSP_Stride IA, unsigned short *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixu16D(const double *A, vDSP_Stride IA, unsigned short *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixu32(const float *A, vDSP_Stride IA, unsigned int *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixu32D(const double *A, vDSP_Stride IA, unsigned int *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixu8(const float *A, vDSP_Stride IA, unsigned char *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfixu8D(const double *A, vDSP_Stride IA, unsigned char *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vflt16(const short *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vflt16D(const short *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vflt32(const int *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vflt32D(const int *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vflt8(const char *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vflt8D(const char *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfltu16(const unsigned short *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfltu16D(const unsigned short *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfltu32(const unsigned int *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfltu32D(const unsigned int *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfltu8(const unsigned char *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfltu8D(const unsigned char *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfrac(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vfracD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vgathr(const float *A, const vDSP_Length *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vgathrD(const double *A, const vDSP_Length *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vgathra(const float **A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vgathraD(const double **A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vgen(const float *A, const float *B, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vgenD(const double *A, const double *B, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vgenp(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length M) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vgenpD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length M) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_viclip(const float *A, vDSP_Stride IA, const float *B, const float *C, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_viclipD(const double *A, vDSP_Stride IA, const double *B, const double *C, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vindex(const float *A, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vindexD(const double *A, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vintb(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vintbD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vlim(const float *A, vDSP_Stride IA, const float *B, const float *C, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vlimD(const double *A, vDSP_Stride IA, const double *B, const double *C, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vlint(const float *A, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length M) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vlintD(const double *A, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length M) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vma(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, vDSP_Stride IC, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vmaD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, vDSP_Stride IC, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vmax(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vmaxD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vmaxmg(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vmaxmgD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vmin(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vminD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vminmg(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vminmgD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vmma(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, vDSP_Stride IC, const float *D, vDSP_Stride ID, float *E, vDSP_Stride IE, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vmmaD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, vDSP_Stride IC, const double *D, vDSP_Stride ID, double *E, vDSP_Stride IE, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vmmsb(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, vDSP_Stride IC, const float *D, vDSP_Stride ID, float *E, vDSP_Stride IE, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vmmsbD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, vDSP_Stride IC, const double *D, vDSP_Stride ID, double *E, vDSP_Stride IE, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vmsa(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vmsaD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vmsb(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, vDSP_Stride IC, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vmsbD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, vDSP_Stride IC, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vmul(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vmulD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vnabs(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vnabsD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vneg(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vnegD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vpoly(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vpolyD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vpythg(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, vDSP_Stride IC, const float *D, vDSP_Stride ID, float *E, vDSP_Stride IE, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vpythgD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, vDSP_Stride IC, const double *D, vDSP_Stride ID, double *E, vDSP_Stride IE, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vqint(const float *A, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length M) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vqintD(const double *A, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length M) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vramp(const float *A, const float *B, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vrampD(const double *A, const double *B, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vrsum(const float *A, vDSP_Stride IA, const float *B, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vrsumD(const double *A, vDSP_Stride IA, const double *B, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vrvrs(float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vrvrsD(double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsadd(const float *A, vDSP_Stride IA, const float *B, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsaddD(const double *A, vDSP_Stride IA, const double *B, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsaddi(const int *A, vDSP_Stride IA, const int *B, int *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsbm(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsbmD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsbsbm(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, vDSP_Stride IC, const float *D, vDSP_Stride ID, float *E, vDSP_Stride IE, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsbsbmD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, vDSP_Stride IC, const double *D, vDSP_Stride ID, double *E, vDSP_Stride IE, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsbsm(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsbsmD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsdiv(const float *A, vDSP_Stride IA, const float *B, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsdivD(const double *A, vDSP_Stride IA, const double *B, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsdivi(const int *A, vDSP_Stride IA, const int *B, int *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsimps(const float *A, vDSP_Stride IA, const float *B, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsimpsD(const double *A, vDSP_Stride IA, const double *B, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsma(const float *A, vDSP_Stride IA, const float *B, const float *C, vDSP_Stride IC, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsmaD(const double *A, vDSP_Stride IA, const double *B, const double *C, vDSP_Stride IC, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsmsa(const float *A, vDSP_Stride IA, const float *B, const float *C, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsmsaD(const double *A, vDSP_Stride IA, const double *B, const double *C, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsmsb(const float *A, vDSP_Stride IA, const float *B, const float *C, vDSP_Stride IC, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsmsbD(const double *A, vDSP_Stride IA, const double *B, const double *C, vDSP_Stride IC, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsmul(const float *A, vDSP_Stride IA, const float *B, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsmulD(const double *A, vDSP_Stride IA, const double *B, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsort(float *C, vDSP_Length N, int Order) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsortD(double *C, vDSP_Length N, int Order) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsorti(float *C, vDSP_Length *I, vDSP_Length *Temporary, vDSP_Length N, int Order) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsortiD(double *C, vDSP_Length *I, vDSP_Length *Temporary, vDSP_Length N, int Order) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vspdp(const float *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsq(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsqD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vssq(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vssqD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsub(const float *B, vDSP_Stride IB, const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vsubD(const double *B, vDSP_Stride IB, const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vswap(float *A, vDSP_Stride IA, float *B, vDSP_Stride IB, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vswapD(double *A, vDSP_Stride IA, double *B, vDSP_Stride IB, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vswsum(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vswsumD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vtabi(const float *A, vDSP_Stride IA, const float *S1, const float *S2, const float *C, vDSP_Length M, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vtabiD(const double *A, vDSP_Stride IA, const double *S1, const double *S2, const double *C, vDSP_Length M, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vthr(const float *A, vDSP_Stride IA, const float *B, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vthrD(const double *A, vDSP_Stride IA, const double *B, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vthres(const float *A, vDSP_Stride IA, const float *B, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vthresD(const double *A, vDSP_Stride IA, const double *B, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vthrsc(const float *A, vDSP_Stride IA, const float *B, const float *C, float *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vthrscD(const double *A, vDSP_Stride IA, const double *B, const double *C, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vtmerg(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vtmergD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vtrapz(const float *A, vDSP_Stride IA, const float *B, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_vtrapzD(const double *A, vDSP_Stride IA, const double *B, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_wiener(vDSP_Length L, const float *A, const float *C, float *F, float *P, int IFLG, int *IERR) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_wienerD(vDSP_Length L, const double *A, const double *C, double *F, double *P, int IFLG, int *IERR) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zaspec(DSPSplitComplex *A, float *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zaspecD(DSPDoubleSplitComplex *A, double *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zcoher(float *A, float *B, DSPSplitComplex *C, float *D, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zcoherD(double *A, double *B, DSPDoubleSplitComplex *C, double *D, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zconv(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *F, vDSP_Stride IF, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zconvD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *F, vDSP_Stride IF, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zcspec(DSPSplitComplex *A, DSPSplitComplex *B, DSPSplitComplex *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zcspecD(DSPDoubleSplitComplex *A, DSPDoubleSplitComplex *B, DSPDoubleSplitComplex *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zdotpr(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zdotprD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zidotpr(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zidotprD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zmma(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *D, vDSP_Stride ID, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zmmaD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *D, vDSP_Stride ID, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zmms(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *D, vDSP_Stride ID, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zmmsD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *D, vDSP_Stride ID, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zmmul(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zmmulD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zmsm(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *D, vDSP_Stride ID, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zmsmD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *D, vDSP_Stride ID, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zrdesamp(DSPSplitComplex *A, vDSP_Stride DF, const float *F, DSPSplitComplex *C, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zrdesampD(DSPDoubleSplitComplex *A, vDSP_Stride DF, const double *F, DSPDoubleSplitComplex *C, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zrdotpr(DSPSplitComplex *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zrdotprD(DSPDoubleSplitComplex *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zrvadd(DSPSplitComplex *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zrvaddD(DSPDoubleSplitComplex *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zrvdiv(DSPSplitComplex *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zrvdivD(DSPDoubleSplitComplex *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zrvmul(DSPSplitComplex *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zrvmulD(DSPDoubleSplitComplex *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zrvsub(DSPSplitComplex *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zrvsubD(DSPDoubleSplitComplex *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_ztoc(const DSPSplitComplex *Z, vDSP_Stride IZ, DSPComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_ztocD(const DSPDoubleSplitComplex *Z, vDSP_Stride IZ, DSPDoubleComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_ztrans(float *A, DSPSplitComplex *B, DSPSplitComplex *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_ztransD(double *A, DSPDoubleSplitComplex *B, DSPDoubleSplitComplex *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvabs(DSPSplitComplex *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvabsD(DSPDoubleSplitComplex *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvadd(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvaddD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvcma(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvcmaD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvcmul(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvcmulD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvconj(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvconjD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvdiv(DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvdivD(DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvfill(DSPSplitComplex *A, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvfillD(DSPDoubleSplitComplex *A, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvmags(DSPSplitComplex *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvmagsD(DSPDoubleSplitComplex *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvmgsa(DSPSplitComplex *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvmgsaD(DSPDoubleSplitComplex *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvmov(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvmovD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvmul(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N, int Conjugate) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvmulD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N, int Conjugate) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvneg(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvnegD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvphas(DSPSplitComplex *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvphasD(DSPDoubleSplitComplex *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvsma(DSPSplitComplex *A, vDSP_Stride IA, const DSPSplitComplex *B, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvsmaD(DSPDoubleSplitComplex *A, vDSP_Stride IA, const DSPDoubleSplitComplex *B, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvsub(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvsubD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvzsml(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
void vDSP_zvzsmlD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/*
 * The discrete Fourier transform of any length that is f * 2^n, with
 * f 1, 3, 5 or 15 (10.5 and later). vDSP_DFT_CreateSetup makes the
 * setup for Length complex elements. If Previous is not NULL, the new
 * setup can share memory with it. Release each setup with
 * vDSP_DFT_DestroySetup.
 */
typedef struct vDSP_DFT_SetupStruct *vDSP_DFT_Setup;
enum vDSP_DFT_Direction { vDSP_DFT_FORWARD = +1, vDSP_DFT_INVERSE = -1 };
typedef enum vDSP_DFT_Direction vDSP_DFT_Direction;
vDSP_DFT_Setup vDSP_DFT_CreateSetup(vDSP_DFT_Setup Previous, vDSP_Length Length) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
void vDSP_DFT_DestroySetup(vDSP_DFT_Setup Setup) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
void vDSP_DFT_zop(const vDSP_DFT_Setup Setup, const float *Ir, const float *Ii, vDSP_Stride Is, float *Or, float *Oi, vDSP_Stride Os, vDSP_DFT_Direction Direction) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/*
 * Fourier transforms of 16 or 32 complex elements, with no setup
 * (10.5 and later). The _copv functions use interleaved complex data.
 * The _zopv functions use split complex data. The arrays must be
 * aligned to 16 bytes.
 */
void vDSP_FFT16_copv(float *Output, const float *Input, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
void vDSP_FFT32_copv(float *Output, const float *Input, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
void vDSP_FFT16_zopv(float *Or, float *Oi, const float *Ir, const float *Ii, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
void vDSP_FFT32_zopv(float *Or, float *Oi, const float *Ir, const float *Ii, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The functions without the prefix. */
void conv(const float *A, vDSP_Stride IA, const float *F, vDSP_Stride IF, float *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length P);
void convD(const double *A, vDSP_Stride IA, const double *F, vDSP_Stride IF, double *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
FFTSetup create_fftsetup(vDSP_Length Log2n, FFTRadix Radix);
FFTSetupD create_fftsetupD(vDSP_Length Log2n, FFTRadix Radix) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void ctoz(const DSPComplex *C, vDSP_Stride IC, DSPSplitComplex *Z, vDSP_Stride IZ, vDSP_Length N);
void ctozD(const DSPDoubleComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *Z, vDSP_Stride IZ, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void destroy_fftsetup(FFTSetup Setup);
void destroy_fftsetupD(FFTSetupD Setup) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void dotpr(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Length N);
void dotprD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void f3x3(const float *A, vDSP_Length NR, vDSP_Length NC, const float *F, float *C) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void f3x3D(const double *A, vDSP_Length NR, vDSP_Length NC, const double *F, double *C) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void f5x5(const float *A, vDSP_Length NR, vDSP_Length NC, const float *F, float *C) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void f5x5D(const double *A, vDSP_Length NR, vDSP_Length NC, const double *F, double *C) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft2d_zip(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction);
void fft2d_zipD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft2d_zipt(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC1, vDSP_Stride IC0, DSPSplitComplex *Buffer, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction);
void fft2d_ziptD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC1, vDSP_Stride IC0, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft2d_zop(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA0, vDSP_Stride IA1, DSPSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction);
void fft2d_zopD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA0, vDSP_Stride IA1, DSPDoubleSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft2d_zopt(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA0, vDSP_Stride IA1, DSPSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, DSPSplitComplex *Buffer, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction);
void fft2d_zoptD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA0, vDSP_Stride IA1, DSPDoubleSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft2d_zrip(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction);
void fft2d_zripD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft2d_zript(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC1, vDSP_Stride IC0, DSPSplitComplex *Buffer, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction);
void fft2d_zriptD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC1, vDSP_Stride IC0, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft2d_zrop(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA0, vDSP_Stride IA1, DSPSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction);
void fft2d_zropD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA0, vDSP_Stride IA1, DSPDoubleSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft2d_zropt(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA0, vDSP_Stride IA1, DSPSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, DSPSplitComplex *Buffer, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction);
void fft2d_zroptD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA0, vDSP_Stride IA1, DSPDoubleSplitComplex *C, vDSP_Stride IC0, vDSP_Stride IC1, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N0, vDSP_Length Log2N1, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft3_zop(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft3_zopD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft5_zop(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft5_zopD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft_cip(FFTSetup Setup, DSPComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft_cipt(FFTSetup Setup, DSPComplex *C, vDSP_Stride IC, DSPSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft_cop(FFTSetup Setup, DSPComplex *A, vDSP_Stride IA, DSPComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft_copt(FFTSetup Setup, DSPComplex *A, vDSP_Stride IA, DSPComplex *C, vDSP_Stride IC, DSPSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft_zip(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction);
void fft_zipD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft_zipt(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction);
void fft_ziptD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft_zop(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction);
void fft_zopD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft_zopt(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction);
void fft_zoptD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft_zrip(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction);
void fft_zripD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft_zript(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction);
void fft_zriptD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft_zrop(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction);
void fft_zropD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fft_zropt(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction);
void fft_zroptD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fftm_zip(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Stride IM, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fftm_zipD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Stride IM, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fftm_zipt(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Stride IM, DSPSplitComplex *Buffer, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fftm_ziptD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Stride IM, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fftm_zop(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, vDSP_Stride IMA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Stride IMC, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fftm_zopD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, vDSP_Stride IMA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Stride IMC, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fftm_zopt(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, vDSP_Stride IMA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Stride IMC, DSPSplitComplex *Buffer, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fftm_zoptD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, vDSP_Stride IMA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Stride IMC, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fftm_zrip(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Stride IM, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fftm_zripD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Stride IM, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fftm_zript(FFTSetup Setup, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Stride IM, DSPSplitComplex *Buffer, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fftm_zriptD(FFTSetupD Setup, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Stride IM, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fftm_zrop(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, vDSP_Stride IMA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Stride IMC, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fftm_zropD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, vDSP_Stride IMA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Stride IMC, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fftm_zropt(FFTSetup Setup, DSPSplitComplex *A, vDSP_Stride IA, vDSP_Stride IMA, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Stride IMC, DSPSplitComplex *Buffer, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void fftm_zroptD(FFTSetupD Setup, DSPDoubleSplitComplex *A, vDSP_Stride IA, vDSP_Stride IMA, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Stride IMC, DSPDoubleSplitComplex *Buffer, vDSP_Length Log2N, vDSP_Length M, FFTDirection Direction) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void imgfir(const float *A, vDSP_Length NR, vDSP_Length NC, const float *F, float *C, vDSP_Length P, vDSP_Length Q) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void imgfirD(const double *A, vDSP_Length NR, vDSP_Length NC, const double *F, double *C, vDSP_Length P, vDSP_Length Q) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void mmul(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void mmulD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void mtrans(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length M, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void mtransD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length M, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void vadd(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N);
void vaddD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void vam(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, const float *C, vDSP_Stride IC, float *D, vDSP_Stride ID, vDSP_Length N);
void vamD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, const double *C, vDSP_Stride IC, double *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void vmul(const float *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, float *C, vDSP_Stride IC, vDSP_Length N);
void vmulD(const double *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void vsmul(const float *A, vDSP_Stride IA, const float *B, float *C, vDSP_Stride IC, vDSP_Length N);
void vsmulD(const double *A, vDSP_Stride IA, const double *B, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void vsq(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N);
void vsqD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void vssq(const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N);
void vssqD(const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void vsub(const float *B, vDSP_Stride IB, const float *A, vDSP_Stride IA, float *C, vDSP_Stride IC, vDSP_Length N);
void vsubD(const double *B, vDSP_Stride IB, const double *A, vDSP_Stride IA, double *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zconv(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *F, vDSP_Stride IF, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length P);
void zconvD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *F, vDSP_Stride IF, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zdotpr(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Length N);
void zdotprD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zidotpr(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Length N);
void zidotprD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zmma(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *D, vDSP_Stride ID, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zmmaD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *D, vDSP_Stride ID, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zmms(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *D, vDSP_Stride ID, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zmmsD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *D, vDSP_Stride ID, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zmmul(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zmmulD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zmsm(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *D, vDSP_Stride ID, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zmsmD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *D, vDSP_Stride ID, vDSP_Length M, vDSP_Length N, vDSP_Length P) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zrdotpr(DSPSplitComplex *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Length N);
void zrdotprD(DSPDoubleSplitComplex *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zrvadd(DSPSplitComplex *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N);
void zrvaddD(DSPDoubleSplitComplex *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zrvmul(DSPSplitComplex *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N);
void zrvmulD(DSPDoubleSplitComplex *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zrvsub(DSPSplitComplex *A, vDSP_Stride IA, const float *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N);
void zrvsubD(DSPDoubleSplitComplex *A, vDSP_Stride IA, const double *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void ztoc(const DSPSplitComplex *Z, vDSP_Stride IZ, DSPComplex *C, vDSP_Stride IC, vDSP_Length N);
void ztocD(const DSPDoubleSplitComplex *Z, vDSP_Stride IZ, DSPDoubleComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zvadd(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N);
void zvaddD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zvcma(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, DSPSplitComplex *D, vDSP_Stride ID, vDSP_Length N);
void zvcmaD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, DSPDoubleSplitComplex *D, vDSP_Stride ID, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zvmul(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N, int Conjugate);
void zvmulD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N, int Conjugate) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
void zvsub(DSPSplitComplex *A, vDSP_Stride IA, DSPSplitComplex *B, vDSP_Stride IB, DSPSplitComplex *C, vDSP_Stride IC, vDSP_Length N);
void zvsubD(DSPDoubleSplitComplex *A, vDSP_Stride IA, DSPDoubleSplitComplex *B, vDSP_Stride IB, DSPDoubleSplitComplex *C, vDSP_Stride IC, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Make the setup of a complex-to-complex DFT of LENGTH points. PREVIOUS is a setup to share data with, or NULL. */
vDSP_DFT_Setup vDSP_DFT_zop_CreateSetup(vDSP_DFT_Setup Previous, vDSP_Length Length, vDSP_DFT_Direction Direction) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Make the setup of a real-to-complex DFT of LENGTH points. PREVIOUS is a setup to share data with, or NULL. */
vDSP_DFT_Setup vDSP_DFT_zrop_CreateSetup(vDSP_DFT_Setup Previous, vDSP_Length Length, vDSP_DFT_Direction Direction) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Do the DFT of SETUP on the input Ir, Ii (real and imaginary parts) into the output Or, Oi. */
void vDSP_DFT_Execute(const struct vDSP_DFT_SetupStruct *Setup, const float *Ir, const float *Ii, float *Or, float *Oi) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The dot products of A0 and of A1 with B: C0 and C1. */
void vDSP_dotpr2(const float *A0, vDSP_Stride IA0, const float *A1, vDSP_Stride IA1, const float *B, vDSP_Stride IB, float *C0, float *C1, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The dot product of A and B in the fixed-point format 1.15. */
void vDSP_dotpr_s1_15(const short *A, vDSP_Stride IA, const short *B, vDSP_Stride IB, short *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The dot products of A0 and of A1 with B in the fixed-point format 1.15. */
void vDSP_dotpr2_s1_15(const short *A0, vDSP_Stride IA0, const short *A1, vDSP_Stride IA1, const short *B, vDSP_Stride IB, short *C0, short *C1, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The dot product of A and B in the fixed-point format 8.24. */
void vDSP_dotpr_s8_24(const int *A, vDSP_Stride IA, const int *B, vDSP_Stride IB, int *C, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The dot products of A0 and of A1 with B in the fixed-point format 8.24. */
void vDSP_dotpr2_s8_24(const int *A0, vDSP_Stride IA0, const int *A1, vDSP_Stride IA1, const int *B, vDSP_Stride IB, int *C0, int *C1, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* O[i] = I[i] * (*Start + i * *Step). *Start gets the next ramp value. */
void vDSP_vrampmul(const float *I, vDSP_Stride IS, float *Start, const float *Step, float *O, vDSP_Stride OS, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* O[i] += I[i] * (*Start + i * *Step). *Start gets the next ramp value. */
void vDSP_vrampmuladd(const float *I, vDSP_Stride IS, float *Start, const float *Step, float *O, vDSP_Stride OS, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* O0[i] = I0[i] * r and O1[i] = I1[i] * r, with the ramp r = *Start + i * *Step. */
void vDSP_vrampmul2(const float *I0, const float *I1, vDSP_Stride IS, float *Start, const float *Step, float *O0, float *O1, vDSP_Stride OS, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* O0[i] += I0[i] * r and O1[i] += I1[i] * r, with the ramp r = *Start + i * *Step. */
void vDSP_vrampmuladd2(const float *I0, const float *I1, vDSP_Stride IS, float *Start, const float *Step, float *O0, float *O1, vDSP_Stride OS, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* O[i] = I[i] * (*Start + i * *Step) in the fixed-point format 1.15. *Start gets the next ramp value. */
void vDSP_vrampmul_s1_15(const short *I, vDSP_Stride IS, short *Start, const short *Step, short *O, vDSP_Stride OS, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* O[i] += I[i] * (*Start + i * *Step) in the fixed-point format 1.15. *Start gets the next ramp value. */
void vDSP_vrampmuladd_s1_15(const short *I, vDSP_Stride IS, short *Start, const short *Step, short *O, vDSP_Stride OS, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* O0[i] = I0[i] * r and O1[i] = I1[i] * r, with the ramp r = *Start + i * *Step in the fixed-point format 1.15. */
void vDSP_vrampmul2_s1_15(const short *I0, const short *I1, vDSP_Stride IS, short *Start, const short *Step, short *O0, short *O1, vDSP_Stride OS, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* O0[i] += I0[i] * r and O1[i] += I1[i] * r, with the ramp r = *Start + i * *Step in the fixed-point format 1.15. */
void vDSP_vrampmuladd2_s1_15(const short *I0, const short *I1, vDSP_Stride IS, short *Start, const short *Step, short *O0, short *O1, vDSP_Stride OS, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* O[i] = I[i] * (*Start + i * *Step) in the fixed-point format 8.24. *Start gets the next ramp value. */
void vDSP_vrampmul_s8_24(const int *I, vDSP_Stride IS, int *Start, const int *Step, int *O, vDSP_Stride OS, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* O[i] += I[i] * (*Start + i * *Step) in the fixed-point format 8.24. *Start gets the next ramp value. */
void vDSP_vrampmuladd_s8_24(const int *I, vDSP_Stride IS, int *Start, const int *Step, int *O, vDSP_Stride OS, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* O0[i] = I0[i] * r and O1[i] = I1[i] * r, with the ramp r = *Start + i * *Step in the fixed-point format 8.24. */
void vDSP_vrampmul2_s8_24(const int *I0, const int *I1, vDSP_Stride IS, int *Start, const int *Step, int *O0, int *O1, vDSP_Stride OS, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* O0[i] += I0[i] * r and O1[i] += I1[i] * r, with the ramp r = *Start + i * *Step in the fixed-point format 8.24. */
void vDSP_vrampmuladd2_s8_24(const int *I0, const int *I1, vDSP_Stride IS, int *Start, const int *Step, int *O0, int *O1, vDSP_Stride OS, vDSP_Length N) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif
