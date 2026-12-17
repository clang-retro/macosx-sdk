/*
 * VNDefines.h: the linkage macro of Vision.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#ifndef VNDefines_h
#define VNDefines_h

#import <Foundation/Foundation.h>

#ifdef __cplusplus
#define VN_EXPORT extern "C"
#else
#define VN_EXPORT extern
#endif

#endif
