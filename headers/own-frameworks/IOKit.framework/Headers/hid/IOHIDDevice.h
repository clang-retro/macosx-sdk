/*
 * IOHIDDevice.h: the HID device object of the HID Manager of Mac OS X 10.5.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published HID Manager documentation.
 */
#ifndef _IOKIT_HID_IOHIDDEVICE_H_
#define _IOKIT_HID_IOHIDDEVICE_H_

#include <IOKit/hid/IOHIDBase.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5

__BEGIN_DECLS

CFTypeID IOHIDDeviceGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDDeviceRef IOHIDDeviceCreate(CFAllocatorRef allocator, io_service_t service)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDDeviceOpen(IOHIDDeviceRef device, IOOptionBits options)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDDeviceClose(IOHIDDeviceRef device, IOOptionBits options)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

Boolean IOHIDDeviceConformsTo(IOHIDDeviceRef device, uint32_t usagePage, uint32_t usage)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CFTypeRef IOHIDDeviceGetProperty(IOHIDDeviceRef device, CFStringRef key)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

Boolean IOHIDDeviceSetProperty(IOHIDDeviceRef device, CFStringRef key, CFTypeRef property)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CFArrayRef IOHIDDeviceCopyMatchingElements(IOHIDDeviceRef device, CFDictionaryRef matching,
                                           IOOptionBits options)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDDeviceScheduleWithRunLoop(IOHIDDeviceRef device, CFRunLoopRef runLoop,
                                    CFStringRef runLoopMode)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDDeviceUnscheduleFromRunLoop(IOHIDDeviceRef device, CFRunLoopRef runLoop,
                                      CFStringRef runLoopMode)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDDeviceRegisterRemovalCallback(IOHIDDeviceRef device, IOHIDCallback callback,
                                        void *context)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDDeviceRegisterInputValueCallback(IOHIDDeviceRef device, IOHIDValueCallback callback,
                                           void *context)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDDeviceRegisterInputReportCallback(IOHIDDeviceRef device, uint8_t *report,
                                            CFIndex reportLength, IOHIDReportCallback callback,
                                            void *context)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDDeviceSetInputValueMatching(IOHIDDeviceRef device, CFDictionaryRef matching)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDDeviceSetInputValueMatchingMultiple(IOHIDDeviceRef device, CFArrayRef multiple)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDDeviceSetValue(IOHIDDeviceRef device, IOHIDElementRef element, IOHIDValueRef value)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDDeviceSetValueMultiple(IOHIDDeviceRef device, CFDictionaryRef multiple)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDDeviceSetValueWithCallback(IOHIDDeviceRef device, IOHIDElementRef element,
                                         IOHIDValueRef value, CFTimeInterval timeout,
                                         IOHIDValueCallback callback, void *context)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDDeviceSetValueMultipleWithCallback(IOHIDDeviceRef device, CFDictionaryRef multiple,
                                                 CFTimeInterval timeout,
                                                 IOHIDValueMultipleCallback callback,
                                                 void *context)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDDeviceGetValue(IOHIDDeviceRef device, IOHIDElementRef element,
                             IOHIDValueRef *pValue)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDDeviceCopyValueMultiple(IOHIDDeviceRef device, CFArrayRef elements,
                                      CFDictionaryRef *pMultiple)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDDeviceGetValueWithCallback(IOHIDDeviceRef device, IOHIDElementRef element,
                                         IOHIDValueRef *pValue, CFTimeInterval timeout,
                                         IOHIDValueCallback callback, void *context)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDDeviceCopyValueMultipleWithCallback(IOHIDDeviceRef device, CFArrayRef elements,
                                                  CFDictionaryRef *pMultiple,
                                                  CFTimeInterval timeout,
                                                  IOHIDValueMultipleCallback callback,
                                                  void *context)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDDeviceSetReport(IOHIDDeviceRef device, IOHIDReportType reportType,
                              CFIndex reportID, const uint8_t *report, CFIndex reportLength)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDDeviceSetReportWithCallback(IOHIDDeviceRef device, IOHIDReportType reportType,
                                          CFIndex reportID, const uint8_t *report,
                                          CFIndex reportLength, CFTimeInterval timeout,
                                          IOHIDReportCallback callback, void *context)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDDeviceGetReport(IOHIDDeviceRef device, IOHIDReportType reportType,
                              CFIndex reportID, uint8_t *report, CFIndex *pReportLength)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDDeviceGetReportWithCallback(IOHIDDeviceRef device, IOHIDReportType reportType,
                                          CFIndex reportID, uint8_t *report,
                                          CFIndex *pReportLength, CFTimeInterval timeout,
                                          IOHIDReportCallback callback, void *context)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Give the IOService object of the device DEVICE. */
io_service_t IOHIDDeviceGetService(IOHIDDeviceRef device)
    AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

__END_DECLS

#endif /* MAC_OS_X_VERSION_10_5 */

#endif /* _IOKIT_HID_IOHIDDEVICE_H_ */
