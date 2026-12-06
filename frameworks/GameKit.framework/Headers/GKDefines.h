/*
 * GKDefines.h: the definitions that the GameKit headers use.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#ifndef _GKDEFINES_H
#define _GKDEFINES_H

#import <Foundation/Foundation.h>

#ifdef __cplusplus
#define GK_EXTERN extern "C" __attribute__((visibility("default")))
#else
#define GK_EXTERN extern __attribute__((visibility("default")))
#endif
#define GK_EXTERN_WEAK GK_EXTERN __attribute__((weak_import))

#define NS_CLASS_AVAILABLE_GK(mac, ios) __attribute__((visibility("default")))

#endif
