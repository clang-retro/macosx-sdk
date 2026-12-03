/*
 * IOBluetoothHandsFreeAudioGateway.h: the local audio gateway role of
 * the Hands-Free Profile of Mac OS X 10.7. The computer acts as the
 * phone of a remote hands-free device, for example a headset.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#ifndef _IOBLUETOOTH_OBJC_IOBLUETOOTHHANDSFREEAUDIOGATEWAY_H
#define _IOBLUETOOTH_OBJC_IOBLUETOOTHHANDSFREEAUDIOGATEWAY_H

#import <IOBluetooth/objc/IOBluetoothHandsFree.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* An audio gateway for a remote hands-free device. */
@interface IOBluetoothHandsFreeAudioGateway : IOBluetoothHandsFree {
@private
	void *_retro_IOBluetoothHandsFreeAudioGateway_reserved[4];
}
/* Make an audio gateway for the remote hands-free device DEVICE. */
- (id)initWithDevice:(IOBluetoothDevice *)device delegate:(id)inDelegate;
/* Make the indicator INDICATORNAME with the range MIN to MAX and the value CURRENTVALUE. */
- (void)createIndicator:(NSString *)indicatorName min:(int)minValue max:(int)maxValue
           currentValue:(int)currentValue;
/* Handle an AT command that the gateway does not handle itself. */
- (void)processATCommand:(NSString *)atCommand;
/* Send OK, a response, or a response and OK, to the remote device. */
- (void)sendOKResponse;
- (void)sendResponse:(NSString *)response;
- (void)sendResponse:(NSString *)response withOK:(BOOL)withOK;
@end

/* The messages that the delegate of an audio gateway can get. */
@protocol IOBluetoothHandsFreeAudioGatewayDelegate
@optional
- (void)handsFree:(IOBluetoothHandsFreeAudioGateway *)device hangup:(NSNumber *)hangup;
- (void)handsFree:(IOBluetoothHandsFreeAudioGateway *)device redial:(NSNumber *)redial;
@end

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1070 */

#endif /* _IOBLUETOOTH_OBJC_IOBLUETOOTHHANDSFREEAUDIOGATEWAY_H */
