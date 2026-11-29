/*
 * DefaultAudioOutput.h: open the default and the system sound output units.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Toolbox documentation.
 */
#ifndef __DefaultAudioOutput_h__
#define __DefaultAudioOutput_h__

#include <AvailabilityMacros.h>
#include <AudioUnit/AudioUnit.h>

#ifdef __cplusplus
extern "C" {
#endif

extern OSStatus OpenDefaultAudioOutput(AudioUnit *outUnit);
extern OSStatus OpenSystemSoundAudioOutput(AudioUnit *outUnit) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
