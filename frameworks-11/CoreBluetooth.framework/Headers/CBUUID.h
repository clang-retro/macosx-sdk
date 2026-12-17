/*
 * CBUUID.h: the 16-bit or 128-bit UUID of a Bluetooth attribute.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreBluetooth/CBDefines.h>

/* The UUIDs of the standard descriptors, as strings. */
CB_EXTERN NSString * const CBUUIDCharacteristicExtendedPropertiesString;
CB_EXTERN NSString * const CBUUIDCharacteristicUserDescriptionString;
CB_EXTERN NSString * const CBUUIDClientCharacteristicConfigurationString;
CB_EXTERN NSString * const CBUUIDServerCharacteristicConfigurationString;
CB_EXTERN NSString * const CBUUIDCharacteristicFormatString;
CB_EXTERN NSString * const CBUUIDCharacteristicAggregateFormatString;
CB_EXTERN NSString * const CBUUIDCharacteristicValidRangeString;
CB_EXTERN NSString * const CBUUIDL2CAPPSMCharacteristicString;

@interface CBUUID : NSObject <NSCopying>
@property (nonatomic, readonly) NSData *data;
@property (nonatomic, readonly) NSString *UUIDString;
+ (CBUUID *)UUIDWithString:(NSString *)theString;
+ (CBUUID *)UUIDWithData:(NSData *)theData;
+ (CBUUID *)UUIDWithCFUUID:(CFUUIDRef)theUUID;
+ (CBUUID *)UUIDWithNSUUID:(NSUUID *)theUUID;
@end
