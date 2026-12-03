/*
 * IOBluetoothDevicePair.h: the pairing of the local device with a
 * remote device (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/Bluetooth.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

@class IOBluetoothDevice, NSString;

/* The messages that the delegate of a pairing gets. */
@protocol IOBluetoothDevicePairDelegate
@optional
- (void)devicePairingStarted:(id)sender;
- (void)devicePairingConnecting:(id)sender;
- (void)devicePairingPINCodeRequest:(id)sender;
- (void)devicePairingUserConfirmationRequest:(id)sender numericValue:(BluetoothNumericValue)numericValue;
- (void)devicePairingUserPasskeyNotification:(id)sender passkey:(BluetoothPasskey)passkey;
- (void)devicePairingFinished:(id)sender error:(IOReturn)error;
@end

/* A pairing operation. The delegate gets the messages of
   IOBluetoothDevicePairDelegate. */
@interface IOBluetoothDevicePair : NSObject {
	void *_retro_IOBluetoothDevicePair_reserved[6];
}
/* The object that gets the messages of IOBluetoothDevicePairDelegate. */
@property (assign) id delegate;
+ (IOBluetoothDevicePair *)pairWithDevice:(IOBluetoothDevice *)device;
- (IOReturn)start;
- (IOBluetoothDevice *)device;
- (void)setDevice:(IOBluetoothDevice *)inDevice;
- (void)replyPINCode:(ByteCount)PINCodeSize PINCode:(BluetoothPINCode *)PINCode;
- (void)replyUserConfirmation:(BOOL)reply;
@end

#endif
