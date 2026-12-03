/*
 * IOBluetoothHostController.h: the local Bluetooth host controller
 * (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSDate.h>
#import <IOBluetooth/Bluetooth.h>

@class NSString;

/* The local host controller. */
@interface IOBluetoothHostController : NSObject {
	void *_retro_IOBluetoothHostController_reserved[11];
}
+ (IOBluetoothHostController *)defaultController;
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (BluetoothHCIPowerState)powerState;
- (BluetoothClassOfDevice)classOfDevice;
- (IOReturn)setClassOfDevice:(BluetoothClassOfDevice)classOfDevice forTimeInterval:(NSTimeInterval)seconds;
- (NSString *)addressAsString;
- (NSString *)nameAsString;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The notifications that the local host controller was powered on or off. */
extern NSString * const IOBluetoothHostControllerPoweredOnNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern NSString * const IOBluetoothHostControllerPoweredOffNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif
