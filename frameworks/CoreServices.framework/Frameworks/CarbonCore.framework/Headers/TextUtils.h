/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/TextUtils*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __TEXTUTILS__
#define __TEXTUTILS__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern void numtostring(SInt32 l, char *s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 relstring(const char *s1, const char *s2, Boolean casesig, Boolean diacsig) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void upperstring(char *s, Boolean diac) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern char* p2cstr(StringPtr aStr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern StringPtr c2pstr(char *aStr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void C2PStr(Ptr cString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void P2CStr(StringPtr pString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __TEXTUTILS__ */
