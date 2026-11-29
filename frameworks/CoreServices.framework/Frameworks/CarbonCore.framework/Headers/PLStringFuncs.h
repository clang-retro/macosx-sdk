/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/PLStringFuncs*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __PLSTRINGFUNCS__
#define __PLSTRINGFUNCS__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern short PLstrcmp(ConstStr255Param str1, ConstStr255Param str2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short PLstrncmp(ConstStr255Param str1, ConstStr255Param str2, short num) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern StringPtr PLstrcpy(StringPtr str1, ConstStr255Param str2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern StringPtr PLstrncpy(StringPtr str1, ConstStr255Param str2, short num) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern StringPtr PLstrcat(StringPtr str1, ConstStr255Param str2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern StringPtr PLstrncat(StringPtr str1, ConstStr255Param str2, short num) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr PLstrchr(ConstStr255Param str1, short ch1) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr PLstrrchr(ConstStr255Param str1, short ch1) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr PLstrpbrk(ConstStr255Param str1, ConstStr255Param str2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short PLstrspn(ConstStr255Param str1, ConstStr255Param str2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr PLstrstr(ConstStr255Param str1, ConstStr255Param str2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short PLstrlen(ConstStr255Param str) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short PLpos(ConstStr255Param str1, ConstStr255Param str2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __PLSTRINGFUNCS__ */
