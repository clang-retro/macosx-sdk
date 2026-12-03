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
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@interface IOBluetoothSDPServiceAttribute : NSObject <NSCoding> {
#else
@interface IOBluetoothSDPServiceAttribute : NSObject {
#endif
	void *_retro_IOBluetoothSDPServiceAttribute_reserved[4];
}
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
- (id)initWithCoder:(NSCoder *)coder;
- (void)encodeWithCoder:(NSCoder *)coder;
#endif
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
