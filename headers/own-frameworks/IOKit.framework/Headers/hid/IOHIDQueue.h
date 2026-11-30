/*
 * IOHIDQueue.h: the HID queue object of the HID Manager of Mac OS X 10.5.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published HID Manager documentation.
 */
#ifndef _IOKIT_HID_IOHIDQUEUE_H_
#define _IOKIT_HID_IOHIDQUEUE_H_

#include <IOKit/hid/IOHIDBase.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5

__BEGIN_DECLS

/* A queue of the values of the elements of a device. */
typedef struct __IOHIDQueue * IOHIDQueueRef;

CFTypeID IOHIDQueueGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDQueueRef IOHIDQueueCreate(CFAllocatorRef allocator, IOHIDDeviceRef device, CFIndex depth,
                               IOOptionBits options)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDDeviceRef IOHIDQueueGetDevice(IOHIDQueueRef queue)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CFIndex IOHIDQueueGetDepth(IOHIDQueueRef queue)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDQueueSetDepth(IOHIDQueueRef queue, CFIndex depth)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDQueueAddElement(IOHIDQueueRef queue, IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDQueueRemoveElement(IOHIDQueueRef queue, IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

Boolean IOHIDQueueContainsElement(IOHIDQueueRef queue, IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDQueueStart(IOHIDQueueRef queue)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDQueueStop(IOHIDQueueRef queue)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDQueueScheduleWithRunLoop(IOHIDQueueRef queue, CFRunLoopRef runLoop,
                                   CFStringRef runLoopMode)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDQueueUnscheduleFromRunLoop(IOHIDQueueRef queue, CFRunLoopRef runLoop,
                                     CFStringRef runLoopMode)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDQueueRegisterValueAvailableCallback(IOHIDQueueRef queue, IOHIDCallback callback,
                                              void *context)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDValueRef IOHIDQueueCopyNextValue(IOHIDQueueRef queue)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDValueRef IOHIDQueueCopyNextValueWithTimeout(IOHIDQueueRef queue, CFTimeInterval timeout)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

__END_DECLS

#endif /* MAC_OS_X_VERSION_10_5 */

#endif /* _IOKIT_HID_IOHIDQUEUE_H_ */
