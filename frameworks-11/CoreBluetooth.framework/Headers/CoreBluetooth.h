/*
 * CoreBluetooth.h: the umbrella header of Core Bluetooth (macOS 10.10
 * and later on this sysroot). It finds Bluetooth low energy devices,
 * connects to them and reads and writes their attributes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <CoreBluetooth/CBDefines.h>
#import <CoreBluetooth/CBError.h>
#import <CoreBluetooth/CBUUID.h>
#import <CoreBluetooth/CBAttribute.h>
#import <CoreBluetooth/CBPeer.h>
#import <CoreBluetooth/CBAdvertisementData.h>
#import <CoreBluetooth/CBManager.h>
#import <CoreBluetooth/CBPeripheral.h>
#import <CoreBluetooth/CBCentralManager.h>
#import <CoreBluetooth/CBPeripheralManager.h>
