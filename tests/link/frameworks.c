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
	if (da) CFRelease(da);
	if (store) CFRelease(store);
	if (host) CFRelease(host);
	return EndianU32_BtoN(0x01020304) == 0x01020304 ? 0 : 2;
}
