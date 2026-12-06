/*
 * VTBase.h: the base definitions of Video Toolbox (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Video Toolbox documentation.
 */
#ifndef VTBASE_H
#define VTBASE_H

#include <TargetConditionals.h>
#include <Availability.h>
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <CoreMedia/CoreMedia.h>
#include <CoreVideo/CoreVideo.h>

#ifndef VT_EXPORT
#if defined(__cplusplus)
#define VT_EXPORT extern "C"
#else
#define VT_EXPORT extern
#endif
#endif

/* The attribute of the declarations of Mac OS X 10.8. */
#define VT_AVAILABLE_10_8 __OSX_AVAILABLE_STARTING(__MAC_10_8, __IPHONE_NA)

#endif
