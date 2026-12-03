/*
 * CBDescriptor.h: a descriptor of a characteristic of a Bluetooth
 * low energy peripheral (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/objc/CBDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

@class CBCharacteristic, CBUUID;

/* A descriptor: more information about a characteristic. */
CB_EXTERN_CLASS @interface CBDescriptor : NSObject {
	void *_retro_CBDescriptor_reserved[3];
}

/* The characteristic of the descriptor. */
@property (nonatomic, readonly) CBCharacteristic *characteristic;

/* The UUID of the descriptor. */
@property (nonatomic, readonly) CBUUID *UUID;

/* The last value that was read. */
@property (retain, readonly) id value;

@end

#endif
