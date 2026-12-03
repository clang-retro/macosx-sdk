/*
 * IOBluetoothHeadsetDevice.h: the Headset Profile audio gateway role.
 * The computer connects to a remote headset (Mac OS X 10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#ifndef _IOBLUETOOTH_OBJC_IOBLUETOOTHHEADSETDEVICE_H
#define _IOBLUETOOTH_OBJC_IOBLUETOOTHHEADSETDEVICE_H

#import <IOBluetooth/objc/IOBluetoothRFCOMMAudioController.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

#import <IOBluetooth/objc/IOBluetoothSDPServiceRecord.h>

/* A connection to a remote headset. */
@interface IOBluetoothHeadsetDevice : IOBluetoothRFCOMMAudioController
/* Give the service record of the headset DEVICE. */
+ (IOBluetoothSDPServiceRecord *)getRequiredSDPServiceRecordForDevice:(IOBluetoothDevice *)device;
/* Give the RFCOMM channel ID of the headset service of DEVICE. */
+ (BluetoothRFCOMMChannelID)getRequiredSDPRFCOMMChannelIDForDevice:(IOBluetoothDevice *)device;
/* Make a headset object that connects to DEVICE. */
- (id)initForConnectionToDevice:(IOBluetoothDevice *)device delegate:(id)delegate;
/* Make a headset object for DEVICE, which opened the RFCOMM channel
 * CHANNELID to the computer. */
- (id)initWithIncomingDevice:(IOBluetoothDevice *)device
     incomingRFCOMMChannelID:(BluetoothRFCOMMChannelID)channelID delegate:(id)delegate;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The headset records of a remote device. */
@interface IOBluetoothDevice (HeadsetAdditions)
/* The headset record of the device. */
- (BOOL)isHeadsetDevice;
- (IOBluetoothSDPServiceRecord *)headsetDeviceServiceRecord;
/* The headset audio gateway record of the device. */
- (BOOL)isHeadsetAudioGateway;
- (IOBluetoothSDPServiceRecord *)headsetAudioGatewayServiceRecord;
@end
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1060 */

#endif /* _IOBLUETOOTH_OBJC_IOBLUETOOTHHEADSETDEVICE_H */
