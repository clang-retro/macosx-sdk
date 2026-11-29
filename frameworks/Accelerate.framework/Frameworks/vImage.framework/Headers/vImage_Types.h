/*
 * vImage_Types.h: the types, error codes and flags of vImage.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published vImage documentation.
 */
#ifndef __VIMAGE_TYPES__
#define __VIMAGE_TYPES__

#include <AvailabilityMacros.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The pixel types. */
typedef unsigned char Pixel_8;
typedef float Pixel_F;
typedef unsigned char Pixel_8888[4];
typedef float Pixel_FFFF[4];

/* A count of pixels, an error code and a set of flags. */
typedef unsigned long vImagePixelCount;
typedef long vImage_Error;
typedef uint32_t vImage_Flags;

/* An image: the first pixel, the size in pixels and the bytes in a row. */
typedef struct vImage_Buffer {
	void *data;
	vImagePixelCount height;
	vImagePixelCount width;
	size_t rowBytes;
} vImage_Buffer;

/* An affine transform: x' = a*x + c*y + tx, y' = b*x + d*y + ty. */
typedef struct vImage_AffineTransform {
	float a, b, c, d;
	float tx, ty;
} vImage_AffineTransform;

/* The opaque objects of the resampling and gamma functions. */
typedef void *ResamplingFilter;
typedef void *GammaFunction;

/* The error codes. */
enum {
	kvImageNoError = 0,
	kvImageRoiLargerThanInputBuffer = -21766,
	kvImageInvalidKernelSize = -21767,
	kvImageInvalidEdgeStyle = -21768,
	kvImageInvalidOffset_X = -21769,
	kvImageInvalidOffset_Y = -21770,
	kvImageMemoryAllocationError = -21771,
	kvImageNullPointerArgument = -21772,
	kvImageInvalidParameter = -21773,
	kvImageBufferSizeMismatch = -21774,
	kvImageUnknownFlagsBit = -21775
};

/* The flags. */
enum {
	kvImageNoFlags = 0,
	kvImageLeaveAlphaUnchanged = 1,
	kvImageCopyInPlace = 2,
	kvImageBackgroundColorFill = 4,
	kvImageEdgeExtend = 8,
	kvImageDoNotTile = 16,
	kvImageHighQualityResampling = 32,
	kvImageTruncateKernel = 64,
	kvImageGetTempBufferSize = 128
};

#ifdef __cplusplus
}
#endif

#endif
