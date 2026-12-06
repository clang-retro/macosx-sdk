/*
 * EventKitDefines.h: the definitions that the EventKit headers use.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published EventKit documentation.
 */
#ifndef _EVENTKITDEFINES_H
#define _EVENTKITDEFINES_H

#import <Foundation/Foundation.h>

#ifdef __cplusplus
#define EVENTKIT_EXTERN extern "C" __attribute__((visibility("default")))
#else
#define EVENTKIT_EXTERN extern __attribute__((visibility("default")))
#endif

#define EVENTKIT_CLASS_AVAILABLE(mac, ios) __attribute__((visibility("default")))

#endif
