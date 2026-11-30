/*
 * IOHIDValue.h: the HID value object of the HID Manager of Mac OS X 10.5.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published HID Manager documentation.
 */
#ifndef _IOKIT_HID_IOHIDVALUE_H_
#define _IOKIT_HID_IOHIDVALUE_H_

#include <IOKit/hid/IOHIDBase.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5

__BEGIN_DECLS

/* How IOHIDValueGetScaledValue scales a value. */
enum {
    kIOHIDValueScaleTypeCalibrated,
    kIOHIDValueScaleTypePhysical
};
typedef uint32_t IOHIDValueScaleType;

CFTypeID IOHIDValueGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDValueRef IOHIDValueCreateWithIntegerValue(CFAllocatorRef allocator, IOHIDElementRef element,
                                               uint64_t timeStamp, CFIndex value)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDValueRef IOHIDValueCreateWithBytes(CFAllocatorRef allocator, IOHIDElementRef element,
                                        uint64_t timeStamp, const uint8_t *bytes,
                                        CFIndex length)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDValueRef IOHIDValueCreateWithBytesNoCopy(CFAllocatorRef allocator, IOHIDElementRef element,
                                              uint64_t timeStamp, const uint8_t *bytes,
                                              CFIndex length)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDElementRef IOHIDValueGetElement(IOHIDValueRef value)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

uint64_t IOHIDValueGetTimeStamp(IOHIDValueRef value)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CFIndex IOHIDValueGetLength(IOHIDValueRef value)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

const uint8_t *IOHIDValueGetBytePtr(IOHIDValueRef value)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CFIndex IOHIDValueGetIntegerValue(IOHIDValueRef value)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

double_t IOHIDValueGetScaledValue(IOHIDValueRef value, IOHIDValueScaleType type)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

__END_DECLS

#endif /* MAC_OS_X_VERSION_10_5 */

#endif /* _IOKIT_HID_IOHIDVALUE_H_ */
