/*
 * IOBluetoothDeviceInquiry.h: a search for the Bluetooth devices in
 * range (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/Bluetooth.h>
#import <IOBluetooth/IOBluetoothUserLib.h>

@class IOBluetoothDevice, IOBluetoothDeviceInquiry;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@class NSMutableArray;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The messages that the delegate of an inquiry gets. */
@protocol IOBluetoothDeviceInquiryDelegate
@optional
- (void)deviceInquiryStarted:(IOBluetoothDeviceInquiry *)sender;
- (void)deviceInquiryDeviceFound:(IOBluetoothDeviceInquiry *)sender device:(IOBluetoothDevice *)device;
- (void)deviceInquiryUpdatingDeviceNamesStarted:(IOBluetoothDeviceInquiry *)sender
                               devicesRemaining:(uint32_t)devicesRemaining;
- (void)deviceInquiryDeviceNameUpdated:(IOBluetoothDeviceInquiry *)sender device:(IOBluetoothDevice *)device
                      devicesRemaining:(uint32_t)devicesRemaining;
- (void)deviceInquiryComplete:(IOBluetoothDeviceInquiry *)sender error:(IOReturn)error aborted:(BOOL)aborted;
@end
#endif

/* A device inquiry. The delegate gets the messages of
   IOBluetoothDeviceInquiryDelegate. */
/* The name of the notification that the information of a found device changed. */
#define kIOBluetoothDeviceInquiryInfoChangedNotification @"IOBluetoothDeviceInquiryInfoChanged"

@interface IOBluetoothDeviceInquiry : NSObject {
	void *_retro_IOBluetoothDeviceInquiry_reserved[16];
}
+ (IOBluetoothDeviceInquiry *)inquiryWithDelegate:(id)delegate;
- (id)initWithDelegate:(id)delegate;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The object that gets the messages of IOBluetoothDeviceInquiryDelegate. */
@property (assign) id delegate;
#else
- (id)delegate;
- (void)setDelegate:(id)delegate;
#endif
- (IOReturn)start;
- (IOReturn)stop;
- (uint8_t)setInquiryLength:(uint8_t)seconds;
- (uint8_t)inquiryLength;
- (void)setUpdateNewDeviceNames:(BOOL)inValue;
- (BOOL)updateNewDeviceNames;
- (NSArray *)foundDevices;
- (void)clearFoundDevices;
- (void)setSearchCriteria:(BluetoothServiceClassMajor)inServiceClassMajor
         majorDeviceClass:(BluetoothDeviceClassMajor)inMajorDeviceClass
         minorDeviceClass:(BluetoothDeviceClassMinor)inMinorDeviceClass;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The kinds of devices to look for (classic, low energy or both). */
- (void)setSearchType:(IOBluetoothDeviceSearchTypes)searchType;
- (IOBluetoothDeviceSearchTypes)searchType;
#endif
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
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
#endif
