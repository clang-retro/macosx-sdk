/*
 * IOBluetoothSDPServiceAttribute.h: one attribute of an SDP service
 * record: an attribute identifier and a data element.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/NSObject.h>
#import <IOBluetooth/Bluetooth.h>

@class IOBluetoothSDPDataElement;

/* An SDP service attribute. */
@interface IOBluetoothSDPServiceAttribute : NSObject <NSCoding> {
	void *_retro_IOBluetoothSDPServiceAttribute_reserved[4];
}
+ (IOBluetoothSDPServiceAttribute *)withID:(BluetoothSDPServiceAttributeID)newAttributeID
                     attributeElementValue:(NSObject *)attributeElementValue;
+ (IOBluetoothSDPServiceAttribute *)withID:(BluetoothSDPServiceAttributeID)newAttributeID
                          attributeElement:(IOBluetoothSDPDataElement *)attributeElement;
- (id)initWithID:(BluetoothSDPServiceAttributeID)newAttributeID attributeElementValue:(NSObject *)attributeElementValue;
- (id)initWithID:(BluetoothSDPServiceAttributeID)newAttributeID
    attributeElement:(IOBluetoothSDPDataElement *)attributeElement;
- (BluetoothSDPServiceAttributeID)getAttributeID;
- (IOBluetoothSDPDataElement *)getDataElement;
- (IOBluetoothSDPDataElement *)getIDDataElement;
@end
