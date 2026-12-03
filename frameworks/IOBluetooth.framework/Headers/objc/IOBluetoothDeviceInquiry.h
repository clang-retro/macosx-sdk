/*
 * IOBluetoothDeviceInquiry.h: a search for the Bluetooth devices in
 * range (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/NSObject.h>
#import <IOBluetooth/Bluetooth.h>

@class NSArray, IOBluetoothDevice;

/* A device inquiry. The delegate gets the messages of
   IOBluetoothDeviceInquiryDelegate. */
/* The name of the notification that the information of a found device changed. */
#define kIOBluetoothDeviceInquiryInfoChangedNotification @"IOBluetoothDeviceInquiryInfoChanged"

@interface IOBluetoothDeviceInquiry : NSObject {
	void *_retro_IOBluetoothDeviceInquiry_reserved[16];
}
+ (IOBluetoothDeviceInquiry *)inquiryWithDelegate:(id)delegate;
- (id)initWithDelegate:(id)delegate;
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (IOReturn)start;
- (IOReturn)stop;
- (IOReturn)setInquiryLength:(uint8_t)seconds;
- (uint8_t)inquiryLength;
- (void)setUpdateNewDeviceNames:(BOOL)inValue;
- (BOOL)updateNewDeviceNames;
- (NSArray *)foundDevices;
- (void)clearFoundDevices;
- (void)setSearchCriteria:(BluetoothServiceClassMajor)inServiceClassMajor
         majorDeviceClass:(BluetoothDeviceClassMajor)inMajorDeviceClass
         minorDeviceClass:(BluetoothDeviceClassMinor)inMinorDeviceClass;
@end

/* The messages that the delegate of an inquiry gets. */
@interface NSObject (IOBluetoothDeviceInquiryDelegate)
- (void)deviceInquiryStarted:(IOBluetoothDeviceInquiry *)sender;
- (void)deviceInquiryDeviceFound:(IOBluetoothDeviceInquiry *)sender device:(IOBluetoothDevice *)device;
- (void)deviceInquiryUpdatingDeviceNamesStarted:(IOBluetoothDeviceInquiry *)sender
                               devicesRemaining:(uint32_t)devicesRemaining;
- (void)deviceInquiryDeviceNameUpdated:(IOBluetoothDeviceInquiry *)sender device:(IOBluetoothDevice *)device
                      devicesRemaining:(uint32_t)devicesRemaining;
- (void)deviceInquiryComplete:(IOBluetoothDeviceInquiry *)sender error:(IOReturn)error aborted:(BOOL)aborted;
@end
