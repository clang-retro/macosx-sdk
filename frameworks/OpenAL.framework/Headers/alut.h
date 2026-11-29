/*
 * alut.h: the OpenAL utility functions of Mac OS X.
 *
 * alutInit opens the default device and makes a context current.
 * alutExit destroys them. The WAV functions read a WAV file or a WAV
 * image in memory. alutUnloadWAV releases the data.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the OpenAL 1.1 specification.
 */
#ifndef __OPENAL_ALUT_H__
#define __OPENAL_ALUT_H__

#include <OpenAL/al.h>
#include <OpenAL/alc.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void alutInit(ALint *argc, ALbyte **argv);
extern void alutExit(void);
extern void alutLoadWAVFile(ALbyte *file, ALenum *format, ALvoid **data, ALsizei *size, ALsizei *freq);
extern void alutLoadWAVMemory(ALbyte *memory, ALenum *format, ALvoid **data, ALsizei *size, ALsizei *freq);
extern void alutUnloadWAV(ALenum format, ALvoid *data, ALsizei size, ALsizei freq);

#ifdef __cplusplus
}
#endif

#endif
