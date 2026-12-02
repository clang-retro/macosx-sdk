/*
 * coreservices107.c: use the CoreServices interfaces of Mac OS X 10.6
 * and 10.7 (the system proxy settings, the metadata items and labels,
 * the FSEvents dispatch queue and the disk space recovery), so that the
 * program links against the stubs of CoreServices.
 */
#include <CoreServices/CoreServices.h>

/* Call the new functions and read the new constants. */
int main(void)
{
	CFDictionaryRef proxies = CFNetworkCopySystemProxySettings();
	CFStringRef keys[] = {
		kCFNetworkProxiesHTTPProxy, kCFURLErrorFailingURLErrorKey,
		kMDItemPixelCount, kMDQueryScopeComputerIndexed, kLSSharedFileListLoginItemHidden
	};
	CFTypeID types[] = { SKIndexGetTypeID(), SKSummaryGetTypeID() };

	(void)proxies;
	(void)keys;
	(void)types;
	(void)MDItemCreateWithURL(NULL, NULL);
	FSEventStreamSetDispatchQueue(NULL, NULL);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	{
		CFStringRef keys107[] = {
			kCFStreamNetworkServiceType, kCFHTTPAuthenticationSchemeNegotiate2,
			kCFProxyTypeAutoConfigurationJavaScript, kMDItemDateAdded, kMDLabelDisplayName
		};

		(void)keys107;
		(void)MDLabelGetTypeID();
		(void)MDItemsCreateWithURLs(NULL, NULL);
		(void)CSDiskSpaceGetRecoveryEstimate(NULL);
	}
#endif
	return 0;
}
