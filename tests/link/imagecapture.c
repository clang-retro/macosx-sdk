/*
 * imagecapture.c: call some Image Capture functions of Carbon, so that
 * the program links against the stubs of ImageCapture (Mac OS X 10.0
 * and later). From Mac OS X 10.4 it also calls the session functions
 * and reads a dictionary key. From Mac OS X 10.5 it also sends a
 * notification and reads the keys of 10.5 and 10.6.
 */
#include <Carbon/Carbon.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	ICAGetDeviceListPB list;
	ICAGetChildCountPB count;

	memset(&list, 0, sizeof list);
	if (ICAGetDeviceList(&list, NULL) != noErr)
		return 0;
	memset(&count, 0, sizeof count);
	count.object = list.object;
	if (ICAGetChildCount(&count, NULL) != noErr)
		return 0;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= MAC_OS_X_VERSION_10_4
	{
		ICAOpenSessionPB open;
		ICACloseSessionPB close;

		memset(&open, 0, sizeof open);
		open.deviceObject = list.object;
		if (ICAOpenSession(&open, NULL) != noErr)
			return 0;
		memset(&close, 0, sizeof close);
		close.sessionID = open.sessionID;
		ICACloseSession(&close, NULL);
		if (kICADeviceNameKey == NULL)
			return 1;
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= MAC_OS_X_VERSION_10_5
	{
		ICASendNotificationPB note;

		memset(&note, 0, sizeof note);
		note.notificationDictionary = CFDictionaryCreateMutable(NULL, 0, NULL, NULL);
		CFDictionarySetValue(note.notificationDictionary, kICAObjectKey, kICARefconKey);
		ICASendNotification(&note);
		CFRelease(note.notificationDictionary);
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= MAC_OS_X_VERSION_10_6
	if (kICAUserAssignedDeviceNameKey == NULL)
		return 1;
#endif
	return 0;
}
