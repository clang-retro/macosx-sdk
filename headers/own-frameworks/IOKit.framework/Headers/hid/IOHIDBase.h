/*
 * IOHIDBase.h: the basic types of the HID Manager of Mac OS X 10.5:
 * the device, element and value references and the callback types.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published HID Manager documentation.
 */
#ifndef _IOKIT_HID_IOHIDBASE_H_
#define _IOKIT_HID_IOHIDBASE_H_

#include <AvailabilityMacros.h>
#include <sys/cdefs.h>
#include <stdint.h>
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOTypes.h>
#include <IOKit/IOReturn.h>
#include <IOKit/hid/IOHIDKeys.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5

__BEGIN_DECLS

/* A HID device. */
typedef struct __IOHIDDevice * IOHIDDeviceRef;

/* An element (a control or a collection) of a HID device. */
typedef struct __IOHIDElement * IOHIDElementRef;

/* The value of an element at one time. */
typedef struct __IOHIDValue * IOHIDValueRef;

/* Tells that an operation is complete. */
typedef void (*IOHIDCallback)(void *context, IOReturn result, void *sender);

/* Gives a report that a device sent. */
typedef void (*IOHIDReportCallback)(void *context, IOReturn result, void *sender,
                                    IOHIDReportType type, uint32_t reportID,
                                    uint8_t *report, CFIndex reportLength);

/* Gives a value of an element. */
typedef void (*IOHIDValueCallback)(void *context, IOReturn result, void *sender,
                                   IOHIDValueRef value);

/* Gives the values of a set of elements (element to value). */
typedef void (*IOHIDValueMultipleCallback)(void *context, IOReturn result, void *sender,
                                           CFDictionaryRef multiple);

/* Tells that a device was found or removed. */
typedef void (*IOHIDDeviceCallback)(void *context, IOReturn result, void *sender,
                                    IOHIDDeviceRef device);

__END_DECLS

#endif /* MAC_OS_X_VERSION_10_5 */

#endif /* _IOKIT_HID_IOHIDBASE_H_ */
