/*
 * IOBluetoothSDPUUID.h: an SDP UUID of 16, 32 or 128 bits.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/NSData.h>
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
@end
