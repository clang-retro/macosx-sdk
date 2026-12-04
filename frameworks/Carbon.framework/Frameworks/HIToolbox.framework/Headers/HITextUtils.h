/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/HITextUtils*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __HITEXTUTILS__
#define __HITEXTUTILS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern OSStatus GetTextAndEncodingFromCFString(CFStringRef inString, BytePtr outText, ByteCount inTextMaxLength, ByteCount *outTextLength, TextEncoding *outEncoding) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __HITEXTUTILS__ */
