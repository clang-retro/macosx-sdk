/*
 * AUNTComponent.h: the first audio unit interface (Mac OS X 10.1 to 10.5).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Unit documentation.
 *
 * An audio unit of the first interface ('aunt' components) renders one
 * AudioBuffer at a time ("slice"). A render notification is a function
 * that the audio unit calls before and after each render. Use the
 * functions of AUComponent.h (AudioUnitRender and AURenderCallback) for
 * new code. For Mac OS X 10.6 and later, this header declares nothing.
 */
#ifndef __AUNTComponent_h__
#define __AUNTComponent_h__

#include <AvailabilityMacros.h>
#include <AudioUnit/AUComponent.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060

#ifdef __cplusplus
extern "C" {
#endif

/* A render notification of the first interface: INREFCON is the value that the program gave. */
typedef OSStatus (*AudioUnitRenderCallback)(void *inRefCon, AudioUnitRenderActionFlags inActionFlags, const AudioTimeStamp *inTimeStamp, UInt32 inBusNumber, AudioBuffer *ioData);

/* Sets the render notification INPROC of audio unit CI. */
extern ComponentResult AudioUnitSetRenderNotification(AudioUnit ci, AudioUnitRenderCallback inProc, void *inProcRefCon) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020
/* Removes the render notification INPROC of audio unit CI. */
extern ComponentResult AudioUnitRemoveRenderNotification(AudioUnit ci, AudioUnitRenderCallback inProc, void *inProcRefCon) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#endif

/* Renders one buffer of output bus INOUTPUTBUSNUMBER of audio unit CI into IODATA. */
extern ComponentResult AudioUnitRenderSlice(AudioUnit ci, AudioUnitRenderActionFlags inActionFlags, const AudioTimeStamp *inTimeStamp, UInt32 inOutputBusNumber, AudioBuffer *ioData) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED < 1060 */

#endif /* __AUNTComponent_h__ */
