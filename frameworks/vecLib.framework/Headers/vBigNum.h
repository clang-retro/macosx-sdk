/*
 * vBigNum.h: arithmetic on integers of 128 to 1024 bits.
 *
 * Each type is a union of vectors and of 32 bit words, with the most
 * significant word MSW and the least significant word LSW. Each
 * function takes its operands and results by address. Divide gives
 * the quotient and the remainder. Mod gives only the remainder. The
 * functions need AltiVec (-maltivec) on PowerPC and SSE2 on Intel.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published vecLib documentation.
 */
#ifndef __VBIGNUM__
#define __VBIGNUM__

#include <AvailabilityMacros.h>
#include <vecLib/vecLibTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(__VEC__) || defined(__SSE2__)

/* vU128: an integer of 128 bits. */
typedef union {
	vUInt32 v;
	struct {
#if defined(__BIG_ENDIAN__)
		unsigned long MSW;
		unsigned long d2;
		unsigned long d3;
		unsigned long LSW;
#else
		unsigned long LSW;
		unsigned long d3;
		unsigned long d2;
		unsigned long MSW;
#endif
	} s;
} vU128;

/* vS128: an integer of 128 bits. */
typedef union {
	vUInt32 v;
	struct {
#if defined(__BIG_ENDIAN__)
		unsigned long MSW;
		unsigned long d2;
		unsigned long d3;
		unsigned long LSW;
#else
		unsigned long LSW;
		unsigned long d3;
		unsigned long d2;
		unsigned long MSW;
#endif
	} s;
} vS128;

/* vU256: an integer of 256 bits. */
typedef union {
	vUInt32 v[2];
	struct {
#if defined(__BIG_ENDIAN__)
		unsigned long MSW;
		unsigned long d2;
		unsigned long d3;
		unsigned long d4;
		unsigned long d5;
		unsigned long d6;
		unsigned long d7;
		unsigned long LSW;
#else
		unsigned long LSW;
		unsigned long d7;
		unsigned long d6;
		unsigned long d5;
		unsigned long d4;
		unsigned long d3;
		unsigned long d2;
		unsigned long MSW;
#endif
	} s;
} vU256;

/* vS256: an integer of 256 bits. */
typedef union {
	vUInt32 v[2];
	struct {
#if defined(__BIG_ENDIAN__)
		unsigned long MSW;
		unsigned long d2;
		unsigned long d3;
		unsigned long d4;
		unsigned long d5;
		unsigned long d6;
		unsigned long d7;
		unsigned long LSW;
#else
		unsigned long LSW;
		unsigned long d7;
		unsigned long d6;
		unsigned long d5;
		unsigned long d4;
		unsigned long d3;
		unsigned long d2;
		unsigned long MSW;
#endif
	} s;
} vS256;

/* vU512: an integer of 512 bits. */
typedef union {
	vUInt32 v[4];
	struct {
#if defined(__BIG_ENDIAN__)
		unsigned long MSW;
		unsigned long d2;
		unsigned long d3;
		unsigned long d4;
		unsigned long d5;
		unsigned long d6;
		unsigned long d7;
		unsigned long d8;
		unsigned long d9;
		unsigned long d10;
		unsigned long d11;
		unsigned long d12;
		unsigned long d13;
		unsigned long d14;
		unsigned long d15;
		unsigned long LSW;
#else
		unsigned long LSW;
		unsigned long d15;
		unsigned long d14;
		unsigned long d13;
		unsigned long d12;
		unsigned long d11;
		unsigned long d10;
		unsigned long d9;
		unsigned long d8;
		unsigned long d7;
		unsigned long d6;
		unsigned long d5;
		unsigned long d4;
		unsigned long d3;
		unsigned long d2;
		unsigned long MSW;
#endif
	} s;
} vU512;

/* vS512: an integer of 512 bits. */
typedef union {
	vUInt32 v[4];
	struct {
#if defined(__BIG_ENDIAN__)
		unsigned long MSW;
		unsigned long d2;
		unsigned long d3;
		unsigned long d4;
		unsigned long d5;
		unsigned long d6;
		unsigned long d7;
		unsigned long d8;
		unsigned long d9;
		unsigned long d10;
		unsigned long d11;
		unsigned long d12;
		unsigned long d13;
		unsigned long d14;
		unsigned long d15;
		unsigned long LSW;
#else
		unsigned long LSW;
		unsigned long d15;
		unsigned long d14;
		unsigned long d13;
		unsigned long d12;
		unsigned long d11;
		unsigned long d10;
		unsigned long d9;
		unsigned long d8;
		unsigned long d7;
		unsigned long d6;
		unsigned long d5;
		unsigned long d4;
		unsigned long d3;
		unsigned long d2;
		unsigned long MSW;
#endif
	} s;
} vS512;

