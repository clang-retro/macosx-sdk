/*
 * AudioOutputUnit.h: the functions of the output audio units.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Unit documentation.
 */
#ifndef __AudioOutputUnit_h__
#define __AudioOutputUnit_h__

#include <AudioUnit/AUComponent.h>

#ifdef __cplusplus
extern "C" {
#endif

extern OSStatus AudioOutputUnitStart(AudioUnit ci);
extern OSStatus AudioOutputUnitStop(AudioUnit ci);

/* The Component Manager selectors of the functions. */
enum {
	kAudioOutputUnitRange = 0x0200,
	kAudioOutputUnitStartSelect = 0x0201,
	kAudioOutputUnitStopSelect = 0x0202
};

#ifdef __cplusplus
}
#endif

#endif
