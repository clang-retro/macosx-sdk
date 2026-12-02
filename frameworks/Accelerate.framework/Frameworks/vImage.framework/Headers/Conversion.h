/*
 * Conversion.h: conversion between pixel formats, and channel operations.
 *
 * A copyMask has bit 8 for alpha, 4 for red, 2 for green and 1 for
 * blue.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published vImage documentation.
 */
#ifndef __VIMAGE_CONVERSION__
#define __VIMAGE_CONVERSION__

#include <vImage/vImage_Types.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The filter types of vImagePNGDecompressionFilter. */
enum {
	kvImage_PNG_FILTER_VALUE_NONE = 0,
	kvImage_PNG_FILTER_VALUE_SUB = 1,
	kvImage_PNG_FILTER_VALUE_UP = 2,
	kvImage_PNG_FILTER_VALUE_AVG = 3,
	kvImage_PNG_FILTER_VALUE_PAETH = 4
};

extern vImage_Error vImageClip_PlanarF(const vImage_Buffer *src, const vImage_Buffer *dest, Pixel_F maxFloat, Pixel_F minFloat, vImage_Flags flags);
extern vImage_Error vImageConvert_Planar8toPlanarF(const vImage_Buffer *src, const vImage_Buffer *dest, Pixel_F maxFloat, Pixel_F minFloat, vImage_Flags flags);
extern vImage_Error vImageConvert_PlanarFtoPlanar8(const vImage_Buffer *src, const vImage_Buffer *dest, Pixel_F maxFloat, Pixel_F minFloat, vImage_Flags flags);
extern vImage_Error vImageConvert_Planar8toARGB8888(const vImage_Buffer *srcA, const vImage_Buffer *srcR, const vImage_Buffer *srcG, const vImage_Buffer *srcB, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImageConvert_PlanarFtoARGBFFFF(const vImage_Buffer *srcA, const vImage_Buffer *srcR, const vImage_Buffer *srcG, const vImage_Buffer *srcB, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImageConvert_ARGB8888toPlanar8(const vImage_Buffer *src, const vImage_Buffer *destA, const vImage_Buffer *destR, const vImage_Buffer *destG, const vImage_Buffer *destB, vImage_Flags flags);
extern vImage_Error vImageConvert_ARGBFFFFtoPlanarF(const vImage_Buffer *src, const vImage_Buffer *destA, const vImage_Buffer *destR, const vImage_Buffer *destG, const vImage_Buffer *destB, vImage_Flags flags);
extern vImage_Error vImageConvert_ChunkyToPlanar8(const void *srcChannels[], const vImage_Buffer *destPlanarBuffers[], unsigned int channelCount, size_t srcStrideBytes, vImagePixelCount srcWidth, vImagePixelCount srcHeight, size_t srcRowBytes, vImage_Flags flags);
extern vImage_Error vImageConvert_PlanarToChunky8(const vImage_Buffer *srcPlanarBuffers[], void *destChannels[], unsigned int channelCount, size_t destStrideBytes, vImagePixelCount destWidth, vImagePixelCount destHeight, size_t destRowBytes, vImage_Flags flags);
extern vImage_Error vImageConvert_ChunkyToPlanarF(const void *srcChannels[], const vImage_Buffer *destPlanarBuffers[], unsigned int channelCount, size_t srcStrideBytes, vImagePixelCount srcWidth, vImagePixelCount srcHeight, size_t srcRowBytes, vImage_Flags flags);
extern vImage_Error vImageConvert_PlanarToChunkyF(const vImage_Buffer *srcPlanarBuffers[], void *destChannels[], unsigned int channelCount, size_t destStrideBytes, vImagePixelCount destWidth, vImagePixelCount destHeight, size_t destRowBytes, vImage_Flags flags);
extern vImage_Error vImageConvert_16SToF(const vImage_Buffer *src, const vImage_Buffer *dest, float offset, float scale, vImage_Flags flags);
extern vImage_Error vImageConvert_16UToF(const vImage_Buffer *src, const vImage_Buffer *dest, float offset, float scale, vImage_Flags flags);
extern vImage_Error vImageConvert_FTo16S(const vImage_Buffer *src, const vImage_Buffer *dest, float offset, float scale, vImage_Flags flags);
extern vImage_Error vImageConvert_FTo16U(const vImage_Buffer *src, const vImage_Buffer *dest, float offset, float scale, vImage_Flags flags);
extern vImage_Error vImageConvert_16UToPlanar8(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_Planar8To16U(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_Planar16FtoPlanarF(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_PlanarFtoPlanar16F(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_ARGB8888toRGB888(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_ARGB1555toARGB8888(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_ARGB8888toARGB1555(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_ARGB8888toRGB565(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_RGB888toARGB8888(const vImage_Buffer *rgbSrc, const vImage_Buffer *aSrc, Pixel_8 alpha, const vImage_Buffer *argbDest, bool premultiply, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_RGB888toPlanar8(const vImage_Buffer *src, const vImage_Buffer *destR, const vImage_Buffer *destG, const vImage_Buffer *destB, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_RGBFFFtoPlanarF(const vImage_Buffer *src, const vImage_Buffer *destR, const vImage_Buffer *destG, const vImage_Buffer *destB, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_RGB565toPlanar8(const vImage_Buffer *src, const vImage_Buffer *destR, const vImage_Buffer *destG, const vImage_Buffer *destB, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_Planar8toRGB888(const vImage_Buffer *srcR, const vImage_Buffer *srcG, const vImage_Buffer *srcB, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_PlanarFtoRGBFFF(const vImage_Buffer *srcR, const vImage_Buffer *srcG, const vImage_Buffer *srcB, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_Planar8toRGB565(const vImage_Buffer *srcR, const vImage_Buffer *srcG, const vImage_Buffer *srcB, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_ARGB1555toPlanar8(const vImage_Buffer *src, const vImage_Buffer *destA, const vImage_Buffer *destR, const vImage_Buffer *destG, const vImage_Buffer *destB, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_Planar8toARGB1555(const vImage_Buffer *srcA, const vImage_Buffer *srcR, const vImage_Buffer *srcG, const vImage_Buffer *srcB, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageConvert_RGB565toARGB8888(Pixel_8 alpha, const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageTableLookUp_ARGB8888(const vImage_Buffer *src, const vImage_Buffer *dest, const Pixel_8 alphaTable[256], const Pixel_8 redTable[256], const Pixel_8 greenTable[256], const Pixel_8 blueTable[256], vImage_Flags flags);
extern vImage_Error vImageTableLookUp_Planar8(const vImage_Buffer *src, const vImage_Buffer *dest, const Pixel_8 table[256], vImage_Flags flags);
extern vImage_Error vImageOverwriteChannels_ARGB8888(const vImage_Buffer *newSrc, const vImage_Buffer *origDest, const vImage_Buffer *dest, uint8_t copyMask, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageOverwriteChannels_ARGBFFFF(const vImage_Buffer *newSrc, const vImage_Buffer *origDest, const vImage_Buffer *dest, uint8_t copyMask, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageOverwriteChannelsWithScalar_ARGB8888(Pixel_8 scalar, const vImage_Buffer *dest, uint8_t copyMask, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageOverwriteChannelsWithScalar_ARGBFFFF(Pixel_F scalar, const vImage_Buffer *dest, uint8_t copyMask, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageOverwriteChannelsWithScalar_Planar8(Pixel_8 scalar, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageOverwriteChannelsWithScalar_PlanarF(Pixel_F scalar, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageOverwriteChannelsWithPixel_ARGB8888(const Pixel_8888 the_pixel, const vImage_Buffer *src, const vImage_Buffer *dest, uint8_t copyMask, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vImage_Error vImageOverwriteChannelsWithPixel_ARGBFFFF(const Pixel_FFFF the_pixel, const vImage_Buffer *src, const vImage_Buffer *dest, uint8_t copyMask, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vImage_Error vImageSelectChannels_ARGB8888(const vImage_Buffer *newSrc, const vImage_Buffer *origDest, const vImage_Buffer *dest, uint8_t copyMask, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vImage_Error vImagePermuteChannels_ARGB8888(const vImage_Buffer *src, const vImage_Buffer *dest, const uint8_t permuteMap[4], vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageSelectChannels_ARGBFFFF(const vImage_Buffer *newSrc, const vImage_Buffer *origDest, const vImage_Buffer *dest, uint8_t copyMask, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vImage_Error vImagePermuteChannels_ARGBFFFF(const vImage_Buffer *src, const vImage_Buffer *dest, const uint8_t permuteMap[4], vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageBufferFill_ARGB8888(const vImage_Buffer *dest, const Pixel_8888 color, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageBufferFill_ARGBFFFF(const vImage_Buffer *dest, const Pixel_FFFF color, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageFlatten_ARGB8888ToRGB888(const vImage_Buffer *argb8888Src, const vImage_Buffer *rgb888dest, Pixel_8888 backgroundColor, bool isImagePremultiplied, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageFlatten_ARGBFFFFToRGBFFF(const vImage_Buffer *argbFFFFSrc, const vImage_Buffer *rgbFFFdest, Pixel_FFFF backgroundColor, bool isImagePremultiplied, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImagePNGDecompressionFilter(const vImage_Buffer *buffer, vImagePixelCount startScanline, vImagePixelCount scanlineCount, uint32_t bitsPerPixel, uint32_t filterType, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Interleave three Planar8 buffers and the constant ALPHA into an XRGB8888 buffer. (10.7 and later) */
extern vImage_Error vImageConvert_Planar8ToXRGB8888(Pixel_8 alpha, const vImage_Buffer *red, const vImage_Buffer *green, const vImage_Buffer *blue, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Interleave three Planar8 buffers and the constant ALPHA into a BGRX8888 buffer. (10.7 and later) */
extern vImage_Error vImageConvert_Planar8ToBGRX8888(const vImage_Buffer *blue, const vImage_Buffer *green, const vImage_Buffer *red, Pixel_8 alpha, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Interleave three PlanarF buffers and the constant ALPHA into an XRGBFFFF buffer. (10.7 and later) */
extern vImage_Error vImageConvert_PlanarFToXRGBFFFF(Pixel_F alpha, const vImage_Buffer *red, const vImage_Buffer *green, const vImage_Buffer *blue, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Interleave three PlanarF buffers and the constant ALPHA into a BGRXFFFF buffer. (10.7 and later) */
extern vImage_Error vImageConvert_PlanarFToBGRXFFFF(const vImage_Buffer *blue, const vImage_Buffer *green, const vImage_Buffer *red, Pixel_F alpha, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Convert three PlanarF buffers (each channel from minFloat to maxFloat) and the constant ALPHA into an XRGB8888 buffer. (10.7 and later) */
extern vImage_Error vImageConvert_PlanarFToXRGB8888(Pixel_8 alpha, const vImage_Buffer *red, const vImage_Buffer *green, const vImage_Buffer *blue, const vImage_Buffer *dest, const Pixel_F maxFloat[3], const Pixel_F minFloat[3], vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Convert three PlanarF buffers (each channel from minFloat to maxFloat) and the constant ALPHA into a BGRX8888 buffer. (10.7 and later) */
extern vImage_Error vImageConvert_PlanarFToBGRX8888(const vImage_Buffer *blue, const vImage_Buffer *green, const vImage_Buffer *red, Pixel_8 alpha, const vImage_Buffer *dest, const Pixel_F maxFloat[3], const Pixel_F minFloat[3], vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Convert three Planar8 buffers (0 to 255 become minFloat to maxFloat) and the constant ALPHA into an XRGBFFFF buffer. (10.7 and later) */
extern vImage_Error vImageConvert_Planar8ToXRGBFFFF(Pixel_F alpha, const vImage_Buffer *red, const vImage_Buffer *green, const vImage_Buffer *blue, const vImage_Buffer *dest, const Pixel_F maxFloat[3], const Pixel_F minFloat[3], vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Convert three Planar8 buffers (0 to 255 become minFloat to maxFloat) and the constant ALPHA into a BGRXFFFF buffer. (10.7 and later) */
extern vImage_Error vImageConvert_Planar8ToBGRXFFFF(const vImage_Buffer *blue, const vImage_Buffer *green, const vImage_Buffer *red, Pixel_F alpha, const vImage_Buffer *dest, const Pixel_F maxFloat[3], const Pixel_F minFloat[3], vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Convert four Planar8 buffers (0 to 255 become minFloat to maxFloat) into an ARGBFFFF buffer. (10.7 and later) */
extern vImage_Error vImageConvert_Planar8ToARGBFFFF(const vImage_Buffer *alpha, const vImage_Buffer *red, const vImage_Buffer *green, const vImage_Buffer *blue, const vImage_Buffer *dest, const Pixel_F maxFloat[4], const Pixel_F minFloat[4], vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Convert four PlanarF buffers (each channel from minFloat to maxFloat) into an ARGB8888 buffer. (10.7 and later) */
extern vImage_Error vImageConvert_PlanarFToARGB8888(const vImage_Buffer *alpha, const vImage_Buffer *red, const vImage_Buffer *green, const vImage_Buffer *blue, const vImage_Buffer *dest, const Pixel_FFFF maxFloat, const Pixel_FFFF minFloat, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

#endif

#ifdef __cplusplus
}
#endif

#endif
