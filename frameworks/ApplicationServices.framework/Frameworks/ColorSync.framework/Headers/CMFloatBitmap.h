/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/ColorSync/CMFloatBitmap*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __CMFLOATBITMAP__
#define __CMFLOATBITMAP__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <ColorSync/CMTypes.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct CMFloatBitmap CMFloatBitmap;

typedef UInt32 CMFloatBitmapFlags;

enum {
    kCMFloatBitmapFlagsNone = 0,
    kCMFloatBitmapFlagsAlpha = 1,
    kCMFloatBitmapFlagsAlphaPremul = 2,
    kCMFloatBitmapFlagsRangeClipped = 4,
};

#if __LP64__
#pragma pack(push)
#pragma pack()
#endif
struct CMFloatBitmap {
    unsigned long version;
    float *buffers[16];
    size_t height;
    size_t width;
    ptrdiff_t rowStride;
    ptrdiff_t colStride;
    OSType space;
    CMFloatBitmapFlags flags;
};
#if __LP64__
#pragma pack(pop)
#endif

extern const float kCMIlluminantD50[3] AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const float kCMIlluminantD65[3] AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CMFloatBitmap CMFloatBitmapMakeChunky(float *buffer, size_t height, size_t width, OSType space) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CMError CMConvertXYZFloatBitmap(const CMFloatBitmap *src, const float srcIlluminantXYZ[3], CMFloatBitmap *dst, const float dstIlluminantXYZ[3], CMChromaticAdaptation method, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CMError CMConvertRGBFloatBitmap(const CMFloatBitmap *src, CMFloatBitmap *dst, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CMError CMMatchFloatBitmap(CMWorldRef cw, const CMFloatBitmap *src, CMFloatBitmap *dst) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __CMFLOATBITMAP__ */
