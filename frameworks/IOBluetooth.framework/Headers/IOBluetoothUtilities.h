/*
 * IOBluetoothUtilities.h: the helper functions of the IOBluetooth
 * framework: device address strings, packing of data and counts of
 * HID devices.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#ifndef __IOBLUETOOTH_IOBLUETOOTHUTILITIES_H__
#define __IOBLUETOOTH_IOBLUETOOTHUTILITIES_H__

#include <AvailabilityMacros.h>
#include <stdarg.h>
#include <CoreFoundation/CoreFoundation.h>
#include <IOBluetooth/Bluetooth.h>

#ifdef __OBJC__
@class NSString;
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifdef __OBJC__
/* Make a string "xx-xx-xx-xx-xx-xx" from a device address, and back. */
extern NSString *IOBluetoothNSStringFromDeviceAddress(const BluetoothDeviceAddress *deviceAddress);
extern IOReturn IOBluetoothNSStringToDeviceAddress(NSString *inNameString, BluetoothDeviceAddress *outDeviceAddress);
/* Tell if a file has data for a personal information manager (vCard, vCalendar). */
extern Boolean IOBluetoothIsFileAppleDesignatedPIMData(NSString *inFileName);
/* Return a file name that is not used in the folder inPath. */
extern NSString *IOBluetoothGetUniqueFileNameAndPath(NSString *inName, NSString *inPath);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Start the hands-free agent for the device with the address
 * DEVICEADDRESSSTRING. */
extern Boolean IOBluetoothLaunchHandsFreeAgent(NSString *deviceAddressString) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern CFStringRef IOBluetoothCFStringFromDeviceAddress(const BluetoothDeviceAddress *deviceAddress);
extern IOReturn IOBluetoothCFStringToDeviceAddress(CFStringRef inNameString, BluetoothDeviceAddress *outDeviceAddress);
extern Boolean IOBluetoothIsFileAppleDesignatedPIMDataAtCFStringPath(CFStringRef inFileName);
extern CFStringRef IOBluetoothGetUniqueFileNameAndWithCFStringPath(CFStringRef inName, CFStringRef inPath);
#endif

/* Pack values into a buffer, and unpack them, with a format string. */
extern long IOBluetoothPackData(void *ioBuffer, const char *inFormat, ...);
extern long IOBluetoothPackDataList(void *ioBuffer, const char *inFormat, va_list inArgs);
extern long IOBluetoothUnpackData(long inBufferSize, const void *inBuffer, const char *inFormat, ...);
extern long IOBluetoothUnpackDataList(long inBufferSize, const void *inBuffer, const char *inFormat, va_list inArgs);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The old names of the pack and unpack functions. Use the names with
 * the IOBluetooth prefix. */
extern long PackData(void *ioBuffer, const char *inFormat, ...) DEPRECATED_IN_MAC_OS_X_VERSION_10_5_AND_LATER;
extern long PackDataList(void *ioBuffer, const char *inFormat, va_list inArgs)
    DEPRECATED_IN_MAC_OS_X_VERSION_10_5_AND_LATER;
extern long UnpackData(long inBufferSize, const void *inBuffer, const char *inFormat, ...)
    DEPRECATED_IN_MAC_OS_X_VERSION_10_5_AND_LATER;
extern long UnpackDataList(long inBufferSize, const void *inBuffer, const char *inFormat, va_list inArgs)
    DEPRECATED_IN_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
/* The number of IORegistry entries of a class, and of HID devices. */
extern int IOBluetoothFindNumberOfRegistryEntriesOfClassName(const char *deviceType);
extern int IOBluetoothNumberOfAvailableHIDDevices(void);
extern int IOBluetoothNumberOfPointingHIDDevices(void);
extern int IOBluetoothNumberOfKeyboardHIDDevices(void);
extern int IOBluetoothNumberOfTabletHIDDevices(void);
#endif

#ifdef __cplusplus
}
#endif

#endif
