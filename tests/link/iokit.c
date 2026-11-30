/*
 * iokit.c: include the IOKit headers and call a few functions of each
 * part, so that the program links against the stubs of IOKit: the MIG
 * interface of iokitmig.h, the event status functions, the CF
 * serializer, and on later releases the class functions of Mac OS X
 * 10.4 and the HID Manager, user client and power assertion functions
 * of Mac OS X 10.5.
 */
#include <stddef.h>
#include <IOKit/IOKitLib.h>
#include <IOKit/iokitmig.h>
#include <IOKit/IOCFSerialize.h>
#include <IOKit/IOCFUnserialize.h>
#include <IOKit/IODataQueueClient.h>
#include <IOKit/hid/IOHIDLib.h>
#include <IOKit/hidsystem/event_status_driver.h>
#include <IOKit/pwr_mgt/IOPMLib.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	mach_port_t master = MACH_PORT_NULL;
	io_iterator_t iter = 0;
	io_name_t name;
	NXEventHandle events;
	CFDataRef data;

	if (IOMasterPort(MACH_PORT_NULL, &master) != KERN_SUCCESS)
		return 0;
#if !__LP64__
	/* The MIG routines are not in the x86_64 library of Mac OS X 10.6. */
	(void)io_object_get_class(master, name);
	(void)io_service_get_matching_services(master, "<dict/>", &iter);
#else
	(void)name;
	(void)iter;
#endif
	events = NXOpenEventStatus();
	if (events) {
		(void)NXKeyRepeatInterval(events);
		NXCloseEventStatus(events);
	}
	data = IOCFSerialize(kCFBooleanTrue, 0);
	if (data) {
		(void)IOCFUnserialize((const char *)CFDataGetBytePtr(data), NULL, 0, NULL);
		CFRelease(data);
	}
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		CFStringRef cls = IOObjectCopyClass(iter);
		if (cls) {
			CFStringRef super = IOObjectCopySuperclassForClass(cls);
			if (super)
				CFRelease(super);
			CFRelease(cls);
		}
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	{
		IOHIDManagerRef manager = IOHIDManagerCreate(kCFAllocatorDefault, kIOHIDOptionsTypeNone);
		IOPMAssertionID assertion;
		uint64_t out = 0;
		uint32_t outCnt = 1;

		if (manager) {
			IOHIDManagerSetDeviceMatching(manager, NULL);
			CFRelease(manager);
		}
		if (IOPMAssertionCreate(kIOPMAssertionTypeNoIdleSleep, kIOPMAssertionLevelOn,
		                        &assertion) == kIOReturnSuccess)
			IOPMAssertionRelease(assertion);
		(void)IOConnectCallScalarMethod(MACH_PORT_NULL, 0, NULL, 0, &out, &outCnt);
	}
#endif
	if (iter)
		IOObjectRelease(iter);
	return 0;
}
