/*
 * AVBase.h: the imports and the export macro that all
 * AVFoundation headers use.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreMedia/CoreMedia.h>
#import <CoreVideo/CoreVideo.h>
#import <dispatch/dispatch.h>
#import <QuartzCore/QuartzCore.h>
#import <ApplicationServices/ApplicationServices.h>
#import <AvailabilityMacros.h>

/* Declare a variable or a function of AVFoundation. */
#ifdef __cplusplus
#define AVF_EXPORT extern "C"
#else
#define AVF_EXPORT extern
#endif
