/*
 * CGImageDestination.h: image destinations: write images to data, a data consumer or a URL (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Image I/O documentation.
 */
#ifndef CGIMAGEDESTINATION_H_
#define CGIMAGEDESTINATION_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <ImageIO/CGImageSource.h>
#include <ImageIO/CGImageMetadata.h>

CG_EXTERN_C_BEGIN

typedef struct CGImageDestination *CGImageDestinationRef;

/* The keys of the properties dictionary. */
CG_EXTERN const CFStringRef kCGImageDestinationLossyCompressionQuality AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN const CFStringRef kCGImageDestinationBackgroundColor AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

CG_EXTERN CFTypeID CGImageDestinationGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CFArrayRef CGImageDestinationCopyTypeIdentifiers(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGImageDestinationRef CGImageDestinationCreateWithDataConsumer(CGDataConsumerRef consumer, CFStringRef type, size_t count, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGImageDestinationRef CGImageDestinationCreateWithData(CFMutableDataRef data, CFStringRef type, size_t count, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN CGImageDestinationRef CGImageDestinationCreateWithURL(CFURLRef url, CFStringRef type, size_t count, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGImageDestinationSetProperties(CGImageDestinationRef idst, CFDictionaryRef properties) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGImageDestinationAddImage(CGImageDestinationRef idst, CGImageRef image, CFDictionaryRef properties) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN void CGImageDestinationAddImageFromSource(CGImageDestinationRef idst, CGImageSourceRef isrc, size_t index, CFDictionaryRef properties) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN bool CGImageDestinationFinalize(CGImageDestinationRef idst) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* Write IMAGE with the XMP METADATA. */
CG_EXTERN void CGImageDestinationAddImageAndMetadata(CGImageDestinationRef idst, CGImageRef image, CGImageMetadataRef metadata, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* The keys of the options of CGImageDestinationCopyImageSource. */
CG_EXTERN const CFStringRef kCGImageDestinationMetadata AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageDestinationMergeMetadata AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageMetadataShouldExcludeXMP AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageDestinationDateTime AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGImageDestinationOrientation AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* Copy the image of ISRC to IDST with new metadata, and do not decode it. */
CG_EXTERN bool CGImageDestinationCopyImageSource(CGImageDestinationRef idst, CGImageSourceRef isrc, CFDictionaryRef options, CFErrorRef *err) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
#endif

CG_EXTERN_C_END

#endif
