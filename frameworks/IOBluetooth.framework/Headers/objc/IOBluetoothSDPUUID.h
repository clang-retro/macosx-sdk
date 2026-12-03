/*
 * IOBluetoothSDPUUID.h: an SDP UUID of 16, 32 or 128 bits.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/Bluetooth.h>
#import <IOBluetooth/IOBluetoothUserLib.h>

/* An SDP UUID. It is a kind of NSData with the bytes of the UUID. */
@interface IOBluetoothSDPUUID : NSData {
	void *_retro_IOBluetoothSDPUUID_reserved[2];
}
+ (IOBluetoothSDPUUID *)uuidWithBytes:(const void *)bytes length:(unsigned)length;
+ (IOBluetoothSDPUUID *)uuidWithData:(NSData *)data;
+ (IOBluetoothSDPUUID *)uuid16:(BluetoothSDPUUID16)uuid16;
+ (IOBluetoothSDPUUID *)uuid32:(BluetoothSDPUUID32)uuid32;
+ (IOBluetoothSDPUUID *)withSDPUUIDRef:(IOBluetoothSDPUUIDRef)sdpUUIDRef;
- (id)initWithUUID16:(BluetoothSDPUUID16)uuid16;
- (id)initWithUUID32:(BluetoothSDPUUID32)uuid32;
- (IOBluetoothSDPUUIDRef)getSDPUUIDRef;
- (IOBluetoothSDPUUID *)getUUIDWithLength:(unsigned)newLength;
- (BOOL)isEqualToUUID:(IOBluetoothSDPUUID *)otherUUID;
- (Class)classForCoder;
- (Class)classForArchiver;
- (Class)classForPortCoder;
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
/* The NSData primitives. */
- (id)initWithBytes:(const void *)bytes length:(unsigned int)length;
- (id)initWithData:(NSData *)data;
- (const void *)bytes;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (NSUInteger)length;
#else
- (unsigned int)length;
#endif
- (BOOL)isEqualToData:(NSData *)other;
- (id)initWithCoder:(NSCoder *)coder;
- (void)encodeWithCoder:(NSCoder *)coder;
#endif
@end
