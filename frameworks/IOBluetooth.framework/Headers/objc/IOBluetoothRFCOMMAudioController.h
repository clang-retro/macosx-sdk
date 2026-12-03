/*
 * IOBluetoothRFCOMMAudioController.h: the base class of the audio
 * profiles that use an RFCOMM channel for control and an SCO
 * connection for audio (Headset and Hands-Free gateway), Mac OS X 10.6
 * and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#ifndef _IOBLUETOOTH_OBJC_IOBLUETOOTHRFCOMMAUDIOCONTROLLER_H
#define _IOBLUETOOTH_OBJC_IOBLUETOOTHRFCOMMAUDIOCONTROLLER_H

#import <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

#import <Foundation/NSObject.h>
#import <CoreAudio/AudioHardware.h>
#import <IOBluetooth/Bluetooth.h>
#import <IOBluetooth/objc/IOBluetoothDevice.h>
#import <IOBluetooth/objc/IOBluetoothRFCOMMChannel.h>
#import <IOBluetooth/objc/IOBluetoothUserNotification.h>

@class IOBluetoothSCOAudioDevice;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The name of the notification that the controller sends when the
 * user pushes the button of the remote device. */
#define kIOBluetoothRFCOMMAudioControllerButtonPressedNotification @"IOBluetoothRFCOMMAudioControllerButtonPressed"
#endif

/* The public properties of the SCO audio driver. */
enum IOBluetoothSCODriverPropertiesPublic {
	kIOBluetoothSCOAudioDriverPropertyUsesExternalErrorUI         = 'scoa',
	kIOBluetoothSCOAudioDriverPropertyNotificationDeviceOpenResult = 'scor'
};

/* A connection to a remote audio device. The controller opens the
 * baseband connection, the RFCOMM channel and the SCO connection. */
@interface IOBluetoothRFCOMMAudioController : NSObject {
@private
	void *_retro_IOBluetoothRFCOMMAudioController_reserved[16];
}
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The delegate, which gets the messages of IOBluetoothRFCOMMAudioDelegate. */
@property(assign) id delegate;

/* Give the identifier of the audio driver for the device DEVICE. */
+ (NSString *)getDriverIDForDevice:(IOBluetoothDevice *)device;
#endif
/* Make a controller that connects to the device DEVICE. */
- (id)initForConnectionToDevice:(IOBluetoothDevice *)device delegate:(id)delegate;
/* Make a controller for the device DEVICE, which opened the RFCOMM
 * channel CHANNELID to the computer. */
- (id)initWithIncomingDevice:(IOBluetoothDevice *)device
     incomingRFCOMMChannelID:(BluetoothRFCOMMChannelID)channelID delegate:(id)delegate;
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
/* Release the controller. */
- (void)dealloc;
/* Set the delegate, which gets the messages of IOBluetoothRFCOMMAudioDelegate. */
- (void)setDelegate:(id)delegate;
#endif
/* Give the remote device. */
- (IOBluetoothDevice *)getBluetoothDevice;
/* Open, close and examine the baseband connection. */
- (BOOL)isDeviceConnected;
- (IOReturn)openDeviceConnection;
- (IOReturn)closeDeviceConnection;
/* Open, close and examine the RFCOMM channel. */
- (BOOL)isRFCOMMChannelOpen;
- (IOReturn)openRFCOMMChannel;
- (IOReturn)closeRFCOMMChannel;
/* Give the RFCOMM channel IDs of the incoming and outgoing channels. */
- (BluetoothRFCOMMChannelID)getIncomingRFCOMMChannelID;
- (BluetoothRFCOMMChannelID)getOutgoingRFCOMMChannelID;
/* Open, close and examine the SCO connection. */
- (BOOL)isSCOConnected;
- (IOReturn)openSCOConnection;
- (IOReturn)closeSCOConnection;
/* Give the Core Audio device of the SCO connection. */
- (AudioDeviceID)getAudioDeviceID;
/* Send LENGTH bytes of DATA on the RFCOMM channel. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (IOReturn)sendRFCOMMData:(const void *)data length:(uint16_t)length;
#else
- (IOReturn)sendRFCOMMData:(const void *)data length:(UInt16)length;
#endif
/* Handle an RFCOMM channel that a remote device opened. */
- (void)handleIncomingRFCOMMChannelOpened:(IOBluetoothUserNotification *)inNotification
                                  channel:(IOBluetoothRFCOMMChannel *)newRFCOMMChannel;
/* Set the RFCOMM channel of the controller. */
- (void)setRFCOMMChannel:(IOBluetoothRFCOMMChannel *)rfcommChannel;
/* The RFCOMM channel delegate messages. Subclasses can override them. */
- (void)rfcommChannelData:(IOBluetoothRFCOMMChannel *)rfcommChannel data:(void *)dataPointer length:(size_t)dataLength;
- (void)rfcommChannelOpenComplete:(IOBluetoothRFCOMMChannel *)rfcommChannel status:(IOReturn)error;
- (void)rfcommChannelClosed:(IOBluetoothRFCOMMChannel *)rfcommChannel;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The messages that the delegate of an audio controller can get. */
@protocol IOBluetoothRFCOMMAudioDelegate <NSObject>
@optional
#else
/* The messages that the delegate of an audio controller can get. */
@interface NSObject (IOBluetoothRFCOMMAudioDelegate)
#endif
/* The baseband connection opened or closed, with the status STATUS. */
- (void)audioDevice:(id)device deviceConnectionOpened:(IOReturn)status;
- (void)audioDevice:(id)device deviceConnectionClosed:(IOReturn)status;
/* The RFCOMM channel opened or closed, with the status STATUS. */
- (void)audioDevice:(id)device rfcommChannelOpened:(IOReturn)status;
- (void)audioDevice:(id)device rfcommChannelClosed:(IOReturn)status;
/* The service level connection opened or closed, with the status STATUS. */
- (void)audioDevice:(id)device serviceLevelConnectionOpened:(IOReturn)status;
- (void)audioDevice:(id)device serviceLevelConnectionClosed:(IOReturn)status;
/* The SCO connection opened or closed, with the status STATUS. */
- (void)audioDevice:(id)device scoConnectionOpened:(IOReturn)status;
- (void)audioDevice:(id)device scoConnectionClosed:(IOReturn)status;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The SCO audio is complete, with the status STATUS. */
- (void)audioDevice:(id)device scoDone:(IOReturn)status;
#else
/* The service level connection is complete, with the status STATUS. */
- (void)audioDevice:(id)device serviceLevelConnectionComplete:(IOReturn)status;
#endif
@end

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1060 */

#endif /* _IOBLUETOOTH_OBJC_IOBLUETOOTHRFCOMMAUDIOCONTROLLER_H */
