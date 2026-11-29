/*
 * audiounit.c: include the AudioUnit headers and open the default
 * output unit, so that the program links against the stubs of
 * AudioUnit. It uses the functions of Mac OS X 10.2 and later only in
 * the block that tests MAC_OS_X_VERSION_MIN_REQUIRED.
 */
#include <AudioUnit/AudioUnit.h>

/* Return 0 when the calls succeed or when there is no output unit. */
int main(void)
{
	ComponentDescription desc = {kAudioUnitType_Output, kAudioUnitSubType_DefaultOutput,
		kAudioUnitManufacturer_Apple, 0, 0};
	Component comp = FindNextComponent(NULL, &desc);
	AudioUnit unit;

	if (comp == NULL || OpenAComponent(comp, &unit) != noErr)
		return 0;
	if (AudioUnitInitialize(unit) == noErr) {
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1020
		AudioStreamBasicDescription format;
		UInt32 size = sizeof format;
		AudioUnitGetProperty(unit, kAudioUnitProperty_StreamFormat, kAudioUnitScope_Input, 0,
			&format, &size);
#endif
		AudioOutputUnitStop(unit);
		AudioUnitUninitialize(unit);
	}
	CloseComponent(unit);
	return 0;
}
