/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QD/ATSUnicodeDirectAccess*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __ATSUNICODEDIRECTACCESS__
#define __ATSUNICODEDIRECTACCESS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <ATS/ATSLayoutTypes.h>
#include <QD/ATSUnicodeTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern OSStatus ATSUDirectGetLayoutDataArrayPtrFromLineRef(ATSULineRef iLineRef, ATSUDirectDataSelector iDataSelector, Boolean iCreate, void *oLayoutDataArrayPtr[], ItemCount *oLayoutDataCount) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus ATSUDirectGetLayoutDataArrayPtrFromTextLayout(ATSUTextLayout iTextLayout, UniCharArrayOffset iLineOffset, ATSUDirectDataSelector iDataSelector, void *oLayoutDataArrayPtr[], ItemCount *oLayoutDataCount) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus ATSUDirectReleaseLayoutDataArrayPtr(ATSULineRef iLineRef, ATSUDirectDataSelector iDataSelector, void *iLayoutDataArrayPtr[]) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus ATSUDirectAddStyleSettingRef(ATSULineRef iLineRef, ATSUStyleSettingRef iStyleSettingRef, UInt16 *oStyleIndex) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __ATSUNICODEDIRECTACCESS__ */
