/*
 * IOHIDManager.h: the HID Manager object of Mac OS X 10.5. It finds the
 * HID devices that match a description and gives their input.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published HID Manager documentation.
 */
#ifndef _IOKIT_HID_IOHIDMANAGER_H_
#define _IOKIT_HID_IOHIDMANAGER_H_

#include <IOKit/hid/IOHIDBase.h>
#include <IOKit/hid/IOHIDDevice.h>
#include <IOKit/hid/IOHIDElement.h>
#include <IOKit/hid/IOHIDValue.h>
#include <IOKit/hid/IOHIDQueue.h>
#include <IOKit/hid/IOHIDTransaction.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5

__BEGIN_DECLS

/* A HID Manager. */
typedef struct __IOHIDManager * IOHIDManagerRef;

CFTypeID IOHIDManagerGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDManagerRef IOHIDManagerCreate(CFAllocatorRef allocator, IOOptionBits options)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDManagerOpen(IOHIDManagerRef manager, IOOptionBits options)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDManagerClose(IOHIDManagerRef manager, IOOptionBits options)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CFTypeRef IOHIDManagerGetProperty(IOHIDManagerRef manager, CFStringRef key)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

Boolean IOHIDManagerSetProperty(IOHIDManagerRef manager, CFStringRef key, CFTypeRef value)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDManagerScheduleWithRunLoop(IOHIDManagerRef manager, CFRunLoopRef runLoop,
                                     CFStringRef runLoopMode)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDManagerUnscheduleFromRunLoop(IOHIDManagerRef manager, CFRunLoopRef runLoop,
                                       CFStringRef runLoopMode)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDManagerSetDeviceMatching(IOHIDManagerRef manager, CFDictionaryRef matching)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDManagerSetDeviceMatchingMultiple(IOHIDManagerRef manager, CFArrayRef multiple)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CFSetRef IOHIDManagerCopyDevices(IOHIDManagerRef manager)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDManagerRegisterDeviceMatchingCallback(IOHIDManagerRef manager,
                                                IOHIDDeviceCallback callback, void *context)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDManagerRegisterDeviceRemovalCallback(IOHIDManagerRef manager,
                                               IOHIDDeviceCallback callback, void *context)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDManagerRegisterInputReportCallback(IOHIDManagerRef manager,
                                             IOHIDReportCallback callback, void *context)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDManagerRegisterInputValueCallback(IOHIDManagerRef manager,
                                            IOHIDValueCallback callback, void *context)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDManagerSetInputValueMatching(IOHIDManagerRef manager, CFDictionaryRef matching)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDManagerSetInputValueMatchingMultiple(IOHIDManagerRef manager, CFArrayRef multiple)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The options of a HID manager for its persistent properties. */
enum {
    kIOHIDManagerOptionNone                   = 0x0,
    kIOHIDManagerOptionUsePersistentProperties = 0x1,
    kIOHIDManagerOptionDoNotLoadProperties    = 0x2,
    kIOHIDManagerOptionDoNotSaveProperties    = 0x4
};
typedef uint32_t IOHIDManagerOptions;

/* Save the properties of the manager MANAGER and of its devices to the
 * preferences domain of APPLICATIONID, USERNAME and HOSTNAME. */
void IOHIDManagerSaveToPropertyDomain(IOHIDManagerRef manager, CFStringRef applicationID,
                                      CFStringRef userName, CFStringRef hostName,
                                      IOOptionBits options)
    AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

__END_DECLS

#endif /* MAC_OS_X_VERSION_10_5 */

#endif /* _IOKIT_HID_IOHIDMANAGER_H_ */
