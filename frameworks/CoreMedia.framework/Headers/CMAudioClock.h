/*
 * CMAudioClock.h: clocks that follow an audio device (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media documentation.
 */
#ifndef CMAUDIOCLOCK_H
#define CMAUDIOCLOCK_H

#include <CoreMedia/CMBase.h>
#include <CoreMedia/CMSync.h>
#include <CoreAudio/CoreAudio.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080

#ifdef __cplusplus
extern "C" {
#endif

/* Make a clock that follows the audio device DEVICEUID (NULL: the
   default output device). */
CM_EXPORT OSStatus CMAudioDeviceClockCreate(CFAllocatorRef allocator, CFStringRef deviceUID, CMClockRef *clockOut) CM_AVAILABLE_10_8;
/* Make a clock that follows the audio device DEVICEID. */
CM_EXPORT OSStatus CMAudioDeviceClockCreateFromAudioDeviceID(CFAllocatorRef allocator, AudioDeviceID deviceID, CMClockRef *clockOut) CM_AVAILABLE_10_8;
/* Change the device of CLOCK. */
CM_EXPORT OSStatus CMAudioDeviceClockSetAudioDeviceUID(CMClockRef clock, CFStringRef deviceUID) CM_AVAILABLE_10_8;
CM_EXPORT OSStatus CMAudioDeviceClockSetAudioDeviceID(CMClockRef clock, AudioDeviceID deviceID) CM_AVAILABLE_10_8;
/* Return the device of CLOCK. */
CM_EXPORT OSStatus CMAudioDeviceClockGetAudioDevice(CMClockRef clock, CFStringRef *deviceUIDOut, AudioDeviceID *deviceIDOut, Boolean *trackingDefaultDeviceOut) CM_AVAILABLE_10_8;

#ifdef __cplusplus
}
#endif

#endif

#endif
