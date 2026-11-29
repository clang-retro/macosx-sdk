/*
 * Transform.h: color matrix, gamma, polynomial and table transforms of images.
 *
 * An 8 bit matrix is of int16_t, and the result is divided by
 * divisor.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published vImage documentation.
 */
#ifndef __VIMAGE_TRANSFORM__
#define __VIMAGE_TRANSFORM__

#include <vImage/vImage_Types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The gamma types of vImageCreateGammaFunction. */
enum {
	kvImageGamma_UseGammaValue = 0,
	kvImageGamma_UseGammaValue_half_precision = 1,
	kvImageGamma_5_over_9_half_precision = 2,
	kvImageGamma_9_over_5_half_precision = 3,
	kvImageGamma_5_over_11_half_precision = 4,
	kvImageGamma_11_over_5_half_precision = 5,
	kvImageGamma_sRGB_forward_half_precision = 6,
	kvImageGamma_sRGB_reverse_half_precision = 7,
	kvImageGamma_11_over_9_half_precision = 8,
	kvImageGamma_9_over_11_half_precision = 9,
	kvImageGamma_BT709_forward_half_precision = 10,
	kvImageGamma_BT709_reverse_half_precision = 11
};

extern vImage_Error vImageMatrixMultiply_Planar8(const vImage_Buffer *srcs[], const vImage_Buffer *dests[], uint32_t src_planes, uint32_t dest_planes, const int16_t matrix[], int32_t divisor, const int16_t *pre_bias, const int32_t *post_bias, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageMatrixMultiply_PlanarF(const vImage_Buffer *srcs[], const vImage_Buffer *dests[], uint32_t src_planes, uint32_t dest_planes, const float matrix[], const float *pre_bias, const float *post_bias, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageMatrixMultiply_ARGB8888(const vImage_Buffer *src, const vImage_Buffer *dest, const int16_t matrix[16], int32_t divisor, const int16_t *pre_bias, const int32_t *post_bias, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageMatrixMultiply_ARGBFFFF(const vImage_Buffer *src, const vImage_Buffer *dest, const float matrix[16], const float *pre_bias, const float *post_bias, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern GammaFunction vImageCreateGammaFunction(float gamma, int gamma_type, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern void vImageDestroyGammaFunction(GammaFunction f) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageGamma_Planar8toPlanarF(const vImage_Buffer *src, const vImage_Buffer *dest, const GammaFunction gamma, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageGamma_PlanarFtoPlanar8(const vImage_Buffer *src, const vImage_Buffer *dest, const GammaFunction gamma, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageGamma_PlanarF(const vImage_Buffer *src, const vImage_Buffer *dest, const GammaFunction gamma, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImagePiecewisePolynomial_PlanarF(const vImage_Buffer *src, const vImage_Buffer *dest, const float **coefficients, const float *boundaries, uint32_t order, uint32_t log2segments, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImagePiecewisePolynomial_Planar8toPlanarF(const vImage_Buffer *src, const vImage_Buffer *dest, const float **coefficients, const float *boundaries, uint32_t order, uint32_t log2segments, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImagePiecewisePolynomial_PlanarFtoPlanar8(const vImage_Buffer *src, const vImage_Buffer *dest, const float **coefficients, const float *boundaries, uint32_t order, uint32_t log2segments, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImagePiecewiseRational_PlanarF(const vImage_Buffer *src, const vImage_Buffer *dest, const float **topCoefficients, const float **bottomCoefficients, const float *boundaries, uint32_t topOrder, uint32_t bottomOrder, uint32_t log2segments, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageLookupTable_Planar8toPlanarF(const vImage_Buffer *src, const vImage_Buffer *dest, const Pixel_F table[256], vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageLookupTable_PlanarFtoPlanar8(const vImage_Buffer *src, const vImage_Buffer *dest, const Pixel_8 table[4096], vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageInterpolatedLookupTable_PlanarF(const vImage_Buffer *src, const vImage_Buffer *dest, const Pixel_F *table, vImagePixelCount tableEntries, float maxFloat, float minFloat, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
