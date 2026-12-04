/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/ToolUtils*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __TOOLUTILS__
#define __TOOLUTILS__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct Int64Bit Int64Bit;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern UnsignedFixed UnsignedFixedMulDiv(UnsignedFixed value, UnsignedFixed multiplier, UnsignedFixed divisor) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

enum {
    sysPatListID = 0,
};

enum {
    iBeamCursor = 1,
    crossCursor = 2,
    plusCursor = 3,
    watchCursor = 4,
};

#if !__LP64__
struct Int64Bit {
    SInt32 hiLong;
    SInt32 loLong;
};
#endif

extern Fract FracSqrt(Fract x) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fract FracSin(Fixed x) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed FixATan2(SInt32 x, SInt32 y) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fract FracCos(Fixed x) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed FixRatio(SInt16 n, SInt16 d) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed FixMul(Fixed a, Fixed b) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 FixRound(Fixed x) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern StringHandle NewString(ConstStringPtr s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetString(StringHandle h, ConstStringPtr s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern StringHandle GetString(SInt16 i) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetIndString(StringPtr s, SInt16 sid, SInt16 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 Munger(Handle h, SInt32 off, Ptr p1, SInt32 len1, Ptr p2, SInt32 len2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean BitTst(Ptr bp, SInt32 bn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void BitSet(Ptr bp, SInt32 bn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void BitClr(Ptr bp, SInt32 bn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 BitAnd(SInt32 a, SInt32 b) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 BitOr(SInt32 a, SInt32 b) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 BitXor(SInt32 a, SInt32 b) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 BitNot(SInt32 a) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 BitShift(SInt32 a, SInt16 n) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fract FracMul(Fract x, Fract y) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed FixDiv(Fixed x, Fixed y) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fract FracDiv(Fract x, Fract y) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed Long2Fix(SInt32 x) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 Fix2Long(Fixed x) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fract Fix2Frac(Fixed x) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed Frac2Fix(Fract x) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern double Fix2X(Fixed x) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed X2Fix(double x) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern double Frac2X(Fract x) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fract X2Frac(double x) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern wide* WideAdd(wide *target, const wide *source) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern wide* WideSubtract(wide *target, const wide *source) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 WideCompare(const wide *target, const wide *source) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern wide* WideNegate(wide *target) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern wide* WideShift(wide *target, SInt32 shift) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 WideSquareRoot(const wide *source) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern wide* WideMultiply(SInt32 multiplicand, SInt32 multiplier, wide *target) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 WideDivide(const wide *dividend, SInt32 divisor, SInt32 *remainder) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern wide* WideWideDivide(wide *dividend, SInt32 divisor, SInt32 *remainder) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern wide* WideBitShift(wide *src, SInt32 shift) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __TOOLUTILS__ */
