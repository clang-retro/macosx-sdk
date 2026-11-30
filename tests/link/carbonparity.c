/*
 * carbonparity.c: call functions of HIToolbox, CarbonCore, Metadata and
 * CFNetwork that the parity work declared, so that the program links
 * against the stubs. The UPP functions of the first Data Browser names
 * and the low-memory functions are in each release. The Text Input
 * Sources, the HIWindow functions, the debugging functions and the
 * proxy functions are only for a deployment target of 10.5 or later.
 */
#include <Carbon/Carbon.h>

/* Compare two items of a Data Browser: the first item is less. */
static Boolean compare_items(ControlRef browser, DataBrowserItemID one, DataBrowserItemID two,
                             DataBrowserPropertyID property)
{
	(void)browser;
	(void)property;
	return one < two;
}

/* Return 0 when every call gives the expected result. */
int main(void)
{
	DataBrowserItemCompareUPP upp = NewDataBrowserCompareUPP(compare_items);
	int fails = 0;

	if (!InvokeDataBrowserCompareUPP(NULL, 1, 2, 0, upp))
		fails++;
	DisposeDataBrowserCompareUPP(upp);
	LMSetROMMapHndl(LMGetROMMapHndl());
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	{
		TISInputSourceRef source = TISCopyCurrentKeyboardInputSource();
		CFArrayRef proxies;
		HIRect bounds;

		if (source != NULL) {
			if (TISGetInputSourceProperty(source, kTISPropertyInputSourceID) == NULL)
				fails++;
			CFRelease(source);
		}
		if (HIWindowGetBounds(NULL, kWindowStructureRgn, kHICoordSpace72DPIGlobal, &bounds) == noErr)
			fails++;
		(void)HIWindowGetCGWindowID(NULL);
		if (HIThemeBeginFocus(NULL, kHIThemeFocusRingOnly, NULL) == noErr)
			(void)HIThemeEndFocus(NULL);
		DebugPrintWindowList();
		proxies = CFNetworkCopyProxiesForURL(NULL, NULL);
		if (proxies != NULL)
			CFRelease(proxies);
		(void)kCFProxyTypeKey;
	}
#endif
	return fails != 0;
}
