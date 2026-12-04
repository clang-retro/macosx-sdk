/*
 * Alpha.h: alpha compositing, premultiplication and clipping to alpha.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published vImage documentation.
 */
#ifndef __VIMAGE_ALPHA__
#define __VIMAGE_ALPHA__

#include <vImage/vImage_Types.h>

#ifdef __cplusplus
extern "C" {
#endif

extern vImage_Error vImageAlphaBlend_Planar8(const vImage_Buffer *srcTop, const vImage_Buffer *srcTopAlpha, const vImage_Buffer *srcBottom, const vImage_Buffer *srcBottomAlpha, const vImage_Buffer *alpha, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImageAlphaBlend_PlanarF(const vImage_Buffer *srcTop, const vImage_Buffer *srcTopAlpha, const vImage_Buffer *srcBottom, const vImage_Buffer *srcBottomAlpha, const vImage_Buffer *alpha, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImageAlphaBlend_ARGB8888(const vImage_Buffer *srcTop, const vImage_Buffer *srcBottom, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImageAlphaBlend_ARGBFFFF(const vImage_Buffer *srcTop, const vImage_Buffer *srcBottom, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImagePremultipliedAlphaBlend_Planar8(const vImage_Buffer *srcTop, const vImage_Buffer *srcTopAlpha, const vImage_Buffer *srcBottom, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImagePremultipliedAlphaBlend_PlanarF(const vImage_Buffer *srcTop, const vImage_Buffer *srcTopAlpha, const vImage_Buffer *srcBottom, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImagePremultipliedAlphaBlend_ARGB8888(const vImage_Buffer *srcTop, const vImage_Buffer *srcBottom, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImagePremultipliedAlphaBlend_ARGBFFFF(const vImage_Buffer *srcTop, const vImage_Buffer *srcBottom, const vImage_Buffer *dest, vImage_Flags flags);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Blend two premultiplied BGRA images (10.7 and later). */
extern vImage_Error vImagePremultipliedAlphaBlend_BGRA8888(const vImage_Buffer *srcTop, const vImage_Buffer *srcBottom, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern vImage_Error vImagePremultipliedAlphaBlend_BGRAFFFF(const vImage_Buffer *srcTop, const vImage_Buffer *srcBottom, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
extern vImage_Error vImageAlphaBlend_NonpremultipliedToPremultiplied_Planar8(const vImage_Buffer *srcTop, const vImage_Buffer *srcTopAlpha, const vImage_Buffer *srcBottom, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageAlphaBlend_NonpremultipliedToPremultiplied_PlanarF(const vImage_Buffer *srcTop, const vImage_Buffer *srcTopAlpha, const vImage_Buffer *srcBottom, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageAlphaBlend_NonpremultipliedToPremultiplied_ARGB8888(const vImage_Buffer *srcTop, const vImage_Buffer *srcBottom, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageAlphaBlend_NonpremultipliedToPremultiplied_ARGBFFFF(const vImage_Buffer *srcTop, const vImage_Buffer *srcBottom, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImagePremultipliedConstAlphaBlend_Planar8(const vImage_Buffer *srcTop, Pixel_8 constAlpha, const vImage_Buffer *srcTopAlpha, const vImage_Buffer *srcBottom, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImagePremultipliedConstAlphaBlend_PlanarF(const vImage_Buffer *srcTop, Pixel_F constAlpha, const vImage_Buffer *srcTopAlpha, const vImage_Buffer *srcBottom, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImagePremultipliedConstAlphaBlend_ARGB8888(const vImage_Buffer *srcTop, Pixel_8 constAlpha, const vImage_Buffer *srcBottom, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImagePremultipliedConstAlphaBlend_ARGBFFFF(const vImage_Buffer *srcTop, Pixel_F constAlpha, const vImage_Buffer *srcBottom, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImagePremultiplyData_Planar8(const vImage_Buffer *src, const vImage_Buffer *alpha, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImagePremultiplyData_PlanarF(const vImage_Buffer *src, const vImage_Buffer *alpha, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImagePremultiplyData_ARGB8888(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImagePremultiplyData_ARGBFFFF(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImagePremultiplyData_RGBA8888(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImagePremultiplyData_RGBAFFFF(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageUnpremultiplyData_Planar8(const vImage_Buffer *src, const vImage_Buffer *alpha, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImageUnpremultiplyData_PlanarF(const vImage_Buffer *src, const vImage_Buffer *alpha, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImageUnpremultiplyData_ARGB8888(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImageUnpremultiplyData_ARGBFFFF(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags);
extern vImage_Error vImageUnpremultiplyData_RGBA8888(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageUnpremultiplyData_RGBAFFFF(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageClipToAlpha_Planar8(const vImage_Buffer *src, const vImage_Buffer *alpha, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageClipToAlpha_PlanarF(const vImage_Buffer *src, const vImage_Buffer *alpha, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageClipToAlpha_ARGB8888(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern vImage_Error vImageClipToAlpha_ARGBFFFF(const vImage_Buffer *src, const vImage_Buffer *dest, vImage_Flags flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
