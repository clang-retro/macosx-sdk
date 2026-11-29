/*
 * MacOSX_OALExtensions.h: the Mac OS X extensions of OpenAL (10.5 and later).
 *
 * alBufferDataStatic uses the data of the caller without a copy. The
 * other functions set and get the rendering quality, the channel
 * count and the mixer of the Mac OS X implementation. The names
 * MixerMaxiumumBusses are spelled as the library exports them.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the OpenAL 1.1 specification.
 */
#ifndef __MACOSX_OALEXTENSIONS_H__
#define __MACOSX_OALEXTENSIONS_H__

#include <OpenAL/al.h>
#include <OpenAL/alc.h>

#ifdef __cplusplus
extern "C" {
#endif

extern void alBufferDataStatic(const ALint bid, ALenum format, const ALvoid *data, ALsizei size, ALsizei freq) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern void alMacOSXRenderChannelCount(const ALint value) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern ALint alMacOSXGetRenderChannelCount(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern void alcMacOSXRenderingQuality(const ALint value) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern ALint alcMacOSXGetRenderingQuality(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern void alcMacOSXMixerMaxiumumBusses(const ALint value) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern ALint alcMacOSXGetMixerMaxiumumBusses(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern void alcMacOSXMixerOutputRate(const ALdouble value) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern ALdouble alcMacOSXGetMixerOutputRate(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern ALenum alcASAGetSource(const ALuint property, ALuint source, ALvoid *data, ALuint *dataSize) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern ALenum alcASASetSource(const ALuint property, ALuint source, ALvoid *data, ALuint dataSize) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern ALenum alcASAGetListener(const ALuint property, ALvoid *data, ALuint *dataSize) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern ALenum alcASASetListener(const ALuint property, ALvoid *data, ALuint dataSize) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
