/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/HIImageViews*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __HIIMAGEVIEWS__
#define __HIIMAGEVIEWS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/HIView.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef UInt32 HIImageViewAutoTransformOptions;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIImageViewSetAutoTransform(HIViewRef inView, HIImageViewAutoTransformOptions inOptions) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern HIImageViewAutoTransformOptions HIImageViewGetAutoTransform(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __HIIMAGEVIEWS__ */
