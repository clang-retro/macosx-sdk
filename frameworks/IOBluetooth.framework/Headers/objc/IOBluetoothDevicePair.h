/*
 * IOBluetoothDevicePair.h: the pairing of the local device with a
 * remote device (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/NSObject.h>
#import <IOBluetooth/Bluetooth.h>

@class IOBluetoothDevice;

/* A pairing operation. The delegate gets the messages of
   IOBluetoothDevicePairDelegate. */
@interface IOBluetoothDevicePair : NSObject {
	void *_retro_IOBluetoothDevicePair_reserved[6];
}
+ (id)pairWithDevice:(IOBluetoothDevice *)device;
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (IOReturn)start;
- (void)stop;
- (IOBluetoothDevice *)device;
- (void)setDevice:(IOBluetoothDevice *)inDevice;
- (void)replyPINCode:(ByteCount)PINCodeSize PINCode:(BluetoothPINCode *)PINCode;
- (void)replyUserConfirmation:(BOOL)reply;
@end

/* The messages that the delegate gets. */
@interface NSObject (IOBluetoothDevicePairDelegate)
- (void)devicePairingStarted:(id)sender;
- (void)devicePairingConnecting:(id)sender;
- (void)devicePairingPINCodeRequest:(id)sender;
- (void)devicePairingUserConfirmationRequest:(id)sender numericValue:(UInt32)numericValue;
- (void)devicePairingUserPasskeyNotification:(id)sender passkey:(UInt32)passkey;
- (void)devicePairingFinished:(id)sender error:(IOReturn)error;
- (void)deviceSimplePairingComplete:(id)sender status:(BluetoothHCIStatus)status;
@end
