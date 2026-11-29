/*
 * alc.h: the OpenAL context and device interface (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the OpenAL 1.1 specification.
 */
#ifndef __OPENAL_ALC_H__
#define __OPENAL_ALC_H__

#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The types. */
typedef struct ALCdevice_struct ALCdevice;
typedef struct ALCcontext_struct ALCcontext;
typedef char ALCboolean;
typedef char ALCchar;
typedef char ALCbyte;
typedef unsigned char ALCubyte;
typedef short ALCshort;
typedef unsigned short ALCushort;
typedef int ALCint;
typedef unsigned int ALCuint;
typedef int ALCsizei;
typedef int ALCenum;
typedef float ALCfloat;
typedef double ALCdouble;
typedef void ALCvoid;

/* The values. */
#define ALC_FALSE 0
#define ALC_TRUE 1
#define ALC_FREQUENCY 0x1007
#define ALC_REFRESH 0x1008
#define ALC_SYNC 0x1009
#define ALC_MONO_SOURCES 0x1010
#define ALC_STEREO_SOURCES 0x1011
#define ALC_NO_ERROR 0
#define ALC_INVALID_DEVICE 0xA001
#define ALC_INVALID_CONTEXT 0xA002
#define ALC_INVALID_ENUM 0xA003
#define ALC_INVALID_VALUE 0xA004
#define ALC_OUT_OF_MEMORY 0xA005
#define ALC_MAJOR_VERSION 0x1000
#define ALC_MINOR_VERSION 0x1001
#define ALC_ATTRIBUTES_SIZE 0x1002
#define ALC_ALL_ATTRIBUTES 0x1003
#define ALC_DEFAULT_DEVICE_SPECIFIER 0x1004
#define ALC_DEVICE_SPECIFIER 0x1005
#define ALC_EXTENSIONS 0x1006
#define ALC_CAPTURE_DEVICE_SPECIFIER 0x310
#define ALC_CAPTURE_DEFAULT_DEVICE_SPECIFIER 0x311
#define ALC_CAPTURE_SAMPLES 0x312

/* Contexts. */
extern ALCcontext * alcCreateContext(ALCdevice *device, const ALCint *attrlist);
extern ALCboolean alcMakeContextCurrent(ALCcontext *context);
extern void alcProcessContext(ALCcontext *context);
extern void alcSuspendContext(ALCcontext *context);
extern void alcDestroyContext(ALCcontext *context);
extern ALCcontext * alcGetCurrentContext(void);
extern ALCdevice * alcGetContextsDevice(ALCcontext *context);

/* Devices. */
extern ALCdevice * alcOpenDevice(const ALCchar *devicename);
extern ALCboolean alcCloseDevice(ALCdevice *device);
extern ALCenum alcGetError(ALCdevice *device);
extern ALCboolean alcIsExtensionPresent(ALCdevice *device, const ALCchar *extname);
extern void * alcGetProcAddress(ALCdevice *device, const ALCchar *funcname);
extern ALCenum alcGetEnumValue(ALCdevice *device, const ALCchar *enumname);
extern const ALCchar * alcGetString(ALCdevice *device, ALCenum param);
extern void alcGetIntegerv(ALCdevice *device, ALCenum param, ALCsizei size, ALCint *data);

/* Capture (10.5 and later). */
extern ALCdevice * alcCaptureOpenDevice(const ALCchar *devicename, ALCuint frequency, ALCenum format, ALCsizei buffersize) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern ALCboolean alcCaptureCloseDevice(ALCdevice *device) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern void alcCaptureStart(ALCdevice *device) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern void alcCaptureStop(ALCdevice *device) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern void alcCaptureSamples(ALCdevice *device, ALCvoid *buffer, ALCsizei samples) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
