/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/DateTimeUtils*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __DATETIMEUTILS__
#define __DATETIMEUTILS__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/Files.h>
#include <CarbonCore/IntlResources.h>
#include <CoreFoundation/CFDate.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern void DateString(long dateTime, DateForm longFlag, Str255 result, Handle intlHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TimeString(long dateTime, Boolean wantSeconds, Str255 result, Handle intlHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LongDateString(const LongDateTime *dateTime, DateForm longFlag, Str255 result, Handle intlHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LongTimeString(const LongDateTime *dateTime, Boolean wantSeconds, Str255 result, Handle intlHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UCConvertSecondsToCFAbsoluteTime(UInt32 iSeconds, CFAbsoluteTime *oCFTime) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus UCConvertLongDateTimeToCFAbsoluteTime(LongDateTime iLongTime, CFAbsoluteTime *oCFTime) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus UCConvertUTCDateTimeToCFAbsoluteTime(const UTCDateTime *iUTCDate, CFAbsoluteTime *oCFTime) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus UCConvertCFAbsoluteTimeToSeconds(CFAbsoluteTime iCFTime, UInt32 *oSeconds) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus UCConvertCFAbsoluteTimeToLongDateTime(CFAbsoluteTime iCFTime, LongDateTime *oLongDate) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus UCConvertCFAbsoluteTimeToUTCDateTime(CFAbsoluteTime iCFTime, UTCDateTime *oUTCDate) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __DATETIMEUTILS__ */
