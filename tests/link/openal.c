/*
 * openal.c: include the OpenAL headers and call some of their
 * functions, so that the program links against the stubs of OpenAL.
 * It uses only functions of Mac OS X 10.4, except in the block that
 * tests MAC_OS_X_VERSION_MIN_REQUIRED.
 */
#include <stddef.h>
#include <OpenAL/al.h>
#include <OpenAL/alc.h>
#include <OpenAL/alut.h>
#include <OpenAL/MacOSX_OALExtensions.h>

/* Return 0 when the calls succeed or when there is no audio device. */
int main(void)
{
	ALCdevice *device = alcOpenDevice(NULL);
	ALCcontext *context;
	ALuint source, buffer;
	short pcm[64] = {0};

	if (device == NULL)
		return 0;
	context = alcCreateContext(device, NULL);
	alcMakeContextCurrent(context);
	alGenSources(1, &source);
	alGenBuffers(1, &buffer);
	alBufferData(buffer, AL_FORMAT_MONO16, pcm, sizeof pcm, 22050);
	alSourcei(source, AL_BUFFER, (ALint)buffer);
	alSource3f(source, AL_POSITION, 0, 0, 0);
	alListenerf(AL_GAIN, 1);
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	alSpeedOfSound(343.3f);
	alSource3i(source, AL_POSITION, 0, 0, 0);
	(void)alcMacOSXGetMixerOutputRate();
#endif
	alDeleteSources(1, &source);
	alDeleteBuffers(1, &buffer);
	alcMakeContextCurrent(NULL);
	alcDestroyContext(context);
	alcCloseDevice(device);
	return alGetError() == AL_NO_ERROR ? 0 : 1;
}
