/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/HITextViews*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __HITEXTVIEWS__
#define __HITEXTVIEWS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern const CFStringRef kHITextViewClassID AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __HITEXTVIEWS__ */
