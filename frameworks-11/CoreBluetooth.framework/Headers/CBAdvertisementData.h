/*
 * CBAdvertisementData.h: the keys of the advertisement data of a
 * peripheral.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreBluetooth/CBDefines.h>

CB_EXTERN NSString * const CBAdvertisementDataLocalNameKey;
CB_EXTERN NSString * const CBAdvertisementDataTxPowerLevelKey;
CB_EXTERN NSString * const CBAdvertisementDataServiceUUIDsKey;
CB_EXTERN NSString * const CBAdvertisementDataServiceDataKey;
CB_EXTERN NSString * const CBAdvertisementDataManufacturerDataKey;
CB_EXTERN NSString * const CBAdvertisementDataOverflowServiceUUIDsKey;
CB_EXTERN NSString * const CBAdvertisementDataIsConnectable;
CB_EXTERN NSString * const CBAdvertisementDataSolicitedServiceUUIDsKey;
