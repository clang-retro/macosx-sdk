/*
 * NEDefines.h: the linkage macro of Network Extension.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#ifndef NEDefines_h
#define NEDefines_h

#import <Foundation/Foundation.h>

#ifdef __cplusplus
#define NE_EXTERN extern "C"
#else
#define NE_EXTERN extern
#endif

#endif
