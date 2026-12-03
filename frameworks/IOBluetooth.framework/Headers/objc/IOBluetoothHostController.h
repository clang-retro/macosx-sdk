/*
 * IOBluetoothHostController.h: the local Bluetooth host controller
 * (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/Bluetooth.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

@class IOBluetoothDevice;

/* The local host controller. */
@interface IOBluetoothHostController : NSObject {
	void *_retro_IOBluetoothHostController_reserved[11];
}
+ (IOBluetoothHostController *)defaultController;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The object that gets the messages of IOBluetoothHostControllerDelegate. */
@property (assign) id delegate;
/* The power state of the controller. */
@property (readonly) BluetoothHCIPowerState powerState;
#else
- (id)delegate;
- (void)setDelegate:(id)delegate;
#endif
- (BluetoothClassOfDevice)classOfDevice;
- (IOReturn)setClassOfDevice:(BluetoothClassOfDevice)classOfDevice forTimeInterval:(NSTimeInterval)seconds;
- (NSString *)addressAsString;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (NSString *)nameAsString;
#endif
- (IOReturn)getAddress:(BluetoothDeviceAddress *)outAddress;
- (NSString *)name;
- (IOReturn)getSupportedFeatures:(BluetoothHCISupportedFeatures *)outFeatures;

/* Read the link quality and the signal strength of the connection to
   DEVICE. The delegate gets the result. */
- (IOReturn)readLinkQualityForDevice:(IOBluetoothDevice *)device;
- (IOReturn)readRSSIForDevice:(IOBluetoothDevice *)device;
@end

/* The messages that the delegate of a controller gets. */
@interface NSObject (IOBluetoothHostControllerDelegate)
- (void)controllerClassOfDeviceReverted:(id)sender;
- (void)readRSSIForDeviceComplete:(id)controller device:(IOBluetoothDevice *)device
                             info:(BluetoothHCIRSSIInfo *)info error:(IOReturn)error;
- (void)readLinkQualityForDeviceComplete:(id)controller device:(IOBluetoothDevice *)device
                                    info:(BluetoothHCILinkQualityInfo *)info error:(IOReturn)error;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The notifications that the local host controller was powered on or off. */
extern NSString * const IOBluetoothHostControllerPoweredOnNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern NSString * const IOBluetoothHostControllerPoweredOffNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#endif