/* vU1024: an integer of 1024 bits. */
typedef union {
	vUInt32 v[8];
	struct {
#if defined(__BIG_ENDIAN__)
		unsigned long MSW;
		unsigned long d2;
		unsigned long d3;
		unsigned long d4;
		unsigned long d5;
		unsigned long d6;
		unsigned long d7;
		unsigned long d8;
		unsigned long d9;
		unsigned long d10;
		unsigned long d11;
		unsigned long d12;
		unsigned long d13;
		unsigned long d14;
		unsigned long d15;
		unsigned long d16;
		unsigned long d17;
		unsigned long d18;
		unsigned long d19;
		unsigned long d20;
		unsigned long d21;
		unsigned long d22;
		unsigned long d23;
		unsigned long d24;
		unsigned long d25;
		unsigned long d26;
		unsigned long d27;
		unsigned long d28;
		unsigned long d29;
		unsigned long d30;
		unsigned long d31;
		unsigned long LSW;
#else
		unsigned long LSW;
		unsigned long d31;
		unsigned long d30;
		unsigned long d29;
		unsigned long d28;
		unsigned long d27;
		unsigned long d26;
		unsigned long d25;
		unsigned long d24;
		unsigned long d23;
		unsigned long d22;
		unsigned long d21;
		unsigned long d20;
		unsigned long d19;
		unsigned long d18;
		unsigned long d17;
		unsigned long d16;
		unsigned long d15;
		unsigned long d14;
		unsigned long d13;
		unsigned long d12;
		unsigned long d11;
		unsigned long d10;
		unsigned long d9;
		unsigned long d8;
		unsigned long d7;
		unsigned long d6;
		unsigned long d5;
		unsigned long d4;
		unsigned long d3;
		unsigned long d2;
		unsigned long MSW;
#endif
	} s;
} vU1024;

/* vS1024: an integer of 1024 bits. */
typedef union {
	vUInt32 v[8];
	struct {
#if defined(__BIG_ENDIAN__)
		unsigned long MSW;
		unsigned long d2;
		unsigned long d3;
		unsigned long d4;
		unsigned long d5;
		unsigned long d6;
		unsigned long d7;
		unsigned long d8;
		unsigned long d9;
		unsigned long d10;
		unsigned long d11;
		unsigned long d12;
		unsigned long d13;
		unsigned long d14;
		unsigned long d15;
		unsigned long d16;
		unsigned long d17;
		unsigned long d18;
		unsigned long d19;
		unsigned long d20;
		unsigned long d21;
		unsigned long d22;
		unsigned long d23;
		unsigned long d24;
		unsigned long d25;
		unsigned long d26;
		unsigned long d27;
		unsigned long d28;
		unsigned long d29;
		unsigned long d30;
		unsigned long d31;
		unsigned long LSW;
#else
		unsigned long LSW;
		unsigned long d31;
		unsigned long d30;
		unsigned long d29;
		unsigned long d28;
		unsigned long d27;
		unsigned long d26;
		unsigned long d25;
		unsigned long d24;
		unsigned long d23;
		unsigned long d22;
		unsigned long d21;
		unsigned long d20;
		unsigned long d19;
		unsigned long d18;
		unsigned long d17;
		unsigned long d16;
		unsigned long d15;
		unsigned long d14;
		unsigned long d13;
		unsigned long d12;
		unsigned long d11;
		unsigned long d10;
		unsigned long d9;
		unsigned long d8;
		unsigned long d7;
		unsigned long d6;
		unsigned long d5;
		unsigned long d4;
		unsigned long d3;
		unsigned long d2;
		unsigned long MSW;
#endif
	} s;
} vS1024;

