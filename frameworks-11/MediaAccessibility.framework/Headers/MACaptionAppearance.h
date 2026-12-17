/*
 * MACaptionAppearance.h: the caption and subtitle settings of the user
 * (macOS 10.9 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Media Accessibility documentation.
 */
#ifndef MACaptionAppearance_h
#define MACaptionAppearance_h

#include <CoreFoundation/CoreFoundation.h>
#include <CoreGraphics/CoreGraphics.h>
#include <CoreText/CoreText.h>

#ifdef __cplusplus
#define MA_EXTERN extern "C"
#else
#define MA_EXTERN extern
#endif

MA_EXTERN const CFStringRef kMACaptionAppearanceSettingsChangedNotification;
MA_EXTERN const CFStringRef MAMediaCharacteristicDescribesMusicAndSoundForAccessibility;
MA_EXTERN const CFStringRef MAMediaCharacteristicTranscribesSpokenDialogForAccessibility;

/* The settings domain: the user settings or the system defaults. */
typedef CFIndex MACaptionAppearanceDomain;
enum {
	kMACaptionAppearanceDomainDefault = 0,
	kMACaptionAppearanceDomainUser = 1
};

/* When the captions show. */
typedef CFIndex MACaptionAppearanceDisplayType;
enum {
	kMACaptionAppearanceDisplayTypeForcedOnly = 0,
	kMACaptionAppearanceDisplayTypeAutomatic = 1,
	kMACaptionAppearanceDisplayTypeAlwaysOn = 2
};

/* Whether the content may override a setting. */
typedef CFIndex MACaptionAppearanceBehavior;
enum {
	kMACaptionAppearanceBehaviorUseValue = 0,
	kMACaptionAppearanceBehaviorUseContentIfAvailable = 1
};

/* The font styles. */
typedef CFIndex MACaptionAppearanceFontStyle;
enum {
	kMACaptionAppearanceFontStyleDefault = 0,
	kMACaptionAppearanceFontStyleMonospacedWithSerif = 1,
	kMACaptionAppearanceFontStyleProportionalWithSerif = 2,
	kMACaptionAppearanceFontStyleMonospacedWithoutSerif = 3,
	kMACaptionAppearanceFontStyleProportionalWithoutSerif = 4,
	kMACaptionAppearanceFontStyleCasual = 5,
	kMACaptionAppearanceFontStyleCursive = 6,
	kMACaptionAppearanceFontStyleSmallCapital = 7
};

/* The text edge styles. */
typedef CFIndex MACaptionAppearanceTextEdgeStyle;
enum {
	kMACaptionAppearanceTextEdgeStyleUndefined = 0,
	kMACaptionAppearanceTextEdgeStyleNone = 1,
	kMACaptionAppearanceTextEdgeStyleRaised = 2,
	kMACaptionAppearanceTextEdgeStyleDepressed = 3,
	kMACaptionAppearanceTextEdgeStyleUniform = 4,
	kMACaptionAppearanceTextEdgeStyleDropShadow = 5
};

MA_EXTERN Boolean MACaptionAppearanceAddSelectedLanguage(MACaptionAppearanceDomain domain,
		CFStringRef language);
MA_EXTERN CFArrayRef MACaptionAppearanceCopySelectedLanguages(MACaptionAppearanceDomain domain);
MA_EXTERN MACaptionAppearanceDisplayType MACaptionAppearanceGetDisplayType(MACaptionAppearanceDomain domain);
MA_EXTERN void MACaptionAppearanceSetDisplayType(MACaptionAppearanceDomain domain,
		MACaptionAppearanceDisplayType displayType);
MA_EXTERN CFArrayRef MACaptionAppearanceCopyPreferredCaptioningMediaCharacteristics(
		MACaptionAppearanceDomain domain);
MA_EXTERN CGColorRef MACaptionAppearanceCopyForegroundColor(MACaptionAppearanceDomain domain,
		MACaptionAppearanceBehavior *behavior);
MA_EXTERN CGColorRef MACaptionAppearanceCopyBackgroundColor(MACaptionAppearanceDomain domain,
		MACaptionAppearanceBehavior *behavior);
MA_EXTERN CGColorRef MACaptionAppearanceCopyWindowColor(MACaptionAppearanceDomain domain,
		MACaptionAppearanceBehavior *behavior);
MA_EXTERN CGFloat MACaptionAppearanceGetForegroundOpacity(MACaptionAppearanceDomain domain,
		MACaptionAppearanceBehavior *behavior);
MA_EXTERN CGFloat MACaptionAppearanceGetBackgroundOpacity(MACaptionAppearanceDomain domain,
		MACaptionAppearanceBehavior *behavior);
MA_EXTERN CGFloat MACaptionAppearanceGetWindowOpacity(MACaptionAppearanceDomain domain,
		MACaptionAppearanceBehavior *behavior);
MA_EXTERN CGFloat MACaptionAppearanceGetWindowRoundedCornerRadius(MACaptionAppearanceDomain domain,
		MACaptionAppearanceBehavior *behavior);
MA_EXTERN CTFontDescriptorRef MACaptionAppearanceCopyFontDescriptorForStyle(
		MACaptionAppearanceDomain domain, MACaptionAppearanceBehavior *behavior,
		MACaptionAppearanceFontStyle fontStyle);
MA_EXTERN CGFloat MACaptionAppearanceGetRelativeCharacterSize(MACaptionAppearanceDomain domain,
		MACaptionAppearanceBehavior *behavior);
MA_EXTERN MACaptionAppearanceTextEdgeStyle MACaptionAppearanceGetTextEdgeStyle(
		MACaptionAppearanceDomain domain, MACaptionAppearanceBehavior *behavior);

#endif
