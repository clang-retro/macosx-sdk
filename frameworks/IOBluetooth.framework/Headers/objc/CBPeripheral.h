/*
 * CBPeripheral.h: a remote Bluetooth low energy peripheral and its
 * delegate protocol (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/objc/CBDefines.h>
#import <IOBluetooth/objc/CBService.h>
#import <IOBluetooth/objc/CBCharacteristic.h>
#import <IOBluetooth/objc/CBDescriptor.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

@protocol CBPeripheralDelegate;

/* The kinds of characteristic writes. */
enum {
	CBCharacteristicWriteWithResponse = 0,
	CBCharacteristicWriteWithoutResponse
};
typedef NSInteger CBCharacteristicWriteType;

/* A remote peripheral. A central manager gives the peripherals that it
   finds. */
CB_EXTERN_CLASS @interface CBPeripheral : NSObject

/* The object that gets the messages of CBPeripheralDelegate. */
@property (assign, nonatomic) id<CBPeripheralDelegate> delegate;

/* The UUID of the peripheral, or NULL before its first connection. */
@property (readonly, nonatomic) CFUUIDRef UUID;

/* The name of the peripheral. */
@property (retain, readonly) NSString *name;

/* The signal strength of the connection, in decibels. */
@property (retain, readonly) NSNumber *RSSI;

/* YES when the peripheral is connected. */
@property (readonly) BOOL isConnected;

/* The services that were found (CBService objects). */
@property (retain, readonly) NSArray *services;

/* Read the signal strength. The delegate gets peripheralDidUpdateRSSI:error:. */
- (void)readRSSI;

/* Find the services with the UUIDs in SERVICEUUIDS, or all services
   when it is nil. */
- (void)discoverServices:(NSArray *)serviceUUIDs;

/* Find the included services of SERVICE. */
- (void)discoverIncludedServices:(NSArray *)includedServiceUUIDs forService:(CBService *)service;

/* Find the characteristics of SERVICE. */
- (void)discoverCharacteristics:(NSArray *)characteristicUUIDs forService:(CBService *)service;

/* Read the value of a characteristic. */
- (void)readValueForCharacteristic:(CBCharacteristic *)characteristic;

/* Write the value of a characteristic. */
- (void)writeValue:(NSData *)data forCharacteristic:(CBCharacteristic *)characteristic
              type:(CBCharacteristicWriteType)type;

/* Write the values of a set of characteristics as one reliable write. */
- (void)reliablyWriteValues:(NSArray *)values forCharacteristics:(NSArray *)characteristics;

/* Start or stop the broadcast of the value of a characteristic. */
- (void)setBroadcastValue:(BOOL)broadcastValue forCharacteristic:(CBCharacteristic *)characteristic;

/* Start or stop the notifications of the value of a characteristic. */
- (void)setNotifyValue:(BOOL)notifyValue forCharacteristic:(CBCharacteristic *)characteristic;

/* Find the descriptors of a characteristic. */
- (void)discoverDescriptorsForCharacteristic:(CBCharacteristic *)characteristic;

/* Read the value of a descriptor. */
- (void)readValueForDescriptor:(CBDescriptor *)descriptor;

/* Write the value of a descriptor. */
- (void)writeValue:(NSData *)data forDescriptor:(CBDescriptor *)descriptor;

@end

/* The messages that the delegate of a peripheral gets. Each message
   gives the result of a request, and an error or nil. */
@protocol CBPeripheralDelegate <NSObject>
@optional
- (void)peripheralDidUpdateRSSI:(CBPeripheral *)peripheral error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral didDiscoverServices:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral didDiscoverIncludedServicesForService:(CBService *)service
             error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral didDiscoverCharacteristicsForService:(CBService *)service
             error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral didUpdateValueForCharacteristic:(CBCharacteristic *)characteristic
             error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral didWriteValueForCharacteristic:(CBCharacteristic *)characteristic
             error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral didReliablyWriteValuesForCharacteristics:(NSArray *)characteristics
             error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral
    didUpdateBroadcastStateForCharacteristic:(CBCharacteristic *)characteristic error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral
    didUpdateNotificationStateForCharacteristic:(CBCharacteristic *)characteristic error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral
    didDiscoverDescriptorsForCharacteristic:(CBCharacteristic *)characteristic error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral didUpdateValueForDescriptor:(CBDescriptor *)descriptor
             error:(NSError *)error;
- (void)peripheral:(CBPeripheral *)peripheral didWriteValueForDescriptor:(CBDescriptor *)descriptor
             error:(NSError *)error;
@end

#endif
