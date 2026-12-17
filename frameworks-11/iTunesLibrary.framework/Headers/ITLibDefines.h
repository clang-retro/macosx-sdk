/*
 * ITLibDefines.h: the linkage macro of iTunes Library.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#ifndef ITLibDefines_h
#define ITLibDefines_h

#import <Foundation/Foundation.h>

#ifdef __cplusplus
#define ITLIB_EXPORT extern "C"
#else
#define ITLIB_EXPORT extern
#endif

#endif
