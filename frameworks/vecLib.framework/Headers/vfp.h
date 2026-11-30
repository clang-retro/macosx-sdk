/*
 * vfp.h: the math functions of vMathLib for vectors of four floats.
 *
 * Each function does the operation of the libm function of the same
 * name (without the v) on each element. vsincosf returns the cosine and
 * writes the sine to *sine. vtablelookup returns table[index] for each
 * element. The functions need AltiVec (-maltivec) on PowerPC and SSE2
 * on Intel.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published vecLib documentation.
 */
#ifndef __VFP__
#define __VFP__

#include <AvailabilityMacros.h>
#include <vecLib/vecLibTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(__VEC__) || defined(__SSE2__)
extern vFloat vacosf(vFloat x);
extern vFloat vacoshf(vFloat x);
extern vFloat vasinf(vFloat x);
extern vFloat vasinhf(vFloat x);
extern vFloat vatan2f(vFloat y, vFloat x);
extern vFloat vatanf(vFloat x);
extern vFloat vatanhf(vFloat x);
extern vFloat vceilf(vFloat x) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vFloat vcopysignf(vFloat x, vFloat y);
extern vFloat vcosf(vFloat x);
extern vFloat vcoshf(vFloat x);
extern vFloat vdivf(vFloat x, vFloat y);
extern vFloat vexpf(vFloat x);
extern vFloat vexpm1f(vFloat x);
extern vFloat vfabf(vFloat x);
extern vFloat vfloorf(vFloat x) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vFloat vfmodf(vFloat x, vFloat y);
extern vFloat vintf(vFloat x) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vFloat vlog10f(vFloat x) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vFloat vlog1pf(vFloat x);
extern vFloat vlogbf(vFloat x);
extern vFloat vlogf(vFloat x);
extern vFloat vnextafterf(vFloat x, vFloat y);
extern vFloat vnintf(vFloat x) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vFloat vpowf(vFloat x, vFloat y);
extern vFloat vrecf(vFloat x) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vFloat vremainderf(vFloat x, vFloat y);
extern vFloat vrsqrtf(vFloat x);
extern vFloat vsinf(vFloat x);
extern vFloat vsinhf(vFloat x);
extern vFloat vsqrtf(vFloat x);
extern vFloat vtanf(vFloat x);
extern vFloat vtanhf(vFloat x);
extern vFloat vipowf(vFloat x, vSInt32 n);
extern vFloat vscalbf(vFloat x, vSInt32 n);
extern vFloat vremquof(vFloat x, vFloat y, vUInt32 *quotient);
extern vFloat vsincosf(vFloat x, vFloat *sine) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern vUInt32 vclassifyf(vFloat x);
extern vUInt32 vsignbitf(vFloat x);
extern vUInt32 vtablelookup(vSInt32 index, unsigned long *table);
#endif

#ifdef __cplusplus
}
#endif

#endif
