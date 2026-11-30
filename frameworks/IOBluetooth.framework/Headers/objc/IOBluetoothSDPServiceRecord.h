/*
 * IOBluetoothSDPServiceRecord.h: an SDP service record of a remote
 * device or of the local device.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/NSObject.h>
#import <IOBluetooth/Bluetooth.h>
#import <IOBluetooth/IOBluetoothUserLib.h>

@class NSArray, NSDictionary, NSString;
@class IOBluetoothDevice, IOBluetoothSDPDataElement;

/* An SDP service record. */
@interface IOBluetoothSDPServiceRecord : NSObject <NSCoding> {
	void *_retro_IOBluetoothSDPServiceRecord_reserved[3];
}
+ (IOBluetoothSDPServiceRecord *)withServiceDictionary:(NSDictionary *)serviceDict device:(IOBluetoothDevice *)device;
- (id)initWithServiceDictionary:(NSDictionary *)serviceDict device:(IOBluetoothDevice *)device;
+ (IOBluetoothSDPServiceRecord *)withSDPServiceRecordRef:(IOBluetoothSDPServiceRecordRef)sdpServiceRecordRef;
- (IOBluetoothSDPServiceRecordRef)getSDPServiceRecordRef;
- (IOBluetoothDevice *)getDevice;
- (NSDictionary *)getAttributes;
- (IOBluetoothSDPDataElement *)getAttributeDataElement:(BluetoothSDPServiceAttributeID)attributeID;
- (NSString *)getServiceName;
- (IOReturn)getRFCOMMChannelID:(BluetoothRFCOMMChannelID *)rfcommChannelID;
- (IOReturn)getL2CAPPSM:(BluetoothL2CAPPSM *)outPSM;
- (IOReturn)getServiceRecordHandle:(BluetoothSDPServiceRecordHandle *)outServiceRecordHandle;
- (BOOL)matchesUUID16:(BluetoothSDPUUID16)uuid16;
- (BOOL)matchesUUIDArray:(NSArray *)uuidArray;
- (BOOL)matchesSearchArray:(NSArray *)searchArray;
- (BOOL)hasServiceFromArray:(NSArray *)array;
@end
