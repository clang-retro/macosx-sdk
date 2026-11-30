/*
 * IOHIDElement.h: the HID element object of the HID Manager of Mac OS X 10.5.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published HID Manager documentation.
 */
#ifndef _IOKIT_HID_IOHIDELEMENT_H_
#define _IOKIT_HID_IOHIDELEMENT_H_

#include <IOKit/hid/IOHIDBase.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5

__BEGIN_DECLS

CFTypeID IOHIDElementGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDElementRef IOHIDElementCreateWithDictionary(CFAllocatorRef allocator,
                                                 CFDictionaryRef dictionary)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDDeviceRef IOHIDElementGetDevice(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDElementRef IOHIDElementGetParent(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CFArrayRef IOHIDElementGetChildren(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDElementAttach(IOHIDElementRef element, IOHIDElementRef toAttach)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDElementDetach(IOHIDElementRef element, IOHIDElementRef toDetach)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CFArrayRef IOHIDElementCopyAttached(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDElementCookie IOHIDElementGetCookie(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDElementType IOHIDElementGetType(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDElementCollectionType IOHIDElementGetCollectionType(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

uint32_t IOHIDElementGetUsagePage(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

uint32_t IOHIDElementGetUsage(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

Boolean IOHIDElementIsVirtual(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

Boolean IOHIDElementIsRelative(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

Boolean IOHIDElementIsWrapping(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

Boolean IOHIDElementIsArray(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

Boolean IOHIDElementIsNonLinear(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

Boolean IOHIDElementHasPreferredState(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

Boolean IOHIDElementHasNullState(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CFStringRef IOHIDElementGetName(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

uint32_t IOHIDElementGetReportID(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

uint32_t IOHIDElementGetReportSize(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

uint32_t IOHIDElementGetReportCount(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

uint32_t IOHIDElementGetUnit(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

uint32_t IOHIDElementGetUnitExponent(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CFIndex IOHIDElementGetLogicalMin(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CFIndex IOHIDElementGetLogicalMax(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CFIndex IOHIDElementGetPhysicalMin(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CFIndex IOHIDElementGetPhysicalMax(IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CFTypeRef IOHIDElementGetProperty(IOHIDElementRef element, CFStringRef key)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

Boolean IOHIDElementSetProperty(IOHIDElementRef element, CFStringRef key, CFTypeRef property)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

__END_DECLS

#endif /* MAC_OS_X_VERSION_10_5 */

#endif /* _IOKIT_HID_IOHIDELEMENT_H_ */
