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

/* The options of a device search. */
typedef UInt32 IOBluetoothDeviceSearchOptions;
enum {
	kSearchOptionsNone = 0,
	kSearchOptionsAlwaysStartInquiry = (1L << 0),
	kSearchOptionsDiscardCachedResults = (1L << 1)
};

/* The attributes of one device that a search looks for. */
typedef struct IOBluetoothDeviceSearchDeviceAttributes {
	BluetoothDeviceAddress address;
	BluetoothDeviceName name;
	BluetoothServiceClassMajor serviceClassMajor;
	BluetoothDeviceClassMajor deviceClassMajor;
	BluetoothDeviceClassMinor deviceClassMinor;
} IOBluetoothDeviceSearchDeviceAttributes;

/* The attributes of a device search. */
typedef struct IOBluetoothDeviceSearchAttributes {
	IOBluetoothDeviceSearchOptions options;
	IOItemCount maxResults;
	IOItemCount deviceAttributeCount;
	IOBluetoothDeviceSearchDeviceAttributes *attributeList;
} IOBluetoothDeviceSearchAttributes;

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

#ifdef __cplusplus
}
#endif

#endif
