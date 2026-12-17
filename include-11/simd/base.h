/*
 * base.h: the common macros of the simd headers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#ifndef SIMD_BASE
#define SIMD_BASE

#if !defined(__clang__)
#error "The simd headers need the vector extensions of clang."
#endif

/* The functions are always inline, so a 256-bit vector argument (for
 * example simd_double4) does not go through the ABI. Without AVX, clang
 * warns about such calls (-Wpsabi). The pragma stops that warning for
 * the rest of the translation unit. */
#pragma clang diagnostic ignored "-Wpsabi"

/* The attributes of the inline functions. */
#define SIMD_INLINE static inline __attribute__((__always_inline__, __nodebug__))
#define SIMD_CFUNC SIMD_INLINE __attribute__((__const__, __overloadable__))
#define SIMD_NOINLINE static inline __attribute__((__overloadable__))

#endif
