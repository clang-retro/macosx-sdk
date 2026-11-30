/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/LaunchServices/LSQuarantine*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __LSQUARANTINE__
#define __LSQUARANTINE__

#if defined(__has_include) && __has_include(<CarbonCore/CarbonCore.h>)
#include <CarbonCore/CarbonCore.h>
#else
#include <CoreServices/CoreServices.h>
#endif
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern const CFStringRef kLSQuarantineAgentNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSQuarantineAgentBundleIdentifierKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSQuarantineTimeStampKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSQuarantineTypeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSQuarantineTypeWebDownload AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSQuarantineTypeOtherDownload AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSQuarantineTypeEmailAttachment AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSQuarantineTypeInstantMessageAttachment AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSQuarantineTypeCalendarEventAttachment AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSQuarantineTypeOtherAttachment AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSQuarantineOriginURLKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kLSQuarantineDataURLKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __LSQUARANTINE__ */
