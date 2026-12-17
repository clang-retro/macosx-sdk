/*
 * MAAudibleMedia.h: the audio description settings of the user (macOS
 * 10.10 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Media Accessibility documentation.
 */
#ifndef MAAudibleMedia_h
#define MAAudibleMedia_h

#include <MediaAccessibility/MACaptionAppearance.h>

MA_EXTERN const CFStringRef kMAAudibleMediaSettingsChangedNotification;
MA_EXTERN const CFStringRef MAMediaCharacteristicDescribesVideoForAccessibility;

MA_EXTERN CFArrayRef MAAudibleMediaCopyPreferredCharacteristics(void);

#endif
