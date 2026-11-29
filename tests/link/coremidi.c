/*
 * coremidi.c: include the CoreMIDI headers and call some of their
 * functions, so that the program links against the stubs of CoreMIDI.
 * It uses only functions of Mac OS X 10.0, except in the block that
 * tests MAC_OS_X_VERSION_MIN_REQUIRED.
 */
#include <CoreMIDI/CoreMIDI.h>

/* Return 0 when the packet list holds the expected packet. */
int main(void)
{
	Byte buf[512];
	MIDIPacketList *list = (MIDIPacketList *)buf;
	MIDIPacket *pkt = MIDIPacketListInit(list);
	const Byte note[3] = {0x90, 60, 100};
	MIDIClientRef client = NULL;
	ItemCount i;

	pkt = MIDIPacketListAdd(list, sizeof buf, pkt, 0, sizeof note, note);
	if (pkt == NULL || list->numPackets != 1 || list->packet[0].data[1] != 60)
		return 1;
	(void)MIDIPacketNext(&list->packet[0]);
	if (MIDIClientCreate(CFSTR("test"), NULL, NULL, &client) != noErr)
		return 0;
	for (i = 0; i < MIDIGetNumberOfSources(); i++) {
		SInt32 id = 0;
		MIDIObjectGetIntegerProperty(MIDIGetSource(i), kMIDIPropertyUniqueID, &id);
	}
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1020
	{
		MIDIThruConnectionParams params;
		MIDIThruConnectionParamsInitialize(&params);
	}
#endif
	MIDIClientDispose(client);
	return 0;
}
