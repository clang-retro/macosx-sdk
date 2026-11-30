/*
 * coremidiserver.c: include the CoreMIDIServer headers and call some of
 * the driver functions, so that the program links against the stubs of
 * CoreMIDIServer (Mac OS X 10.0 and later). A real driver is a CFPlugIn
 * that the MIDI server loads.
 */
#include <CoreMIDIServer/CoreMIDIServer.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	MIDIDeviceRef dev = NULL;
	CFRunLoopRef loop = MIDIGetDriverIORunLoop();
	void *ref1, *ref2;

	(void)loop;
	if (MIDIDeviceCreate(NULL, CFSTR("Test"), CFSTR("Test"), CFSTR("Test"), &dev) != noErr)
		return 0;
	MIDIEndpointGetRefCons(NULL, &ref1, &ref2);
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030
	MIDIDeviceDispose(dev);
#endif
	return 0;
}
