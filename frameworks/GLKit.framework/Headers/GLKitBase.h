/*
 * GLKitBase.h: the definitions that the GLKit headers use.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GLKit documentation.
 */
#ifndef __GLKITBASE_H
#define __GLKITBASE_H

#include <TargetConditionals.h>

#ifdef __cplusplus
#define GLK_EXTERN extern "C" __attribute__((visibility("default")))
#else
#define GLK_EXTERN extern __attribute__((visibility("default")))
#endif

#define GLK_INLINE static __inline__ __attribute__((always_inline))

#endif
