/*
 * IOBluetoothSDPDataElement.h: an SDP data element: a typed value of a
 * service record attribute.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/NSObject.h>
#import <IOBluetooth/Bluetooth.h>
#import <IOBluetooth/IOBluetoothUserLib.h>

@class NSArray, NSData, NSNumber, NSString, IOBluetoothSDPUUID;

/* An SDP data element. */
@interface IOBluetoothSDPDataElement : NSObject <NSCoding> {
	void *_retro_IOBluetoothSDPDataElement_reserved[4];
}
+ (IOBluetoothSDPDataElement *)withElementValue:(NSObject *)element;
+ (IOBluetoothSDPDataElement *)withType:(BluetoothSDPDataElementTypeDescriptor)type
                         sizeDescriptor:(BluetoothSDPDataElementSizeDescriptor)newSizeDescriptor
                                   size:(UInt32)newSize
                                  value:(NSObject *)newValue;
+ (IOBluetoothSDPDataElement *)withSDPDataElementRef:(IOBluetoothSDPDataElementRef)sdpDataElementRef;
- (id)initWithElementValue:(NSObject *)element;
- (id)initWithType:(BluetoothSDPDataElementTypeDescriptor)newType
    sizeDescriptor:(BluetoothSDPDataElementSizeDescriptor)newSizeDescriptor
              size:(UInt32)newSize
             value:(NSObject *)newValue;
- (IOBluetoothSDPDataElementRef)getSDPDataElementRef;
- (BluetoothSDPDataElementTypeDescriptor)getTypeDescriptor;
- (BluetoothSDPDataElementSizeDescriptor)getSizeDescriptor;
- (UInt32)getSize;
- (NSNumber *)getNumberValue;
- (NSData *)getDataValue;
- (NSString *)getStringValue;
- (NSArray *)getArrayValue;
- (IOBluetoothSDPUUID *)getUUIDValue;
- (NSObject *)getValue;
- (BOOL)containsDataElement:(IOBluetoothSDPDataElement *)dataElement;
- (BOOL)containsValue:(NSObject *)cmpValue;
@end
