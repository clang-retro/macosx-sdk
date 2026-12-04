/*
 * IOBluetoothUIUserLib.h: the C interface of the IOBluetoothUI
 * framework: the device selector, the pairing and the service browser
 * panels.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetoothUI documentation.
 */
#ifndef __IOBLUETOOTHUI_IOBLUETOOTHUIUSERLIB_H__
#define __IOBLUETOOTHUI_IOBLUETOOTHUIUSERLIB_H__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOTypes.h>
#include <IOBluetooth/Bluetooth.h>
#include <IOBluetooth/IOBluetoothUserLib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The device search types are in <IOBluetooth/IOBluetoothUserLib.h>. */

/* The options of the service browser. */
typedef UInt32 IOBluetoothServiceBrowserControllerOptions;
enum {
	kIOBluetoothServiceBrowserControllerOptionsNone = 0L,
	kIOBluetoothServiceBrowserControllerOptionsAutoStartInquiry = (1L << 0),
	kIOBluetoothServiceBrowserControllerOptionsDisconnectWhenDone = (1L << 1)
};

/* The panels of the C interface. */
typedef struct OpaqueIOBluetoothObjectRef *IOBluetoothServiceBrowserControllerRef;
typedef struct OpaqueIOBluetoothObjectRef *IOBluetoothDeviceSelectorControllerRef;
typedef struct OpaqueIOBluetoothObjectRef *IOBluetoothPairingControllerRef;

/* The service browser. */
extern IOReturn IOBluetoothServiceBrowserControllerBrowseDevices(IOBluetoothSDPServiceRecordRef *outRecord,
	IOBluetoothServiceBrowserControllerOptions inOptions);
extern IOBluetoothServiceBrowserControllerRef IOBluetoothServiceBrowserControllerCreate(
	IOBluetoothServiceBrowserControllerOptions inOptions);
extern IOReturn IOBluetoothServiceBrowserControllerDiscover(IOBluetoothServiceBrowserControllerRef browserController,
                                                            IOBluetoothSDPServiceRecordRef *outRecord);
extern IOReturn IOBluetoothServiceBrowserControllerDiscoverWithDeviceAttributes(
	IOBluetoothServiceBrowserControllerRef browserController, IOBluetoothSDPServiceRecordRef *outRecord,
	IOBluetoothDeviceSearchAttributes *deviceAttributes, CFArrayRef serviceArray);
extern void IOBluetoothServiceBrowserControllerSetOptions(IOBluetoothServiceBrowserControllerRef browserController,
                                                          IOBluetoothServiceBrowserControllerOptions inOptions);

/* The device selector. The result is an array of IOBluetoothDeviceRef, or NULL. */
extern IOBluetoothDeviceSelectorControllerRef IOBluetoothGetDeviceSelectorController(void);
extern CFArrayRef IOBluetoothDeviceSelectorRunPanelWithAttributes(IOBluetoothDeviceSelectorControllerRef deviceSelector,
                                                                  IOBluetoothDeviceSearchAttributes *attributes);

/* The pairing panel. */
extern IOBluetoothPairingControllerRef IOBluetoothGetPairingController(void);
extern void IOBluetoothPairingControllerRunPanelWithAttributes(IOBluetoothPairingControllerRef pairingController,
                                                               IOBluetoothDeviceSearchAttributes *attributes);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
/* Tell the user when the computer has no Bluetooth hardware. */
extern IOReturn IOBluetoothValidateHardware(CFStringRef cancelButtonTitle);
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Tell the user when the computer has no Bluetooth hardware, with the text DESCRIPTIONTEXT. */
extern IOReturn IOBluetoothValidateHardwareWithDescription(CFStringRef cancelButtonTitle, CFStringRef descriptionText);
#endif

#ifdef __cplusplus
}
#endif

#endif
