/*
 * AVKitDefines.h: the linkage macro of AVKit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#ifndef AVKitDefines_h
#define AVKitDefines_h

#import <AppKit/AppKit.h>

#ifdef __cplusplus
#define AVKIT_EXTERN extern "C"
#else
#define AVKIT_EXTERN extern
#endif

#endif
