/*
 * IOHIDTransaction.h: the HID transaction object of the HID Manager of
 * Mac OS X 10.5. A transaction gets or sets the values of a set of
 * elements in one operation.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published HID Manager documentation.
 */
#ifndef _IOKIT_HID_IOHIDTRANSACTION_H_
#define _IOKIT_HID_IOHIDTRANSACTION_H_

#include <IOKit/hid/IOHIDBase.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5

__BEGIN_DECLS

/* The direction of a transaction. */
enum {
    kIOHIDTransactionDirectionTypeInput,
    kIOHIDTransactionDirectionTypeOutput
};
typedef uint32_t IOHIDTransactionDirectionType;

/* An option of IOHIDTransactionSetValue and IOHIDTransactionGetValue:
   use the default value of an output element. */
enum {
    kIOHIDTransactionOptionDefaultOutputValue = 0x0001
};

/* A transaction on the elements of a device. */
typedef struct __IOHIDTransaction * IOHIDTransactionRef;

CFTypeID IOHIDTransactionGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDTransactionRef IOHIDTransactionCreate(CFAllocatorRef allocator, IOHIDDeviceRef device,
                                           IOHIDTransactionDirectionType direction,
                                           IOOptionBits options)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDDeviceRef IOHIDTransactionGetDevice(IOHIDTransactionRef transaction)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDTransactionDirectionType IOHIDTransactionGetDirection(IOHIDTransactionRef transaction)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDTransactionSetDirection(IOHIDTransactionRef transaction,
                                  IOHIDTransactionDirectionType direction)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDTransactionAddElement(IOHIDTransactionRef transaction, IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDTransactionRemoveElement(IOHIDTransactionRef transaction, IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

Boolean IOHIDTransactionContainsElement(IOHIDTransactionRef transaction, IOHIDElementRef element)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDTransactionScheduleWithRunLoop(IOHIDTransactionRef transaction, CFRunLoopRef runLoop,
                                         CFStringRef runLoopMode)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDTransactionUnscheduleFromRunLoop(IOHIDTransactionRef transaction,
                                           CFRunLoopRef runLoop, CFStringRef runLoopMode)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDTransactionSetValue(IOHIDTransactionRef transaction, IOHIDElementRef element,
                              IOHIDValueRef value, IOOptionBits options)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOHIDValueRef IOHIDTransactionGetValue(IOHIDTransactionRef transaction, IOHIDElementRef element,
                                       IOOptionBits options)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDTransactionCommit(IOHIDTransactionRef transaction)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

IOReturn IOHIDTransactionCommitWithCallback(IOHIDTransactionRef transaction,
                                            CFTimeInterval timeout, IOHIDCallback callback,
                                            void *context)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

void IOHIDTransactionClear(IOHIDTransactionRef transaction)
    AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

__END_DECLS

#endif /* MAC_OS_X_VERSION_10_5 */

#endif /* _IOKIT_HID_IOHIDTRANSACTION_H_ */
