/*
 * CGImageSource.h: image sources: read images from data, a data provider or a URL (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Image I/O documentation.
 */
#ifndef CGIMAGESOURCE_H_
#define CGIMAGESOURCE_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>

#include <ImageIO/CGImageMetadata.h>

CG_EXTERN_C_BEGIN

typedef struct CGImageSource *CGImageSourceRef;

/* The status of an image source. */
enum CGImageSourceStatus {
	kCGImageStatusUnexpectedEOF = -5,
	kCGImageStatusInvalidData = -4,
	kCGImageStatusUnknownType = -3,
	kCGImageStatusReadingHeader = -2,
	kCGImageStatusIncomplete = -1,
	kCGImageStatusComplete = 0
};
typedef enum CGImageSourceStatus CGImageSourceStatus;

/* The keys of the options dictionary. */
CG_EXTERN const CFStringRef kCGImageSourceTypeIdentifierHint AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN const CFStringRef kCGImageSourceShouldCache AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN const CFStringRef kCGImageSourceShouldAllowFloat AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN const CFStringRef kCGImageSourceCreateThumbnailFromImageIfAbsent AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN const CFStringRef kCGImageSourceCreateThumbnailFromImageAlways AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN const CFStringRef kCGImageSourceThumbnailMaxPixelSize AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN const CFStringRef kCGImageSourceCreateThumbnailWithTransform AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

CG_EXTERN CFTypeID CGImageSourceGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CFArrayRef CGImageSourceCopyTypeIdentifiers(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGImageSourceRef CGImageSourceCreateWithDataProvider(CGDataProviderRef provider, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGImageSourceRef CGImageSourceCreateWithData(CFDataRef data, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGImageSourceRef CGImageSourceCreateWithURL(CFURLRef url, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CFStringRef CGImageSourceGetType(CGImageSourceRef isrc) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN size_t CGImageSourceGetCount(CGImageSourceRef isrc) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CFDictionaryRef CGImageSourceCopyProperties(CGImageSourceRef isrc, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CFDictionaryRef CGImageSourceCopyPropertiesAtIndex(CGImageSourceRef isrc, size_t index, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGImageRef CGImageSourceCreateImageAtIndex(CGImageSourceRef isrc, size_t index, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGImageRef CGImageSourceCreateThumbnailAtIndex(CGImageSourceRef isrc, size_t index, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGImageSourceRef CGImageSourceCreateIncremental(CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGImageSourceUpdateData(CGImageSourceRef isrc, CFDataRef data, bool final) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGImageSourceUpdateDataProvider(CGImageSourceRef isrc, CGDataProviderRef provider, bool final) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGImageSourceStatus CGImageSourceGetStatus(CGImageSourceRef isrc) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGImageSourceStatus CGImageSourceGetStatusAtIndex(CGImageSourceRef isrc, size_t index) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* Return the XMP metadata of the image at INDEX. */
CG_EXTERN CGImageMetadataRef CGImageSourceCopyMetadataAtIndex(CGImageSourceRef isrc, size_t index, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
#endif

CG_EXTERN_C_END

#endif
