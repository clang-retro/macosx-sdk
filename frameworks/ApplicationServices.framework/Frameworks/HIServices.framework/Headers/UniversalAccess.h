/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIServices/UniversalAccess*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __UNIVERSALACCESS__
#define __UNIVERSALACCESS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <ApplicationServices/ApplicationServices.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef UInt32 UAZoomChangeFocusType;

enum {
    kUAZoomFocusTypeOther = 0,
    kUAZoomFocusTypeInsertionPoint = 1,
};

extern Boolean UAZoomEnabled(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus UAZoomChangeFocus(const CGRect *inRect, const CGRect *inHighlightRect, UAZoomChangeFocusType inType) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __UNIVERSALACCESS__ */
