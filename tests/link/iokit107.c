/*
 * iokit107.c: use the IOKit interfaces of Mac OS X 10.6 and 10.7 (the
 * registry entry IDs, the power assertions, the system load advisory,
 * the power sources, the kext manager and the HID functions), so that
 * the program links against the stubs of IOKit.
 */
#include <IOKit/IOKitLib.h>
#include <IOKit/pwr_mgt/IOPMLib.h>
#include <IOKit/ps/IOPowerSources.h>
#include <IOKit/kext/KextManager.h>
#include <IOKit/hidsystem/IOHIDLib.h>
#include <IOKit/hid/IOHIDLib.h>
#include <IOKit/graphics/IOGraphicsLib.h>

/* Call the new functions of IOKit. */
int main(void)
{
	uint64_t id = 0;
	IOPMAssertionID assertion = 0;
	bool locked = false;

	(void)IORegistryEntryGetRegistryEntryID(MACH_PORT_NULL, &id);
	(void)IORegistryEntryIDMatching(id);
	(void)IOObjectGetKernelRetainCount(MACH_PORT_NULL);
	(void)IOObjectGetUserRetainCount(MACH_PORT_NULL);
	(void)IOPMAssertionCreateWithName(kIOPMAssertionTypePreventUserIdleSystemSleep,
	    kIOPMAssertionLevelOn, CFSTR("test"), &assertion);
	(void)IOGetSystemLoadAdvisory();
	(void)IOCopySystemLoadAdvisoryDetailed();
	(void)IOPSGetBatteryWarningLevel();
	(void)IOPSCopyExternalPowerAdapterDetails();
	(void)KextManagerLoadKextWithIdentifier(CFSTR("org.example.kext"), NULL);
	(void)KextManagerLoadKextWithURL(NULL, NULL);
	(void)IOHIDGetModifierLockState(MACH_PORT_NULL, 1, &locked);
	(void)IOHIDSetModifierLockState(MACH_PORT_NULL, 1, locked);
	(void)IOHIDDeviceGetService(NULL);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	(void)IOPMAssertionCreateWithDescription(kIOPMAssertionTypeNoDisplaySleep, CFSTR("test"),
	    NULL, NULL, NULL, 10.0, kIOPMAssertionTimeoutActionRelease, &assertion);
	(void)IOPMAssertionCreateWithProperties(NULL, &assertion);
	IOPMAssertionRetain(assertion);
	(void)IOPMAssertionCopyProperties(assertion);
	(void)IOPMAssertionSetProperty(assertion, kIOPMAssertionNameKey, CFSTR("test"));
	(void)IOPSGetTimeRemainingEstimate();
	(void)IOPSGetProvidingPowerSourceType(NULL);
	(void)KextManagerUnloadKextWithIdentifier(CFSTR("org.example.kext"));
	(void)KextManagerCopyLoadedKextInfo(NULL, NULL);
	IOHIDManagerSaveToPropertyDomain(NULL, kCFPreferencesCurrentApplication,
	    kCFPreferencesCurrentUser, kCFPreferencesCurrentHost, kIOHIDManagerOptionNone);
	(void)IODisplayForFramebuffer(MACH_PORT_NULL, 0);
#endif
	(void)IOPMAssertionRelease(assertion);
	return 0;
}
