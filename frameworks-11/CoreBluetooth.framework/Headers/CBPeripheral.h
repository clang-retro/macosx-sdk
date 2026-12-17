/*
 * CBPeripheral.h: a remote peripheral that the central manager found.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreBluetooth/CBPeer.h>

@class CBCharacteristic, CBDescriptor, CBService, CBUUID;
@protocol CBPeripheralDelegate;

/* The connection state of a peripheral. */
enum {
	CBPeripheralStateDisconnected = 0,
	CBPeripheralStateConnecting = 1,
	CBPeripheralStateConnected = 2,
	CBPeripheralStateDisconnecting = 3
};
typedef NSInteger CBPeripheralState;

/* The kinds of characteristic write. */
enum {
	CBCharacteristicWriteWithResponse = 0,
	CBCharacteristicWriteWithoutResponse = 1
};
typedef NSInteger CBCharacteristicWriteType;

@interface CBPeripheral : CBPeer

@property (nonatomic, weak) id <CBPeripheralDelegate> delegate;
@property (nonatomic, readonly, retain) NSString *name;
@property (nonatomic, readonly) CBPeripheralState state;
@property (nonatomic, readonly, retain) NSArray *services;
@property (nonatomic, readonly) BOOL canSendWriteWithoutResponse;

- (void)readRSSI;
- (void)discoverServices:(NSArray *)serviceUUIDs;
- (void)discoverIncludedServices:(NSArray *)includedServiceUUIDs forService:(CBService *)service;
- (void)discoverCharacteristics:(NSArray *)characteristicUUIDs forService:(CBService *)service;
- (void)readValueForCharacteristic:(CBCharacteristic *)characteristic;
- (NSUInteger)maximumWriteValueLengthForType:(CBCharacteristicWriteType)type;
- (void)writeValue:(NSData *)data forCharacteristic:(CBCharacteristic *)characteristic
		type:(CBCharacteristicWriteType)type;
- (void)setNotifyValue:(BOOL)enabled forCharacteristic:(CBCharacteristic *)characteristic;
- (void)discoverDescriptorsForCharacteristic:(CBCharacteristic *)characteristic;
- (void)readValueForDescriptor:(CBDescriptor *)descriptor;
- (void)writeValue:(NSData *)data forDescriptor:(CBDescriptor *)descriptor;

@end

/* The object that gets the results of the requests to a peripheral. */
@protocol CBPeripheralDelegate <NSObject>
@optional
- (void)peripheralDidUpdateName:(CBPeripheral *)peripheral;
- (void)peripheral:(CBPeripheral *)peripheral didModifyServices:(NSArray *)invalidatedServices;
- (void)peripheral:(CBPeripheral *)peripheral didReadRSSI:(NSNumber *)RSSI error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral didDiscoverServices:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral
		didDiscoverIncludedServicesForService:(CBService *)service error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral
		didDiscoverCharacteristicsForService:(CBService *)service error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral
		didUpdateValueForCharacteristic:(CBCharacteristic *)characteristic error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral
		didWriteValueForCharacteristic:(CBCharacteristic *)characteristic error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral
		didUpdateNotificationStateForCharacteristic:(CBCharacteristic *)characteristic
		error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral
		didDiscoverDescriptorsForCharacteristic:(CBCharacteristic *)characteristic
		error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral
		didUpdateValueForDescriptor:(CBDescriptor *)descriptor error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral
		didWriteValueForDescriptor:(CBDescriptor *)descriptor error:(NSError *)error;
- (void)peripheralIsReadyToSendWriteWithoutResponse:(CBPeripheral *)peripheral;
@end
