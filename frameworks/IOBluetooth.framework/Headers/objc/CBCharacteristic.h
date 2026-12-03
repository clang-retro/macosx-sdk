/*
 * CBCharacteristic.h: a characteristic of a service of a Bluetooth
 * low energy peripheral (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/objc/CBDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

@class CBService, CBUUID;

/* The properties of a characteristic: the operations that it permits. */
enum {
	CBCharacteristicPropertyBroadcast = 0x01,
	CBCharacteristicPropertyRead = 0x02,
	CBCharacteristicPropertyWriteWithoutResponse = 0x04,
	CBCharacteristicPropertyWrite = 0x08,
	CBCharacteristicPropertyNotify = 0x10,
	CBCharacteristicPropertyIndicate = 0x20,
	CBCharacteristicPropertyAuthenticatedSignedWrites = 0x40,
	CBCharacteristicPropertyExtendedProperties = 0x80
};
typedef NSUInteger CBCharacteristicProperties;

/* A characteristic: a value of a service. */
CB_EXTERN_CLASS @interface CBCharacteristic : NSObject

/* The service of the characteristic. */
@property (nonatomic, readonly) CBService *service;

/* The UUID of the characteristic. */
@property (nonatomic, readonly) CBUUID *UUID;

/* The properties of the characteristic. */
@property (nonatomic, readonly) CBCharacteristicProperties properties;

/* The last value that was read or notified. */
@property (retain, readonly) NSData *value;

/* The descriptors that were found (CBDescriptor objects). */
@property (retain, readonly) NSArray *descriptors;

/* YES when the peripheral broadcasts the value. */
@property (readonly) BOOL isBroadcasted;

/* YES when the peripheral notifies or indicates the value changes. */
@property (readonly) BOOL isNotifying;

@end

#endif
