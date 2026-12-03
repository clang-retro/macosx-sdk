/*
 * CBUUID.h: a 16-bit or 128-bit UUID of a Bluetooth low energy
 * service, characteristic or descriptor (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/objc/CBDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* The UUID strings of the GATT services, characteristics and
   descriptors that the system knows. */
CB_EXTERN NSString * const CBUUIDGenericAccessProfileString;
CB_EXTERN NSString * const CBUUIDGenericAttributeProfileString;
CB_EXTERN NSString * const CBUUIDDeviceNameString;
CB_EXTERN NSString * const CBUUIDAppearanceString;
CB_EXTERN NSString * const CBUUIDPeripheralPrivacyFlagString;
CB_EXTERN NSString * const CBUUIDReconnectionAddressString;
CB_EXTERN NSString * const CBUUIDPeripheralPreferredConnectionParametersString;
CB_EXTERN NSString * const CBUUIDServiceChangedString;
CB_EXTERN NSString * const CBUUIDCharacteristicExtendedPropertiesString;
CB_EXTERN NSString * const CBUUIDCharacteristicUserDescriptionString;
CB_EXTERN NSString * const CBUUIDClientCharacteristicConfigurationString;
CB_EXTERN NSString * const CBUUIDServerCharacteristicConfigurationString;
CB_EXTERN NSString * const CBUUIDCharacteristicFormatString;
CB_EXTERN NSString * const CBUUIDCharacteristicAggregateFormatString;

/* A Bluetooth UUID. */
CB_EXTERN_CLASS @interface CBUUID : NSObject <NSCopying> {
	void *_retro_CBUUID_reserved[1];
}

/* The bytes of the UUID. */
@property (nonatomic, readonly) NSData *data;

/* Make a UUID from a string of 4 hexadecimal digits or a 128-bit UUID
   string. */
+ (CBUUID *)UUIDWithString:(NSString *)theString;

/* Make a UUID from 2 or 16 bytes. */
+ (CBUUID *)UUIDWithData:(NSData *)theData;

/* Make a UUID from a Core Foundation UUID. */
+ (CBUUID *)UUIDWithCFUUID:(CFUUIDRef)theUUID;

@end

#endif
