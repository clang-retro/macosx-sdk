/*
 * CVPixelBuffer.h: the pixel buffers of Core Video.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Video documentation.
 */
#ifndef __COREVIDEO_CVPIXELBUFFER_H__
#define __COREVIDEO_CVPIXELBUFFER_H__

#include <QuartzCore/CVImageBuffer.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The pixel formats. */
enum {
	kCVPixelFormatType_1Monochrome = 0x00000001,
	kCVPixelFormatType_2Indexed = 0x00000002,
	kCVPixelFormatType_4Indexed = 0x00000004,
	kCVPixelFormatType_8Indexed = 0x00000008,
	kCVPixelFormatType_1IndexedGray_WhiteIsZero = 0x00000021,
	kCVPixelFormatType_2IndexedGray_WhiteIsZero = 0x00000022,
	kCVPixelFormatType_4IndexedGray_WhiteIsZero = 0x00000024,
	kCVPixelFormatType_8IndexedGray_WhiteIsZero = 0x00000028,
	kCVPixelFormatType_16BE555 = 0x00000010,
	kCVPixelFormatType_16LE555 = 'L555',
	kCVPixelFormatType_16LE5551 = '5551',
	kCVPixelFormatType_16BE565 = 'B565',
	kCVPixelFormatType_16LE565 = 'L565',
	kCVPixelFormatType_24RGB = 0x00000018,
	kCVPixelFormatType_24BGR = '24BG',
	kCVPixelFormatType_32ARGB = 0x00000020,
	kCVPixelFormatType_32BGRA = 'BGRA',
	kCVPixelFormatType_32ABGR = 'ABGR',
	kCVPixelFormatType_32RGBA = 'RGBA',
	kCVPixelFormatType_64ARGB = 'b64a',
	kCVPixelFormatType_48RGB = 'b48r',
	kCVPixelFormatType_32AlphaGray = 'b32a',
	kCVPixelFormatType_16Gray = 'b16g',
	kCVPixelFormatType_422YpCbCr8 = '2vuy',
	kCVPixelFormatType_4444YpCbCrA8 = 'v408',
	kCVPixelFormatType_4444YpCbCrA8R = 'r408',
	kCVPixelFormatType_444YpCbCr8 = 'v308',
	kCVPixelFormatType_422YpCbCr16 = 'v216',
	kCVPixelFormatType_422YpCbCr10 = 'v210',
	kCVPixelFormatType_444YpCbCr10 = 'v410',
	kCVPixelFormatType_420YpCbCr8Planar = 'y420'
};

/* The attributes of a pixel buffer. */
CV_EXPORT const CFStringRef kCVPixelBufferPixelFormatTypeKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVPixelBufferMemoryAllocatorKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVPixelBufferWidthKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVPixelBufferHeightKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVPixelBufferExtendedPixelsLeftKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVPixelBufferExtendedPixelsTopKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVPixelBufferExtendedPixelsRightKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVPixelBufferExtendedPixelsBottomKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVPixelBufferBytesPerRowAlignmentKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVPixelBufferCGBitmapContextCompatibilityKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVPixelBufferCGImageCompatibilityKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVPixelBufferOpenGLCompatibilityKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CV_EXPORT const CFStringRef kCVPixelBufferQDCompatibilityKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* A buffer of pixels in main memory. */
typedef CVImageBufferRef CVPixelBufferRef;

/* Release the memory of a pixel buffer made with CVPixelBufferCreateWithBytes. */
typedef void (*CVPixelBufferReleaseBytesCallback)(void *releaseRefCon, const void *baseAddress);
/* Release the memory of a pixel buffer made with CVPixelBufferCreateWithPlanarBytes. */
typedef void (*CVPixelBufferReleasePlanarBytesCallback)(void *releaseRefCon, const void *dataPtr,
    size_t dataSize, size_t numberOfPlanes, const void *planeAddresses[]);

