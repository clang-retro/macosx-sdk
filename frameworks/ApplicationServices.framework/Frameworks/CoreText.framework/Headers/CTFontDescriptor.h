/*
 * CTFontDescriptor.h: font descriptors: attributes that select a font.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Text documentation.
 */
#ifndef CTFONTDESCRIPTOR_H_
#define CTFONTDESCRIPTOR_H_

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CTFontTraits.h>

CG_EXTERN_C_BEGIN

typedef const struct __CTFontDescriptor *CTFontDescriptorRef;

CG_EXTERN CFTypeID CTFontDescriptorGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of the font attributes dictionary. */
CG_EXTERN const CFStringRef kCTFontNameAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontDisplayNameAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontFamilyNameAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontStyleNameAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontTraitsAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontVariationAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontSizeAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontMatrixAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontCascadeListAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontCharacterSetAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontLanguagesAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontBaselineAdjustAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontMacintoshEncodingsAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontFeaturesAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontFeatureSettingsAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontFixedAdvanceAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCTFontOrientationAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The orientation of the glyphs. */
enum {
	kCTFontDefaultOrientation = 0,
	kCTFontHorizontalOrientation = 1,
	kCTFontVerticalOrientation = 2
};
typedef uint32_t CTFontOrientation;

CG_EXTERN CTFontDescriptorRef CTFontDescriptorCreateWithNameAndSize(CFStringRef name, CGFloat size) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFontDescriptorRef CTFontDescriptorCreateWithAttributes(CFDictionaryRef attributes) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFontDescriptorRef CTFontDescriptorCreateCopyWithAttributes(CTFontDescriptorRef original, CFDictionaryRef attributes) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFontDescriptorRef CTFontDescriptorCreateCopyWithVariation(CTFontDescriptorRef original, CFNumberRef variationIdentifier, CGFloat variationValue) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFontDescriptorRef CTFontDescriptorCreateCopyWithFeature(CTFontDescriptorRef original, CFNumberRef featureTypeIdentifier, CFNumberRef featureSelectorIdentifier) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFArrayRef CTFontDescriptorCreateMatchingFontDescriptors(CTFontDescriptorRef descriptor, CFSetRef mandatoryAttributes) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CTFontDescriptorRef CTFontDescriptorCreateMatchingFontDescriptor(CTFontDescriptorRef descriptor, CFSetRef mandatoryAttributes) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFDictionaryRef CTFontDescriptorCopyAttributes(CTFontDescriptorRef descriptor) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFTypeRef CTFontDescriptorCopyAttribute(CTFontDescriptorRef descriptor, CFStringRef attribute) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFTypeRef CTFontDescriptorCopyLocalizedAttribute(CTFontDescriptorRef descriptor, CFStringRef attribute, CFStringRef *language) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The attributes of 10.6: the URL of the font file, whether the font is enabled, its format, its registration scope and its priority. */
CG_EXTERN const CFStringRef kCTFontURLAttribute AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CG_EXTERN const CFStringRef kCTFontEnabledAttribute AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CG_EXTERN const CFStringRef kCTFontFormatAttribute AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CG_EXTERN const CFStringRef kCTFontRegistrationScopeAttribute AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
CG_EXTERN const CFStringRef kCTFontPriorityAttribute AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The values of kCTFontFormatAttribute. */
enum {
	kCTFontFormatUnrecognized = 0,
	kCTFontFormatOpenTypePostScript = 1,
	kCTFontFormatOpenTypeTrueType = 2,
	kCTFontFormatTrueType = 3,
	kCTFontFormatPostScript = 4,
	kCTFontFormatBitmap = 5
};
typedef uint32_t CTFontFormat;

/* The values of kCTFontPriorityAttribute. */
enum {
	kCTFontPrioritySystem = 10000,
	kCTFontPriorityNetwork = 20000,
	kCTFontPriorityComputer = 30000,
	kCTFontPriorityUser = 40000,
	kCTFontPriorityDynamic = 50000,
	kCTFontPriorityProcess = 60000
};
typedef uint32_t CTFontPriority;
#endif

CG_EXTERN_C_END

#endif
