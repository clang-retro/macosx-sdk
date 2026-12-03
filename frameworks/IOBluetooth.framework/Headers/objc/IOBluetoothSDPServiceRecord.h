/*
 * IOBluetoothSDPServiceRecord.h: an SDP service record of a remote
 * device or of the local device.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/Bluetooth.h>
#import <IOBluetooth/IOBluetoothUserLib.h>

@class IOBluetoothDevice, IOBluetoothSDPDataElement;

/* An SDP service record. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@interface IOBluetoothSDPServiceRecord : NSObject <NSCoding> {
#else
@interface IOBluetoothSDPServiceRecord : NSObject {
#endif
	void *_retro_IOBluetoothSDPServiceRecord_reserved[3];
}
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
- (id)initWithCoder:(NSCoder *)coder;
- (void)encodeWithCoder:(NSCoder *)coder;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1050 || MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The 10.5 SDK does not declare these methods. */
+ (IOBluetoothSDPServiceRecord *)withServiceDictionary:(NSDictionary *)serviceDict device:(IOBluetoothDevice *)device;
- (id)initWithServiceDictionary:(NSDictionary *)serviceDict device:(IOBluetoothDevice *)device;
#endif
+ (IOBluetoothSDPServiceRecord *)withSDPServiceRecordRef:(IOBluetoothSDPServiceRecordRef)sdpServiceRecordRef;
- (IOBluetoothSDPServiceRecordRef)getSDPServiceRecordRef;
- (IOBluetoothDevice *)getDevice;
- (NSDictionary *)getAttributes;
- (IOBluetoothSDPDataElement *)getAttributeDataElement:(BluetoothSDPServiceAttributeID)attributeID;
- (NSString *)getServiceName;
- (IOReturn)getRFCOMMChannelID:(BluetoothRFCOMMChannelID *)rfcommChannelID;
- (IOReturn)getL2CAPPSM:(BluetoothL2CAPPSM *)outPSM;
- (IOReturn)getServiceRecordHandle:(BluetoothSDPServiceRecordHandle *)outServiceRecordHandle;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (BOOL)matchesUUID16:(BluetoothSDPUUID16)uuid16;
#endif
- (BOOL)matchesUUIDArray:(NSArray *)uuidArray;
- (BOOL)matchesSearchArray:(NSArray *)searchArray;
- (BOOL)hasServiceFromArray:(NSArray *)array;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The device of the record, and its attributes by attribute ID. */
@property (readonly, retain) IOBluetoothDevice *device;
@property (readonly, copy) NSDictionary *attributes;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The attributes in the order of their IDs. */
@property (readonly, copy) NSArray *sortedAttributes;
#endif
#endif
@end
