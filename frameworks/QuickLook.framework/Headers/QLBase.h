/*
 * QLBase.h: the basic macros of Quick Look.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quick Look documentation.
 */
#ifndef __QLBASE__
#define __QLBASE__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <ApplicationServices/ApplicationServices.h>

#ifdef __cplusplus
#define QL_EXTERN_C_BEGIN extern "C" {
#define QL_EXTERN_C_END }
#define QL_EXPORT extern "C"
#else
#define QL_EXTERN_C_BEGIN
#define QL_EXTERN_C_END
#define QL_EXPORT extern
#endif

#define QL_INLINE static __inline__
#define QL_PRIVATE_EXPORT __attribute__((visibility("hidden")))

#endif /* __QLBASE__ */
