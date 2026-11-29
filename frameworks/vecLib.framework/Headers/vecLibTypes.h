/*
 * vecLibTypes.h: the vector types of vecLib.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published vecLib documentation.
 *
 * On PowerPC the types are AltiVec vectors (compile with -maltivec). On
 * Intel they are SSE vectors. If the compiler has no vector unit, the
 * header does not declare them, and the functions that use them are
 * not declared.
 */
#ifndef __VECLIBTYPES__
#define __VECLIBTYPES__

#if defined(__ppc__) || defined(__ppc64__)
#if defined(__VEC__)
typedef vector unsigned char vUInt8;
typedef vector signed char vSInt8;
typedef vector unsigned short vUInt16;
typedef vector signed short vSInt16;
typedef vector unsigned int vUInt32;
typedef vector signed int vSInt32;
typedef vector float vFloat;
typedef vector bool int vBool32;
#endif
#elif defined(__i386__) || defined(__x86_64__)
#if defined(__SSE2__)
#include <xmmintrin.h>
#include <emmintrin.h>
typedef __m128i vUInt8;
typedef __m128i vSInt8;
typedef __m128i vUInt16;
typedef __m128i vSInt16;
typedef __m128i vUInt32;
typedef __m128i vSInt32;
typedef __m128i vBool32;
typedef __m128i vUInt64;
typedef __m128i vSInt64;
typedef __m128 vFloat;
typedef __m128d vDouble;
#endif
#endif

#endif
