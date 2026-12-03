/*
 * IOBluetooth.h: the umbrella header of the IOBluetooth framework
 * (Mac OS X 10.2 and later). In Objective-C it also gives the classes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#ifndef __IOBLUETOOTH_IOBLUETOOTH_H__
#define __IOBLUETOOTH_IOBLUETOOTH_H__

#include <IOBluetooth/Bluetooth.h>
#include <IOBluetooth/BluetoothAssignedNumbers.h>
#include <IOBluetooth/IOBluetoothTypes.h>
#include <IOBluetooth/IOBluetoothUserLib.h>
#include <IOBluetooth/IOBluetoothUtilities.h>
#include <IOBluetooth/OBEX.h>
#include <IOBluetooth/OBEXBluetooth.h>

#ifdef __OBJC__
#import <IOBluetooth/objc/IOBluetoothObject.h>
#import <IOBluetooth/objc/IOBluetoothUserNotification.h>
#import <IOBluetooth/objc/IOBluetoothDevice.h>
#import <IOBluetooth/objc/IOBluetoothL2CAPChannel.h>
#import <IOBluetooth/objc/IOBluetoothRFCOMMChannel.h>
#import <IOBluetooth/objc/IOBluetoothSDPUUID.h>
#import <IOBluetooth/objc/IOBluetoothSDPDataElement.h>
#import <IOBluetooth/objc/IOBluetoothSDPServiceAttribute.h>
#import <IOBluetooth/objc/IOBluetoothSDPServiceRecord.h>
#import <IOBluetooth/objc/OBEXSession.h>
#import <IOBluetooth/objc/IOBluetoothOBEXSession.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
#import <IOBluetooth/objc/IOBluetoothDeviceInquiry.h>
#import <IOBluetooth/objc/OBEXFileTransferServices.h>
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#import <IOBluetooth/objc/IOBluetoothHostController.h>
#import <IOBluetooth/objc/IOBluetoothRFCOMMAudioController.h>
#import <IOBluetooth/objc/IOBluetoothHeadsetDevice.h>
#import <IOBluetooth/objc/IOBluetoothHandsFreeGateway.h>
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#import <IOBluetooth/objc/IOBluetoothDevicePair.h>
#import <IOBluetooth/objc/NSDictionaryOBEXExtensions.h>
#import <IOBluetooth/objc/CBCentralManager.h>
#import <IOBluetooth/objc/IOBluetoothHandsFree.h>
#import <IOBluetooth/objc/IOBluetoothHandsFreeDevice.h>
#import <IOBluetooth/objc/IOBluetoothHandsFreeAudioGateway.h>
#endif
#endif

#endif
