/*
 * ACDefines.h: the definitions that the Accounts headers use.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Accounts documentation.
 */
#ifndef _ACDEFINES_H
#define _ACDEFINES_H

#import <Foundation/Foundation.h>

#ifdef __cplusplus
#define ACCOUNTS_EXTERN extern "C" __attribute__((visibility("default")))
#else
#define ACCOUNTS_EXTERN extern __attribute__((visibility("default")))
#endif

#define ACCOUNTS_CLASS_AVAILABLE(mac, ios) __attribute__((visibility("default")))

#endif
