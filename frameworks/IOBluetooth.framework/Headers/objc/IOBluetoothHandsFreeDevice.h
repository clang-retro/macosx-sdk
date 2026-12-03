/*
 * IOBluetoothHandsFreeDevice.h: the local hands-free device role of
 * the Hands-Free Profile of Mac OS X 10.7. The computer controls the
 * calls of a remote audio gateway, for example a phone.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#ifndef _IOBLUETOOTH_OBJC_IOBLUETOOTHHANDSFREEDEVICE_H
#define _IOBLUETOOTH_OBJC_IOBLUETOOTHHANDSFREEDEVICE_H

#import <IOBluetooth/objc/IOBluetoothHandsFree.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* The audio play-through controller of a hands-free device. It is private. */
@class CAPlayThroughController;

/* A hands-free device that controls the calls of a remote phone. */
@interface IOBluetoothHandsFreeDevice : IOBluetoothHandsFree {
@private
	void *_retro_IOBluetoothHandsFreeDevice_reserved[4];
}
/* Make a hands-free device for the remote phone DEVICE. */
- (id)initWithDevice:(IOBluetoothDevice *)device delegate:(id)delegate;
/* Send the AT command ATCOMMAND, and wait TIMEOUT seconds for the
 * response. Then send SELECTOR to TARGET. */
- (void)sendATCommand:(NSString *)atCommand timeout:(float)timeout selector:(SEL)selector target:(id)target;
/* Dial the number ANUMBER, or the number at MEMORYLOCATION, or the last number. */
- (void)dialNumber:(NSString *)aNumber;
- (void)memoryDial:(int)memoryLocation;
- (void)redial;
/* End the current call. */
- (void)endCall;
/* Accept the incoming call, on the computer or on the phone. */
- (void)acceptCall;
- (void)acceptCallOnPhone;
/* Hold the active calls, and accept the held or waiting call. */
- (void)holdCall;
/* Release the held calls, or the active calls, or the call INDEX. */
- (void)releaseHeldCalls;
- (void)releaseActiveCalls;
- (void)releaseCall:(int)index;
/* Hold all the calls, but not the call INDEX. */
- (void)placeAllOthersOnHold:(int)index;
/* Add a held call to the conversation. */
- (void)addHeldCall;
/* Connect the two calls and disconnect the computer from them. */
- (void)callTransfer;
/* Send the DTMF tone CHARACTER. */
- (void)sendDTMF:(NSString *)character;
/* Move the audio of the call to the computer or to the phone. */
- (void)transferAudioToComputer;
- (void)transferAudioToPhone;
/* Send the SMS message AMESSAGE to the number ANUMBER. */
- (void)sendSMS:(NSString *)aNumber message:(NSString *)aMessage;
/* Send the AT command ATCOMMAND to the phone. */
- (void)sendATCommand:(NSString *)atCommand;
/* Ask the phone for the list of current calls and the subscriber number. */
- (void)currentCallList;
- (void)subscriberNumber;
@end

/* The messages that the delegate of a hands-free device can get. */
@protocol IOBluetoothHandsFreeDeviceDelegate <IOBluetoothHandsFreeDelegate>
@optional
- (void)handsFree:(IOBluetoothHandsFreeDevice *)device isServiceAvailable:(NSNumber *)isServiceAvailable;
- (void)handsFree:(IOBluetoothHandsFreeDevice *)device isCallActive:(NSNumber *)isCallActive;
- (void)handsFree:(IOBluetoothHandsFreeDevice *)device callSetupMode:(NSNumber *)callSetupMode;
- (void)handsFree:(IOBluetoothHandsFreeDevice *)device callHoldState:(NSNumber *)callHoldState;
- (void)handsFree:(IOBluetoothHandsFreeDevice *)device signalStrength:(NSNumber *)signalStrength;
- (void)handsFree:(IOBluetoothHandsFreeDevice *)device isRoaming:(NSNumber *)isRoaming;
- (void)handsFree:(IOBluetoothHandsFreeDevice *)device batteryCharge:(NSNumber *)batteryCharge;
- (void)handsFree:(IOBluetoothHandsFreeDevice *)device currentCall:(NSDictionary *)currentCall;
- (void)handsFree:(IOBluetoothHandsFreeDevice *)device subscriberNumber:(NSString *)subscriberNumber;
- (void)handsFree:(IOBluetoothHandsFreeDevice *)device incomingSMS:(NSDictionary *)sms;
- (void)handsFree:(IOBluetoothHandsFreeDevice *)device unhandledResultCode:(NSString *)resultCode;
@end

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1070 */

#endif /* _IOBLUETOOTH_OBJC_IOBLUETOOTHHANDSFREEDEVICE_H */
