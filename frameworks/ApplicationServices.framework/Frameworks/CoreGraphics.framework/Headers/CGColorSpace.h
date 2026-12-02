/*
 * CGColorSpace.h: color spaces.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGCOLORSPACE_H_
#define CGCOLORSPACE_H_

#include <CoreGraphics/CGBase.h>
#include <CoreGraphics/CGDataProvider.h>

CG_EXTERN_C_BEGIN

typedef struct CGColorSpace *CGColorSpaceRef;

/* How colors are mapped from one color space to another. */
enum CGColorRenderingIntent {
	kCGRenderingIntentDefault,
	kCGRenderingIntentAbsoluteColorimetric,
	kCGRenderingIntentRelativeColorimetric,
	kCGRenderingIntentPerceptual,
	kCGRenderingIntentSaturation
};
typedef enum CGColorRenderingIntent CGColorRenderingIntent;

/* The models of color spaces (10.4 and later). */
enum CGColorSpaceModel {
	kCGColorSpaceModelUnknown = -1,
	kCGColorSpaceModelMonochrome,
	kCGColorSpaceModelRGB,
	kCGColorSpaceModelCMYK,
	kCGColorSpaceModelLab,
	kCGColorSpaceModelDeviceN,
	kCGColorSpaceModelIndexed,
	kCGColorSpaceModelPattern
};
typedef enum CGColorSpaceModel CGColorSpaceModel;

/* The names of the generic color spaces, for CGColorSpaceCreateWithName. */
CG_EXTERN const CFStringRef kCGColorSpaceGenericGray AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN const CFStringRef kCGColorSpaceGenericRGB AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN const CFStringRef kCGColorSpaceGenericCMYK AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
CG_EXTERN const CFStringRef kCGColorSpaceGenericRGBLinear AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCGColorSpaceAdobeRGB1998 AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCGColorSpaceSRGB AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN CGColorSpaceRef CGColorSpaceCreateDeviceGray(void);
CG_EXTERN CGColorSpaceRef CGColorSpaceCreateDeviceRGB(void);
CG_EXTERN CGColorSpaceRef CGColorSpaceCreateDeviceCMYK(void);
CG_EXTERN CGColorSpaceRef CGColorSpaceCreateCalibratedGray(const float whitePoint[3], const float blackPoint[3], float gamma);
CG_EXTERN CGColorSpaceRef CGColorSpaceCreateCalibratedRGB(const float whitePoint[3], const float blackPoint[3], const float gamma[3], const float matrix[9]);
CG_EXTERN CGColorSpaceRef CGColorSpaceCreateLab(const float whitePoint[3], const float blackPoint[3], const float range[4]);
CG_EXTERN CGColorSpaceRef CGColorSpaceCreateICCBased(size_t nComponents, const float *range, CGDataProviderRef profile, CGColorSpaceRef alternate);
CG_EXTERN CGColorSpaceRef CGColorSpaceCreateIndexed(CGColorSpaceRef baseSpace, size_t lastIndex, const unsigned char *colorTable);
CG_EXTERN CGColorSpaceRef CGColorSpaceCreatePattern(CGColorSpaceRef baseSpace);
CG_EXTERN CGColorSpaceRef CGColorSpaceCreateWithPlatformColorSpace(void *platformColorSpaceReference);
CG_EXTERN CGColorSpaceRef CGColorSpaceCreateWithName(CFStringRef name) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGColorSpaceRef CGColorSpaceCreateWithICCProfile(CFDataRef data) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGColorSpaceRef CGColorSpaceRetain(CGColorSpaceRef cs);
CG_EXTERN void CGColorSpaceRelease(CGColorSpaceRef cs);
CG_EXTERN CFTypeID CGColorSpaceGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN size_t CGColorSpaceGetNumberOfComponents(CGColorSpaceRef cs);
CG_EXTERN CGColorSpaceModel CGColorSpaceGetModel(CGColorSpaceRef space) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGColorSpaceRef CGColorSpaceGetBaseColorSpace(CGColorSpaceRef space) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN size_t CGColorSpaceGetColorTableCount(CGColorSpaceRef space) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN void CGColorSpaceGetColorTable(CGColorSpaceRef space, uint8_t *table) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFDataRef CGColorSpaceCopyICCProfile(CGColorSpaceRef space) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The name of the generic gray color space with a gamma of 2.2. */
CG_EXTERN const CFStringRef kCGColorSpaceGenericGrayGamma2_2 AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* Return the name of the color space SPACE, or NULL when it has no name. */
CG_EXTERN CFStringRef CGColorSpaceCopyName(CGColorSpaceRef space) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

CG_EXTERN_C_END

#endif
