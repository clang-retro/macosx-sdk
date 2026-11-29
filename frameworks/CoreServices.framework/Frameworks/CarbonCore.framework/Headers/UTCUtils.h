/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/UTCUtils*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __UTCUTILS__
#define __UTCUTILS__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/Files.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


enum {
    kUTCDefaultOptions = 0,
};

extern OSStatus ConvertLocalTimeToUTC(UInt32 localSeconds, UInt32 *utcSeconds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ConvertUTCToLocalTime(UInt32 utcSeconds, UInt32 *localSeconds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ConvertUTCToLocalDateTime(const UTCDateTime *utcDateTime, LocalDateTime *localDateTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ConvertLocalToUTCDateTime(const LocalDateTime *localDateTime, UTCDateTime *utcDateTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetUTCDateTime(UTCDateTime *utcDateTime, OptionBits options) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetUTCDateTime(const UTCDateTime *utcDateTime, OptionBits options) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetLocalDateTime(LocalDateTime *localDateTime, OptionBits options) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetLocalDateTime(const LocalDateTime *localDateTime, OptionBits options) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __UTCUTILS__ */
