/*
 * imagecapture.c: call some Image Capture functions of Carbon, so that
 * the program links against the stubs of ImageCapture (Mac OS X 10.0
 * and later).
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
	return 0;
}
