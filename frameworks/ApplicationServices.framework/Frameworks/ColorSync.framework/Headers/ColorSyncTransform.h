/*
 * ColorSyncTransform.h: color transforms between profiles. Mac OS X 10.6 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * ColorSync Manager documentation.
 */
#ifndef COLORSYNC_COLORSYNCTRANSFORM_H_
#define COLORSYNC_COLORSYNCTRANSFORM_H_

#include <CoreFoundation/CoreFoundation.h>
#include <AvailabilityMacros.h>
#include <stdint.h>
#include <stdbool.h>
#include <ColorSync/ColorSyncProfile.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* A ColorSync transform. */
typedef struct ColorSyncTransform *ColorSyncTransformRef;

/* The depths of the data of ColorSyncTransformConvert. */
enum ColorSyncDataDepth {
	kColorSync1BitGamut = 1,
	kColorSync8BitInteger = 2,
	kColorSync16BitInteger = 3,
	kColorSync16BitFloat = 4,
	kColorSync32BitInteger = 5,
	kColorSync32BitNamedColorIndex = 6,
	kColorSync32BitFloat = 7
};
typedef enum ColorSyncDataDepth ColorSyncDataDepth;

/* The alpha information of the data of ColorSyncTransformConvert. */
enum ColorSyncAlphaInfo {
	kColorSyncAlphaNone = 0,
	kColorSyncAlphaPremultipliedLast = 1,
	kColorSyncAlphaPremultipliedFirst = 2,
	kColorSyncAlphaLast = 3,
	kColorSyncAlphaFirst = 4,
	kColorSyncAlphaNoneSkipLast = 5,
	kColorSyncAlphaNoneSkipFirst = 6
};
typedef enum ColorSyncAlphaInfo ColorSyncAlphaInfo;

/* The layout of the data of ColorSyncTransformConvert: the alpha information and the byte order. */
enum {
	kColorSyncAlphaInfoMask = 0x1F,
	kColorSyncByteOrderMask = 0x7000,
	kColorSyncByteOrderDefault = 0 << 12,
	kColorSyncByteOrder16Little = 1 << 12,
	kColorSyncByteOrder32Little = 2 << 12,
	kColorSyncByteOrder16Big = 3 << 12,
	kColorSyncByteOrder32Big = 4 << 12
};
typedef uint32_t ColorSyncDataLayout;

/* The keys of a profile sequence entry, and the rendering intents. */
extern CFStringRef kColorSyncProfile AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncRenderingIntent AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncRenderingIntentPerceptual AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncRenderingIntentRelative AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncRenderingIntentSaturation AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncRenderingIntentAbsolute AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncRenderingIntentUseProfileHeader AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The kinds of transform tag, and the options of a transform. */
extern CFStringRef kColorSyncTransformTag AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncTransformDeviceToPCS AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncTransformPCSToPCS AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncTransformPCSToDevice AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncTransformDeviceToDevice AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncTransformGamutCheck AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncBlackPointCompensation AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncPreferredCMM AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The conversion quality and the thread count options. */
extern CFStringRef kColorSyncConvertQuality AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncBestQuality AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncNormalQuality AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncDraftQuality AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncConvertThreadCount AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The properties of a transform. */
extern CFStringRef kColorSyncTransformCreator AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncTransformSrcSpace AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncTransformDstSpace AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncTransformFullConversionData AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncTransformSimplifiedConversionData AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncTransformParametricConversionData AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The keys of the conversion data of a transform. (kColorSyncTranformInfo has this spelling in the interface.) */
extern CFStringRef kColorSyncConversionMatrix AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncConversionParamCurve0 AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncConversionParamCurve1 AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncConversionParamCurve2 AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncConversionParamCurve3 AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncConversionParamCurve4 AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncConversion1DLut AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncConversionGridPoints AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncConversionChannelID AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncConversion3DLut AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncConversionOutChan AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncConversionInpChan AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncConversionBPC AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern CFStringRef kColorSyncTranformInfo AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return the Core Foundation type identifier of ColorSyncTransformRef. */
CFTypeID ColorSyncTransformGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Make a transform from the profile sequence PROFILESEQUENCE (dictionaries with the keys above). */
ColorSyncTransformRef ColorSyncTransformCreate(CFArrayRef profileSequence, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return the property KEY of TRANSFORM. */
CFTypeRef ColorSyncTransformCopyProperty(ColorSyncTransformRef transform, CFTypeRef key, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Set the property KEY of TRANSFORM to PROPERTY. */
void ColorSyncTransformSetProperty(ColorSyncTransformRef transform, CFTypeRef key, CFTypeRef property) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Convert WIDTH x HEIGHT pixels from SRC to DST with TRANSFORM. Return true on success. */
bool ColorSyncTransformConvert(ColorSyncTransformRef transform, size_t width, size_t height, void *dst, ColorSyncDataDepth dstDepth, ColorSyncDataLayout dstLayout, size_t dstBytesPerRow, const void *src, ColorSyncDataDepth srcDepth, ColorSyncDataLayout srcLayout, size_t srcBytesPerRow, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

#endif

#ifdef __cplusplus
}
#endif

#endif
