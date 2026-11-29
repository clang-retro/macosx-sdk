/*
 * HostTime.h: the host time functions of Core Audio.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Audio documentation.
 *
 * The host time is the time base of the host clock (mach_absolute_time).
 */
#ifndef __HostTime_h__
#define __HostTime_h__

#include <AvailabilityMacros.h>
#include <CoreAudio/CoreAudioTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

extern UInt64 AudioGetCurrentHostTime(void);
extern Float64 AudioGetHostClockFrequency(void);
extern UInt32 AudioGetHostClockMinimumTimeDelta(void);
extern UInt64 AudioConvertHostTimeToNanos(UInt64 inHostTime);
extern UInt64 AudioConvertNanosToHostTime(UInt64 inNanos);

#ifdef __cplusplus
}
#endif

#endif