/* Return the type of the pixel buffers. */
CV_EXPORT CFTypeID CVPixelBufferGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Add a reference to a pixel buffer. */
CV_EXPORT CVPixelBufferRef CVPixelBufferRetain(CVPixelBufferRef texture) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Remove a reference from a pixel buffer. */
CV_EXPORT void CVPixelBufferRelease(CVPixelBufferRef texture) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Combine an array of attribute dictionaries into one dictionary. */
CV_EXPORT CVReturn CVPixelBufferCreateResolvedAttributesDictionary(CFAllocatorRef allocator,
    CFArrayRef attributes, CFDictionaryRef *resolvedDictionaryOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Make a pixel buffer. */
CV_EXPORT CVReturn CVPixelBufferCreate(CFAllocatorRef allocator, size_t width, size_t height,
    OSType pixelFormatType, CFDictionaryRef pixelBufferAttributes,
    CVPixelBufferRef *pixelBufferOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Make a pixel buffer for memory that the caller supplies. */
CV_EXPORT CVReturn CVPixelBufferCreateWithBytes(CFAllocatorRef allocator, size_t width,
    size_t height, OSType pixelFormatType, void *baseAddress, size_t bytesPerRow,
    CVPixelBufferReleaseBytesCallback releaseCallback, void *releaseRefCon,
    CFDictionaryRef pixelBufferAttributes, CVPixelBufferRef *pixelBufferOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Make a planar pixel buffer for memory that the caller supplies. */
CV_EXPORT CVReturn CVPixelBufferCreateWithPlanarBytes(CFAllocatorRef allocator, size_t width,
    size_t height, OSType pixelFormatType, void *dataPtr, size_t dataSize,
    size_t numberOfPlanes, void *planeBaseAddress[], size_t planeWidth[],
    size_t planeHeight[], size_t planeBytesPerRow[],
    CVPixelBufferReleasePlanarBytesCallback releaseCallback, void *releaseRefCon,
    CFDictionaryRef pixelBufferAttributes, CVPixelBufferRef *pixelBufferOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Lock the base address of a pixel buffer. */
CV_EXPORT CVReturn CVPixelBufferLockBaseAddress(CVPixelBufferRef pixelBuffer,
    CVOptionFlags lockFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Unlock the base address of a pixel buffer. */
CV_EXPORT CVReturn CVPixelBufferUnlockBaseAddress(CVPixelBufferRef pixelBuffer,
    CVOptionFlags unlockFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the width of a pixel buffer, in pixels. */
CV_EXPORT size_t CVPixelBufferGetWidth(CVPixelBufferRef pixelBuffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the height of a pixel buffer, in pixels. */
CV_EXPORT size_t CVPixelBufferGetHeight(CVPixelBufferRef pixelBuffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the pixel format of a pixel buffer. */
CV_EXPORT OSType CVPixelBufferGetPixelFormatType(CVPixelBufferRef pixelBuffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the base address of a locked pixel buffer. */
CV_EXPORT void *CVPixelBufferGetBaseAddress(CVPixelBufferRef pixelBuffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the bytes in each row of a pixel buffer. */
CV_EXPORT size_t CVPixelBufferGetBytesPerRow(CVPixelBufferRef pixelBuffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the size of the data of a pixel buffer. */
CV_EXPORT size_t CVPixelBufferGetDataSize(CVPixelBufferRef pixelBuffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Tell if a pixel buffer is planar. */
CV_EXPORT Boolean CVPixelBufferIsPlanar(CVPixelBufferRef pixelBuffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the number of planes of a pixel buffer. */
CV_EXPORT size_t CVPixelBufferGetPlaneCount(CVPixelBufferRef pixelBuffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the width of a plane, in pixels. */
CV_EXPORT size_t CVPixelBufferGetWidthOfPlane(CVPixelBufferRef pixelBuffer, size_t planeIndex) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the height of a plane, in pixels. */
CV_EXPORT size_t CVPixelBufferGetHeightOfPlane(CVPixelBufferRef pixelBuffer, size_t planeIndex) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the base address of a plane. */
CV_EXPORT void *CVPixelBufferGetBaseAddressOfPlane(CVPixelBufferRef pixelBuffer,
    size_t planeIndex) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the bytes in each row of a plane. */
CV_EXPORT size_t CVPixelBufferGetBytesPerRowOfPlane(CVPixelBufferRef pixelBuffer,
    size_t planeIndex) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the extended pixels on each side of a pixel buffer. */
CV_EXPORT void CVPixelBufferGetExtendedPixels(CVPixelBufferRef pixelBuffer,
    size_t *extraColumnsOnLeft, size_t *extraColumnsOnRight, size_t *extraRowsOnTop,
    size_t *extraRowsOnBottom) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Fill the extended pixels of a pixel buffer. */
CV_EXPORT CVReturn CVPixelBufferFillExtendedPixels(CVPixelBufferRef pixelBuffer) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The alignment of the planes of a planar pixel buffer (10.6 and later). */
CV_EXPORT const CFStringRef kCVPixelBufferPlaneAlignmentKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif
