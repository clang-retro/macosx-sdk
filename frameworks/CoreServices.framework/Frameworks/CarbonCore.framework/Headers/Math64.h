/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/Math64*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __MATH64__
#define __MATH64__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern SInt64 S64Max(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt64 S64Min(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt64 S64Add(SInt64 left, SInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt64 S64Subtract(SInt64 left, SInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt64 S64Negate(SInt64 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt64 S64Absolute(SInt64 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt64 S64Multiply(SInt64 left, SInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt64 S64Divide(SInt64 dividend, SInt64 divisor, SInt64 *remainder) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt64 S64Set(SInt32 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt64 S64SetU(UInt32 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 S32Set(SInt64 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern int S64Compare(SInt64 left, SInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean S64And(SInt64 left, SInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean S64Or(SInt64 left, SInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean S64Eor(SInt64 left, SInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean S64Not(SInt64 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt64 S64BitwiseAnd(SInt64 left, SInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt64 S64BitwiseOr(SInt64 left, SInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt64 S64BitwiseEor(SInt64 left, SInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt64 S64BitwiseNot(SInt64 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt64 S64ShiftRight(SInt64 value, UInt32 shift) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt64 S64ShiftLeft(SInt64 value, UInt32 shift) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt64 U64Max(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt64 U64Add(UInt64 left, UInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt64 U64Subtract(UInt64 left, UInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt64 U64Multiply(UInt64 left, UInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt64 U64Divide(UInt64 dividend, UInt64 divisor, UInt64 *remainder) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt64 U64Set(SInt32 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt64 U64SetU(UInt32 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 U32SetU(UInt64 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern int U64Compare(UInt64 left, UInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean U64And(UInt64 left, UInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean U64Or(UInt64 left, UInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean U64Eor(UInt64 left, UInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean U64Not(UInt64 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt64 U64BitwiseAnd(UInt64 left, UInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt64 U64BitwiseOr(UInt64 left, UInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt64 U64BitwiseEor(UInt64 left, UInt64 right) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt64 U64BitwiseNot(UInt64 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt64 U64ShiftRight(UInt64 value, UInt32 shift) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt64 U64ShiftLeft(UInt64 value, UInt32 shift) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt64 UInt64ToSInt64(UInt64 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt64 SInt64ToUInt64(SInt64 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __MATH64__ */