extern void vU128FullMultiply(const vU128 *a, const vU128 *b, vU256 *result);
extern void vS128FullMultiply(const vS128 *a, const vS128 *b, vS256 *result);
extern void vU256FullMultiply(const vU256 *a, const vU256 *b, vU512 *result);
extern void vU256Divide(const vU256 *numerator, const vU256 *divisor, vU256 *result, vU256 *remainder);
extern void vU256Mod(const vU256 *numerator, const vU256 *divisor, vU256 *remainder);
extern void vU256HalfMultiply(const vU256 *a, const vU256 *b, vU256 *result);
extern void vU256Add(const vU256 *a, const vU256 *b, vU256 *result);
extern void vU256AddS(const vU256 *a, const vU256 *b, vU256 *result);
extern void vU256Sub(const vU256 *a, const vU256 *b, vU256 *result);
extern void vU256SubS(const vU256 *a, const vU256 *b, vU256 *result);
extern void vU256Neg(const vU256 *a, vU256 *result);
extern void vS256FullMultiply(const vS256 *a, const vS256 *b, vS512 *result);
extern void vS256Divide(const vS256 *numerator, const vS256 *divisor, vS256 *result, vS256 *remainder);
extern void vS256Mod(const vS256 *numerator, const vS256 *divisor, vS256 *remainder);
extern void vS256HalfMultiply(const vS256 *a, const vS256 *b, vS256 *result);
extern void vS256Add(const vS256 *a, const vS256 *b, vS256 *result);
extern void vS256AddS(const vS256 *a, const vS256 *b, vS256 *result);
extern void vS256Sub(const vS256 *a, const vS256 *b, vS256 *result);
extern void vS256SubS(const vS256 *a, const vS256 *b, vS256 *result);
extern void vS256Neg(const vS256 *a, vS256 *result);
extern void vU512FullMultiply(const vU512 *a, const vU512 *b, vU1024 *result);
extern void vU512Divide(const vU512 *numerator, const vU512 *divisor, vU512 *result, vU512 *remainder);
extern void vU512Mod(const vU512 *numerator, const vU512 *divisor, vU512 *remainder);
extern void vU512HalfMultiply(const vU512 *a, const vU512 *b, vU512 *result);
extern void vU512Add(const vU512 *a, const vU512 *b, vU512 *result);
extern void vU512AddS(const vU512 *a, const vU512 *b, vU512 *result);
extern void vU512Sub(const vU512 *a, const vU512 *b, vU512 *result);
extern void vU512SubS(const vU512 *a, const vU512 *b, vU512 *result);
extern void vU512Neg(const vU512 *a, vU512 *result);
extern void vS512FullMultiply(const vS512 *a, const vS512 *b, vS1024 *result);
extern void vS512Divide(const vS512 *numerator, const vS512 *divisor, vS512 *result, vS512 *remainder);
extern void vS512Mod(const vS512 *numerator, const vS512 *divisor, vS512 *remainder);
extern void vS512HalfMultiply(const vS512 *a, const vS512 *b, vS512 *result);
extern void vS512Add(const vS512 *a, const vS512 *b, vS512 *result);
extern void vS512AddS(const vS512 *a, const vS512 *b, vS512 *result);
extern void vS512Sub(const vS512 *a, const vS512 *b, vS512 *result);
extern void vS512SubS(const vS512 *a, const vS512 *b, vS512 *result);
extern void vS512Neg(const vS512 *a, vS512 *result);
extern void vU1024Divide(const vU1024 *numerator, const vU1024 *divisor, vU1024 *result, vU1024 *remainder);
extern void vU1024Mod(const vU1024 *numerator, const vU1024 *divisor, vU1024 *remainder);
extern void vU1024HalfMultiply(const vU1024 *a, const vU1024 *b, vU1024 *result);
extern void vU1024Add(const vU1024 *a, const vU1024 *b, vU1024 *result);
extern void vU1024AddS(const vU1024 *a, const vU1024 *b, vU1024 *result);
extern void vU1024Sub(const vU1024 *a, const vU1024 *b, vU1024 *result);
extern void vU1024SubS(const vU1024 *a, const vU1024 *b, vU1024 *result);
extern void vU1024Neg(const vU1024 *a, vU1024 *result);
extern void vS1024Divide(const vS1024 *numerator, const vS1024 *divisor, vS1024 *result, vS1024 *remainder);
extern void vS1024Mod(const vS1024 *numerator, const vS1024 *divisor, vS1024 *remainder);
extern void vS1024HalfMultiply(const vS1024 *a, const vS1024 *b, vS1024 *result);
extern void vS1024Add(const vS1024 *a, const vS1024 *b, vS1024 *result);
extern void vS1024AddS(const vS1024 *a, const vS1024 *b, vS1024 *result);
extern void vS1024Sub(const vS1024 *a, const vS1024 *b, vS1024 *result);
extern void vS1024SubS(const vS1024 *a, const vS1024 *b, vS1024 *result);
extern void vS1024Neg(const vS1024 *a, vS1024 *result);
extern void vLL256Shift(const vU256 *a, unsigned long count, vU256 *result);
extern void vLR256Shift(const vU256 *a, unsigned long count, vU256 *result);
extern void vA256Shift(const vS256 *a, unsigned long count, vS256 *result);
extern void vL256Rotate(const vU256 *a, unsigned long count, vU256 *result);
extern void vR256Rotate(const vU256 *a, unsigned long count, vU256 *result);
extern void vLL512Shift(const vU512 *a, unsigned long count, vU512 *result);
extern void vLR512Shift(const vU512 *a, unsigned long count, vU512 *result);
extern void vA512Shift(const vS512 *a, unsigned long count, vS512 *result);
extern void vL512Rotate(const vU512 *a, unsigned long count, vU512 *result);
extern void vR512Rotate(const vU512 *a, unsigned long count, vU512 *result);
extern void vLL1024Shift(const vU1024 *a, unsigned long count, vU1024 *result);
extern void vLR1024Shift(const vU1024 *a, unsigned long count, vU1024 *result);
extern void vA1024Shift(const vS1024 *a, unsigned long count, vS1024 *result);
extern void vL1024Rotate(const vU1024 *a, unsigned long count, vU1024 *result);
extern void vR1024Rotate(const vU1024 *a, unsigned long count, vU1024 *result);
#endif

#ifdef __cplusplus
}
#endif

#endif
