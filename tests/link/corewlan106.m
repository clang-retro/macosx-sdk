/*
 * corewlan106.m: use the Core WLAN interfaces of Mac OS X 10.6 and
 * 10.7 (the interface, its configuration, the networks, the profiles,
 * the keys and, on 10.7, the channels and the keychain functions), so
 * that the program links against the stubs of Core WLAN.
 */
#import <Foundation/Foundation.h>
#import <CoreWLAN/CoreWLAN.h>

/* Send messages to the classes and read the constants. */
int main(void)
{
	CWInterface *interface = [CWInterface interface];
	NSString *keys[] = {
		kCWErrorDomain, kCWSSIDDidChangeNotification, kCWScanKeySSID,
		kCWAssocKeyPassphrase, kCWIBSSKeyChannel
	};
	NSError *error = nil;

	(void)keys;
	(void)[interface ssid];
	(void)[interface configuration];
	(void)[interface scanForNetworksWithParameters:nil error:&error];
	(void)[CWWirelessProfile profile];
	(void)[CW8021XProfile allUser8021XProfiles];
	(void)[CWNetwork class];
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	{
		NSString *keys107[] = {
			CWErrorDomain, CWLinkQualityDidChangeNotification,
			CWLinkQualityNotificationRSSIKey
		};
		CFStringRef password = NULL;

		(void)keys107;
		(void)[CWInterface interfaceNames];
		(void)[interface scanForNetworksWithName:nil error:&error];
		(void)[[CWMutableConfiguration configuration] networkProfiles];
		(void)[CWMutableNetworkProfile networkProfile];
		(void)[CWChannel class];
		(void)CWKeychainCopyPassword(NULL, &password);
		(void)CoreWLANFrameworkVersionNumber;
	}
#endif
	return 0;
}
