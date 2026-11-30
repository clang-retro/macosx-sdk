/*
 * IOBluetoothTypes.h: the object identifiers and the error codes of the
 * IOBluetooth framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#ifndef __IOBLUETOOTH_IOBLUETOOTHTYPES_H__
#define __IOBLUETOOTH_IOBLUETOOTHTYPES_H__

#include <IOKit/IOReturn.h>

/* The identifier of a Bluetooth object (a channel) in the kernel. */
typedef unsigned long IOBluetoothObjectID;

enum {
	kIOBluetoothObjectIDNULL = 0
};

/* The IOBluetooth error codes. */
enum {
	kIOBluetoothDeviceResetError = iokit_family_err(sub_iokit_bluetooth, 1),
	kIOBluetoothConnectionAlreadyExists = iokit_family_err(sub_iokit_bluetooth, 2),
	kIOBluetoothNoHCIController = iokit_family_err(sub_iokit_bluetooth, 3),
	kIOBluetoothHCIPowerStatesNotSupported = iokit_family_err(sub_iokit_bluetooth, 4)
};

#endif
