/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/HISlider*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __HISLIDER__
#define __HISLIDER__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/ControlDefinitions.h>
#include <HIToolbox/HIView.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern ControlSliderOrientation HISliderGetThumbOrientation(HIViewRef inSlider) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HISliderSetThumbOrientation(HIViewRef inSlider, ControlSliderOrientation inOrientation) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern ItemCount HISliderGetTickMarkCount(HIViewRef inSlider) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HISliderSetTickMarkCount(HIViewRef inSlider, ItemCount inNumTicks) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __HISLIDER__ */
