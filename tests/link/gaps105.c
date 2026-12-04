/*
 * gaps105.c: call the functions that the headers of Mac OS X 10.5 to
 * 10.7 declare to close the gaps of the parity measurement (the FireWire
 * audio functions of 10.5 and others), so that the program links against
 * the stubs of these frameworks.
 */
#include <FWAUserLib/FWAUserLib.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	FWARef ref = NULL;
	FWAAudioPlugRef plug = NULL;
	FWAMIDIDeviceNubRef nub = NULL;
	UInt32 channel = 0;

	if (FWAOpenLocalWithInterface(0, 0, &ref) != noErr)
		return 0;
	FWAGetIndexedFWAudioPlug(ref, NULL, 0, 0, &plug);
	FWAGetFWAudioPlugChannel(ref, plug, &channel);
	FWACreateFWAudioMIDIDeviceNub(ref, NULL, "nub", 0, "0", "", 0, "", &nub);
	FWADisposeFWAudioMIDIDeviceNub(ref, nub);
	FWAClose(ref);
	return 0;
}
