/*
 * CGDisplayFade.h: fade the displays (10.2 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz Display Services and Quartz Event Services documentation.
 */
#ifndef CGDISPLAYFADE_H_
#define CGDISPLAYFADE_H_

#include <CoreGraphics/CGDisplayConfiguration.h>

CG_EXTERN_C_BEGIN

typedef float CGDisplayFadeInterval;
typedef float CGDisplayBlendFraction;
typedef float CGDisplayReservationInterval;
typedef uint32_t CGDisplayFadeReservationToken;

#define kCGDisplayBlendNormal (0.0)
#define kCGDisplayBlendSolidColor (1.0)
#define kCGMaxDisplayReservationInterval (15.0)
#define kCGDisplayFadeReservationInvalidToken (0)

CG_EXTERN CGError CGConfigureDisplayFadeEffect(CGDisplayConfigRef configRef, CGDisplayFadeInterval fadeOutSeconds, CGDisplayFadeInterval fadeInSeconds, float fadeRed, float fadeGreen, float fadeBlue) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGError CGAcquireDisplayFadeReservation(CGDisplayReservationInterval seconds, CGDisplayFadeReservationToken *pNewToken) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGError CGReleaseDisplayFadeReservation(CGDisplayFadeReservationToken myToken) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGError CGDisplayFade(CGDisplayFadeReservationToken myToken, CGDisplayFadeInterval seconds, CGDisplayBlendFraction startBlend, CGDisplayBlendFraction endBlend, float redBlend, float greenBlend, float blueBlend, boolean_t synchronous) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN boolean_t CGDisplayFadeOperationInProgress(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

CG_EXTERN_C_END

#endif
