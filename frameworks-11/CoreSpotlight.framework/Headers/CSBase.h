/*
 * CSBase.h: the linkage macro of Core Spotlight.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#ifndef CSBase_h
#define CSBase_h

#import <Foundation/Foundation.h>

#ifdef __cplusplus
#define CORESPOTLIGHT_EXPORT extern "C"
#else
#define CORESPOTLIGHT_EXPORT extern
#endif

#endif
