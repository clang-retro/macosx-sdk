/*
 * ColorSyncTransform.h: color transforms between profiles. Mac OS X 10.7 and later.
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

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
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
extern const CFStringRef kColorSyncProfile AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncRenderingIntent AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncRenderingIntentPerceptual AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncRenderingIntentRelative AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncRenderingIntentSaturation AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncRenderingIntentAbsolute AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncRenderingIntentUseProfileHeader AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The kinds of transform tag, and the options of a transform. */
extern const CFStringRef kColorSyncTransformTag AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncTransformDeviceToPCS AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncTransformPCSToPCS AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncTransformPCSToDevice AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncTransformDeviceToDevice AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncTransformGamutCheck AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncBlackPointCompensation AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncPreferredCMM AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The conversion quality and the thread count options. */
extern const CFStringRef kColorSyncConvertQuality AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncBestQuality AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncNormalQuality AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncDraftQuality AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncConvertThreadCount AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The properties of a transform. */
extern const CFStringRef kColorSyncTransformCreator AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncTransformSrcSpace AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncTransformDstSpace AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncTransformFullConversionData AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncTransformSimplifiedConversionData AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncTransformParametricConversionData AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The keys of the conversion data of a transform. (kColorSyncTranformInfo has this spelling in the interface.) */
extern const CFStringRef kColorSyncConversionMatrix AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncConversionParamCurve0 AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncConversionParamCurve1 AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncConversionParamCurve2 AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncConversionParamCurve3 AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncConversionParamCurve4 AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncConversion1DLut AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncConversionGridPoints AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncConversionChannelID AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncConversion3DLut AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncConversionOutChan AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncConversionInpChan AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncConversionBPC AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kColorSyncTranformInfo AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the Core Foundation type identifier of ColorSyncTransformRef. */
CFTypeID ColorSyncTransformGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Make a transform from the profile sequence PROFILESEQUENCE (dictionaries with the keys above). */
ColorSyncTransformRef ColorSyncTransformCreate(CFArrayRef profileSequence, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the property KEY of TRANSFORM. */
CFTypeRef ColorSyncTransformCopyProperty(ColorSyncTransformRef transform, CFTypeRef key, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Set the property KEY of TRANSFORM to PROPERTY. */
void ColorSyncTransformSetProperty(ColorSyncTransformRef transform, CFTypeRef key, CFTypeRef property) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Convert WIDTH x HEIGHT pixels from SRC to DST with TRANSFORM. Return true on success. */
bool ColorSyncTransformConvert(ColorSyncTransformRef transform, size_t width, size_t height, void *dst, ColorSyncDataDepth dstDepth, ColorSyncDataLayout dstLayout, size_t dstBytesPerRow, const void *src, ColorSyncDataDepth srcDepth, ColorSyncDataLayout srcLayout, size_t srcBytesPerRow, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

#endif

#ifdef __cplusplus
}
#endif

#endif
