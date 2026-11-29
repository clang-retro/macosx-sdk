/*
 * CGBase.h: the base macros and types of Quartz 2D (CoreGraphics).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz 2D documentation.
 */
#ifndef CGBASE_H_
#define CGBASE_H_

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <float.h>
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#if defined(__cplusplus)
#define CG_EXTERN_C_BEGIN extern "C" {
#define CG_EXTERN_C_END }
#define CG_EXTERN extern "C"
#else
#define CG_EXTERN_C_BEGIN
#define CG_EXTERN_C_END
#define CG_EXTERN extern
#endif

#define CG_INLINE static __inline__

/* A coordinate. On Mac OS X 10.0 to 10.5 for 32-bit processors, it is a
 * float. The CGFloat name came with 10.5. */
typedef float CGFloat;
#define CGFLOAT_DEFINED 1
#define CGFLOAT_IS_DOUBLE 0
#define CGFLOAT_MIN FLT_MIN
#define CGFLOAT_MAX FLT_MAX

#endif
