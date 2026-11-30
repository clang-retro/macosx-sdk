/*
 * dvdplayback.c: include the DVD Playback header and call some of its
 * functions, so that the program links against the stubs of DVDPlayback
 * (Mac OS X 10.3 and later).
 */
#include <DVDPlayback/DVDPlayback.h>

/* Print nothing; the function only receives events. */
static void event(DVDEventCode code, UInt32 value1, UInt32 value2, UInt32 refcon)
{
	(void)code;
	(void)value1;
	(void)value2;
	(void)refcon;
}

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	DVDEventCode codes[] = {kDVDEventTitle, kDVDEventPTT};
	DVDEventCallBackRef cb = NULL;
	Boolean has = false;
	UInt16 titles = 0;

	if (DVDInitialize() != noErr)
		return 0;
	DVDRegisterEventCallBack(event, codes, 2, 0, &cb);
	if (DVDHasMedia(&has) == noErr && has)
		DVDGetNumTitles(&titles);
	DVDUnregisterEventCallBack(cb);
	DVDDispose();
	return 0;
}
