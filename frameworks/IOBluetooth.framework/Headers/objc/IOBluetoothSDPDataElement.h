/*
 * IOBluetoothSDPDataElement.h: an SDP data element: a typed value of a
 * service record attribute.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/Bluetooth.h>
#import <IOBluetooth/IOBluetoothUserLib.h>

@class IOBluetoothSDPUUID;

/* An SDP data element. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@interface IOBluetoothSDPDataElement : NSObject <NSCoding> {
#else
@interface IOBluetoothSDPDataElement : NSObject {
#endif
	void *_retro_IOBluetoothSDPDataElement_reserved[4];
}
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
- (id)initWithCoder:(NSCoder *)coder;
- (void)encodeWithCoder:(NSCoder *)coder;
#endif
+ (IOBluetoothSDPDataElement *)withElementValue:(NSObject *)element;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
+ (IOBluetoothSDPDataElement *)withType:(BluetoothSDPDataElementTypeDescriptor)type
                         sizeDescriptor:(BluetoothSDPDataElementSizeDescriptor)newSizeDescriptor
                                   size:(uint32_t)newSize
                                  value:(NSObject *)newValue;
#else
+ (IOBluetoothSDPDataElement *)withType:(BluetoothSDPDataElementTypeDescriptor)type
                         sizeDescriptor:(BluetoothSDPDataElementSizeDescriptor)newSizeDescriptor
                                   size:(UInt32)newSize
                                  value:(NSObject *)newValue;
#endif
+ (IOBluetoothSDPDataElement *)withSDPDataElementRef:(IOBluetoothSDPDataElementRef)sdpDataElementRef;
- (id)initWithElementValue:(NSObject *)element;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (id)initWithType:(BluetoothSDPDataElementTypeDescriptor)newType
    sizeDescriptor:(BluetoothSDPDataElementSizeDescriptor)newSizeDescriptor
              size:(uint32_t)newSize
             value:(NSObject *)newValue;
#else
- (id)initWithType:(BluetoothSDPDataElementTypeDescriptor)newType
    sizeDescriptor:(BluetoothSDPDataElementSizeDescriptor)newSizeDescriptor
              size:(UInt32)newSize
             value:(NSObject *)newValue;
#endif
- (IOBluetoothSDPDataElementRef)getSDPDataElementRef;
- (BluetoothSDPDataElementTypeDescriptor)getTypeDescriptor;
- (BluetoothSDPDataElementSizeDescriptor)getSizeDescriptor;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (uint32_t)getSize;
#else
- (UInt32)getSize;
#endif
- (NSNumber *)getNumberValue;
- (NSData *)getDataValue;
- (NSString *)getStringValue;
- (NSArray *)getArrayValue;
- (IOBluetoothSDPUUID *)getUUIDValue;
- (NSObject *)getValue;
- (BOOL)containsDataElement:(IOBluetoothSDPDataElement *)dataElement;
- (BOOL)containsValue:(NSObject *)cmpValue;
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
- (BOOL)isEqual:(id)cmpObject;
#endif
@end
