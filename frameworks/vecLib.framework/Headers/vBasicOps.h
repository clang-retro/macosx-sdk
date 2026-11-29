/*
 * vBasicOps.h: integer arithmetic on vectors.
 *
 * The 8, 16 and 32 bit functions work on each element. The 64 bit
 * functions work on a vector as two 64 bit integers, and the 128 bit
 * functions on a vector as one 128 bit integer. A FullMul function
 * multiplies the even or the odd elements and gives results of twice
 * the width. A Shift2 or Rotate2 function takes one count for each 64
 * bit half. The functions need AltiVec (-maltivec) on PowerPC and SSE2
 * on Intel.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published vecLib documentation.
 */
#ifndef __VBASICOPS__
#define __VBASICOPS__

#include <AvailabilityMacros.h>
#include <vecLib/vecLibTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(__VEC__) || defined(__SSE2__)
extern vUInt8 vU8Divide(vUInt8 n, vUInt8 d, vUInt8 *remainder);
extern vUInt8 vU8HalfMultiply(vUInt8 a, vUInt8 b);
extern vSInt8 vS8Divide(vSInt8 n, vSInt8 d, vSInt8 *remainder);
extern vSInt8 vS8HalfMultiply(vSInt8 a, vSInt8 b);
extern vUInt16 vU16Divide(vUInt16 n, vUInt16 d, vUInt16 *remainder);
extern vUInt16 vU16HalfMultiply(vUInt16 a, vUInt16 b);
extern vSInt16 vS16Divide(vSInt16 n, vSInt16 d, vSInt16 *remainder);
extern vSInt16 vS16HalfMultiply(vSInt16 a, vSInt16 b);
extern vUInt32 vU32Divide(vUInt32 n, vUInt32 d, vUInt32 *remainder);
extern vUInt32 vU32HalfMultiply(vUInt32 a, vUInt32 b);
extern vUInt32 vU32FullMulEven(vUInt32 a, vUInt32 b);
extern vUInt32 vU32FullMulOdd(vUInt32 a, vUInt32 b);
extern vSInt32 vS32Divide(vSInt32 n, vSInt32 d, vSInt32 *remainder);
extern vSInt32 vS32HalfMultiply(vSInt32 a, vSInt32 b);
extern vSInt32 vS32FullMulEven(vSInt32 a, vSInt32 b);
extern vSInt32 vS32FullMulOdd(vSInt32 a, vSInt32 b);
extern vUInt32 vU64Divide(vUInt32 n, vUInt32 d, vUInt32 *remainder);
extern vUInt32 vU64HalfMultiply(vUInt32 a, vUInt32 b);
extern vUInt32 vU64FullMulEven(vUInt32 a, vUInt32 b);
extern vUInt32 vU64FullMulOdd(vUInt32 a, vUInt32 b);
extern vUInt32 vU64Add(vUInt32 a, vUInt32 b);
extern vUInt32 vU64AddS(vUInt32 a, vUInt32 b);
extern vUInt32 vU64Sub(vUInt32 a, vUInt32 b);
extern vUInt32 vU64SubS(vUInt32 a, vUInt32 b);
extern vUInt32 vU64Neg(vUInt32 a) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vSInt32 vS64Divide(vSInt32 n, vSInt32 d, vSInt32 *remainder);
extern vSInt32 vS64HalfMultiply(vSInt32 a, vSInt32 b);
extern vSInt32 vS64FullMulEven(vSInt32 a, vSInt32 b);
extern vSInt32 vS64FullMulOdd(vSInt32 a, vSInt32 b);
extern vSInt32 vS64Add(vSInt32 a, vSInt32 b);
extern vSInt32 vS64AddS(vSInt32 a, vSInt32 b);
extern vSInt32 vS64Sub(vSInt32 a, vSInt32 b);
extern vSInt32 vS64SubS(vSInt32 a, vSInt32 b);
extern vSInt32 vS64Neg(vSInt32 a) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vUInt32 vU128Divide(vUInt32 n, vUInt32 d, vUInt32 *remainder);
extern vUInt32 vU128HalfMultiply(vUInt32 a, vUInt32 b);
extern vUInt32 vU128Add(vUInt32 a, vUInt32 b);
extern vUInt32 vU128AddS(vUInt32 a, vUInt32 b);
extern vUInt32 vU128Sub(vUInt32 a, vUInt32 b);
extern vUInt32 vU128SubS(vUInt32 a, vUInt32 b);
extern vUInt32 vU128Neg(vUInt32 a) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vSInt32 vS128Divide(vSInt32 n, vSInt32 d, vSInt32 *remainder);
extern vSInt32 vS128HalfMultiply(vSInt32 a, vSInt32 b);
extern vSInt32 vS128Add(vSInt32 a, vSInt32 b);
extern vSInt32 vS128AddS(vSInt32 a, vSInt32 b);
extern vSInt32 vS128Sub(vSInt32 a, vSInt32 b);
extern vSInt32 vS128SubS(vSInt32 a, vSInt32 b);
extern vSInt32 vS128Neg(vSInt32 a) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vUInt32 vLL64Shift(vUInt32 a, vUInt8 count);
extern vUInt32 vLR64Shift(vUInt32 a, vUInt8 count);
extern vUInt32 vA64Shift(vUInt32 a, vUInt8 count);
extern vUInt32 vL64Rotate(vUInt32 a, vUInt8 count);
extern vUInt32 vR64Rotate(vUInt32 a, vUInt8 count);
extern vUInt32 vLL128Shift(vUInt32 a, vUInt8 count) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vUInt32 vLR128Shift(vUInt32 a, vUInt8 count) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vUInt32 vA128Shift(vUInt32 a, vUInt8 count);
extern vUInt32 vL128Rotate(vUInt32 a, vUInt8 count);
extern vUInt32 vR128Rotate(vUInt32 a, vUInt8 count);
extern vUInt32 vLL64Shift2(vUInt32 a, vUInt32 count);
extern vUInt32 vLR64Shift2(vUInt32 a, vUInt32 count);
extern vUInt32 vA64Shift2(vUInt32 a, vUInt32 count);
extern vUInt32 vL64Rotate2(vUInt32 a, vUInt32 count);
extern vUInt32 vR64Rotate2(vUInt32 a, vUInt32 count);
#endif

#ifdef __cplusplus
}
#endif

#endif
