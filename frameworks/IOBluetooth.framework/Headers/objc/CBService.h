/*
 * CBService.h: a service of a Bluetooth low energy peripheral
 * (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/objc/CBDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

@class CBPeripheral, CBUUID;

/* A service: a set of characteristics of a peripheral. */
CB_EXTERN_CLASS @interface CBService : NSObject

/* The peripheral of the service. */
@property (nonatomic, readonly) CBPeripheral *peripheral;

/* The UUID of the service. */
@property (nonatomic, readonly) CBUUID *UUID;

/* The included services that were found (CBService objects). */
@property (retain, readonly) NSArray *includedServices;

/* The characteristics that were found (CBCharacteristic objects). */
@property (retain, readonly) NSArray *characteristics;

@end

#endif
