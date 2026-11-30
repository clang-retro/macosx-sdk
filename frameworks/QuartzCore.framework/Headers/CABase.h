/*
 * CABase.h: the basic definitions of Core Animation (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#ifndef CABASE_H
#define CABASE_H

#include <AvailabilityMacros.h>
#include <ApplicationServices/ApplicationServices.h>

#ifdef __cplusplus
#define CA_EXTERN extern "C"
#else
#define CA_EXTERN extern
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The current time of the host clock, in seconds: the time base of
 * Core Animation (mach_absolute_time converted to seconds). */
CA_EXTERN CFTimeInterval CACurrentMediaTime(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#endif
