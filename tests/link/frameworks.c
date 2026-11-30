/*
 * frameworks.c: include the headers of the frameworks that come from the
 * Darwin sources, and call one function of each, so that the program
 * links against the stub of each framework.
 */
#include <CoreServices/CoreServices.h>
#include <IOKit/IOKitLib.h>
#include <IOKit/IOCFPlugIn.h>
#include <IOKit/hid/IOHIDLib.h>
#include <IOKit/usb/IOUSBLib.h>
#include <IOKit/pwr_mgt/IOPMLib.h>
#include <IOKit/ps/IOPowerSources.h>
#include <IOKit/serial/IOSerialKeys.h>
#include <IOKit/storage/IOMedia.h>
#include <DiskArbitration/DiskArbitration.h>
#include <SystemConfiguration/SystemConfiguration.h>
#include <Security/Security.h>
#include <DirectoryService/DirectoryService.h>

/* Return 0 when every call gives the expected result. */
int main(void)
{
	mach_port_t master = MACH_PORT_NULL;
	DASessionRef da;
	SCDynamicStoreRef store;
	CFHostRef host;
	tDirReference dir = 0;
	AuthorizationRef auth;

	if (IOMasterPort(MACH_PORT_NULL, &master) != KERN_SUCCESS)
		return 1;
	da = DASessionCreate(kCFAllocatorDefault);
	store = SCDynamicStoreCreate(kCFAllocatorDefault, CFSTR("frameworks"), NULL, NULL);
	host = CFHostCreateWithName(kCFAllocatorDefault, CFSTR("localhost"));
	if (AuthorizationCreate(NULL, kAuthorizationEmptyEnvironment,
	                        kAuthorizationFlagDefaults, &auth) == errAuthorizationSuccess)
		AuthorizationFree(auth, kAuthorizationFlagDefaults);
	if (dsOpenDirService(&dir) == eDSNoErr)
		dsCloseDirService(dir);
	if (CFNotificationCenterGetDistributedCenter() == NULL)
		return 3;
	{
		FSRef ref;
		CFURLRef url = CFURLCreateWithFileSystemPath(kCFAllocatorDefault, CFSTR("/"),
		                                             kCFURLPOSIXPathStyle, true);
		if (url != NULL) {
			(void)CFURLGetFSRef(url, &ref);
			CFRelease(url);
		}
	}
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030
	{
		CFLocaleRef loc = CFLocaleCopyCurrent();
		CFNumberFormatterRef nf = CFNumberFormatterCreate(kCFAllocatorDefault, loc,
		                                                  kCFNumberFormatterDecimalStyle);
		if (nf != NULL)
			CFRelease(nf);
		if (loc != NULL)
			CFRelease(loc);
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		CFAttributedStringRef as = CFAttributedStringCreate(kCFAllocatorDefault,
		                                                    CFSTR("a"), NULL);
		CFCalendarRef cal = CFCalendarCopyCurrent();
		if (as != NULL)
			CFRelease(as);
		if (cal != NULL)
			CFRelease(cal);
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	{
		SCPreferencesRef prefs = SCPreferencesCreate(kCFAllocatorDefault, CFSTR("frameworks"), NULL);
		CFErrorRef err = SCCopyLastError();
		if (err != NULL)
			CFRelease(err);
		if (prefs != NULL) {
			CFArrayRef bonds = SCBondInterfaceCopyAll(prefs);
			CFArrayRef vlans = SCVLANInterfaceCopyAll(prefs);
			if (bonds != NULL)
				CFRelease(bonds);
			if (vlans != NULL)
				CFRelease(vlans);
			CFRelease(prefs);
		}
		(void)kSCEntNetSMB;
		(void)kSCNetworkInterfaceTypeWWAN;
	}
#endif
	if (da) {
		CFURLRef root = CFURLCreateWithFileSystemPath(kCFAllocatorDefault, CFSTR("/"),
		                                              kCFURLPOSIXPathStyle, true);
		DADiskRef disk = root ? DADiskCreateFromVolumePath(kCFAllocatorDefault, da, root) : NULL;
		if (disk != NULL)
			CFRelease(disk);
		if (root != NULL)
			CFRelease(root);
		CFRelease(da);
	}
	if (store) CFRelease(store);
	if (host) CFRelease(host);
	return EndianU32_BtoN(0x01020304) == 0x01020304 ? 0 : 2;
}
