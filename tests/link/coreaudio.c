/*
 * coreaudio.c: include the CoreAudio headers and call some of their
 * functions, so that the program links against the stubs of CoreAudio.
 * It uses only functions of Mac OS X 10.0, except in the block that
 * tests MAC_OS_X_VERSION_MIN_REQUIRED.
 */
#include <CoreAudio/CoreAudio.h>

/* Return 0 when the calls succeed or when there is no output device. */
int main(void)
{
	AudioDeviceID device = kAudioDeviceUnknown;
	UInt32 size = sizeof device;
	AudioStreamBasicDescription format;
	UInt64 now = AudioGetCurrentHostTime();

	if (AudioConvertNanosToHostTime(AudioConvertHostTimeToNanos(now)) == 0 && now != 0)
		return 1;
	if (AudioHardwareGetProperty(kAudioHardwarePropertyDefaultOutputDevice, &size, &device) != noErr ||
	    device == kAudioDeviceUnknown)
		return 0;
	size = sizeof format;
	AudioDeviceGetProperty(device, 0, false, kAudioDevicePropertyStreamFormat, &size, &format);
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		AudioObjectPropertyAddress addr = {kAudioDevicePropertyNominalSampleRate,
			kAudioObjectPropertyScopeGlobal, kAudioObjectPropertyElementMaster};
		Float64 rate = 0;
		size = sizeof rate;
		AudioObjectGetPropertyData(device, &addr, 0, NULL, &size, &rate);
	}
#endif
	return 0;
}
