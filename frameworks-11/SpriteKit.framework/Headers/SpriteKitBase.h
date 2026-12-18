/*
 * SpriteKitBase.h: the common types and macros of SpriteKit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SpriteKit documentation.
 */
#ifndef SpriteKitBase_h
#define SpriteKitBase_h

#import <AppKit/AppKit.h>
#import <ApplicationServices/ApplicationServices.h>
/* Apple's SDK of 10.9 has no simd headers. SpriteKit of 10.9 does not
   use them. */
#if defined(__has_include)
#if __has_include(<simd/simd.h>)
#include <simd/simd.h>
#endif
#else
#include <simd/simd.h>
#endif

#ifdef __cplusplus
#define SK_EXPORT extern "C"
#else
#define SK_EXPORT extern
#endif

/* The color class of SpriteKit on macOS. */
#define SKColor NSColor

/* How the color of a node mixes with the colors below it. */
enum {
	SKBlendModeAlpha = 0,
	SKBlendModeAdd = 1,
	SKBlendModeSubtract = 2,
	SKBlendModeMultiply = 3,
	SKBlendModeMultiplyX2 = 4,
	SKBlendModeScreen = 5,
	SKBlendModeReplace = 6,
	SKBlendModeMultiplyAlpha = 7
};
typedef NSInteger SKBlendMode;

#endif
