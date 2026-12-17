/*
 * CBAttribute.h: the attributes of a peripheral: services,
 * characteristics and descriptors.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreBluetooth/CBDefines.h>

@class CBCharacteristic, CBPeripheral, CBService, CBUUID;

/* The properties of a characteristic. */
enum {
	CBCharacteristicPropertyBroadcast = 0x01,
	CBCharacteristicPropertyRead = 0x02,
	CBCharacteristicPropertyWriteWithoutResponse = 0x04,
	CBCharacteristicPropertyWrite = 0x08,
	CBCharacteristicPropertyNotify = 0x10,
	CBCharacteristicPropertyIndicate = 0x20,
	CBCharacteristicPropertyAuthenticatedSignedWrites = 0x40,
	CBCharacteristicPropertyExtendedProperties = 0x80,
	CBCharacteristicPropertyNotifyEncryptionRequired = 0x100,
	CBCharacteristicPropertyIndicateEncryptionRequired = 0x200
};
typedef NSUInteger CBCharacteristicProperties;

/* The read and write permissions of a local characteristic value. */
enum {
	CBAttributePermissionsReadable = 0x01,
	CBAttributePermissionsWriteable = 0x02,
	CBAttributePermissionsReadEncryptionRequired = 0x04,
	CBAttributePermissionsWriteEncryptionRequired = 0x08
};
typedef NSUInteger CBAttributePermissions;

/* The base class of all attributes. */
@interface CBAttribute : NSObject
@property (nonatomic, readonly) CBUUID *UUID;
@end

/* A service of a peripheral. */
@interface CBService : CBAttribute
@property (nonatomic, readonly, assign) CBPeripheral *peripheral;
@property (nonatomic, readonly) BOOL isPrimary;
@property (nonatomic, readonly) NSArray *includedServices;
@property (nonatomic, readonly) NSArray *characteristics;
@end

/* A service of the local peripheral. */
@interface CBMutableService : CBService
@property (nonatomic, retain) CBUUID *UUID;
@property (nonatomic, readwrite) BOOL isPrimary;
@property (nonatomic, retain) NSArray *includedServices;
@property (nonatomic, retain) NSArray *characteristics;
- (instancetype)initWithType:(CBUUID *)UUID primary:(BOOL)isPrimary;
@end

/* A characteristic of a service. */
@interface CBCharacteristic : CBAttribute
@property (nonatomic, readonly, assign) CBService *service;
@property (nonatomic, readonly) CBCharacteristicProperties properties;
@property (nonatomic, readonly, retain) NSData *value;
@property (nonatomic, readonly, retain) NSArray *descriptors;
@property (nonatomic, readonly) BOOL isNotifying;
@end

/* A characteristic of a local service. */
@interface CBMutableCharacteristic : CBCharacteristic
@property (nonatomic, assign) CBAttributePermissions permissions;
@property (nonatomic, readonly) NSArray *subscribedCentrals;
@property (nonatomic, assign, readwrite) CBCharacteristicProperties properties;
@property (nonatomic, retain) NSData *value;
@property (nonatomic, retain) NSArray *descriptors;
- (instancetype)initWithType:(CBUUID *)UUID properties:(CBCharacteristicProperties)properties
		value:(NSData *)value permissions:(CBAttributePermissions)permissions;
@end

/* A descriptor of a characteristic. */
@interface CBDescriptor : CBAttribute
@property (nonatomic, readonly, assign) CBCharacteristic *characteristic;
@property (nonatomic, readonly, retain) id value;
@end

/* A descriptor of a local characteristic. */
@interface CBMutableDescriptor : CBDescriptor
- (instancetype)initWithType:(CBUUID *)UUID value:(id)value;
@end
