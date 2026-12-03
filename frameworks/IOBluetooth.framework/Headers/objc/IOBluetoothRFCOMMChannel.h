/*
 * IOBluetoothRFCOMMChannel.h: an RFCOMM channel (a serial port
 * emulation) to a remote device.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/objc/IOBluetoothObject.h>

@class IOBluetoothDevice, IOBluetoothUserNotification, IOBluetoothRFCOMMChannel;

/* An RFCOMM channel. The delegate gets the messages of
   IOBluetoothRFCOMMChannelDelegate. */
/* The messages that the delegate of a channel gets. */
@protocol IOBluetoothRFCOMMChannelDelegate
@optional
- (void)rfcommChannelData:(IOBluetoothRFCOMMChannel *)rfcommChannel data:(void *)dataPointer length:(size_t)dataLength;
- (void)rfcommChannelOpenComplete:(IOBluetoothRFCOMMChannel *)rfcommChannel status:(IOReturn)error;
- (void)rfcommChannelClosed:(IOBluetoothRFCOMMChannel *)rfcommChannel;
- (void)rfcommChannelControlSignalsChanged:(IOBluetoothRFCOMMChannel *)rfcommChannel;
- (void)rfcommChannelFlowControlChanged:(IOBluetoothRFCOMMChannel *)rfcommChannel;
- (void)rfcommChannelWriteComplete:(IOBluetoothRFCOMMChannel *)rfcommChannel refcon:(void *)refcon
                            status:(IOReturn)error;
- (void)rfcommChannelQueueSpaceAvailable:(IOBluetoothRFCOMMChannel *)rfcommChannel;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@interface IOBluetoothRFCOMMChannel : IOBluetoothObject <NSPortDelegate> {
#else
@interface IOBluetoothRFCOMMChannel : IOBluetoothObject {
#endif
	void *_retro_IOBluetoothRFCOMMChannel_reserved[14];
}
+ (IOBluetoothUserNotification *)registerForChannelOpenNotifications:(id)object selector:(SEL)selector;
+ (IOBluetoothUserNotification *)registerForChannelOpenNotifications:(id)object selector:(SEL)selector
                                                        withChannelID:(BluetoothRFCOMMChannelID)channelID
                                                            direction:(IOBluetoothUserNotificationChannelDirection)inDirection;
+ (IOBluetoothRFCOMMChannel *)withRFCOMMChannelRef:(IOBluetoothRFCOMMChannelRef)rfcommChannelRef;
+ (IOBluetoothRFCOMMChannel *)withObjectID:(IOBluetoothObjectID)objectID;
- (IOBluetoothRFCOMMChannelRef)getRFCOMMChannelRef;
- (IOReturn)closeChannel;
- (BOOL)isOpen;
- (BluetoothRFCOMMMTU)getMTU;
- (BOOL)isTransmissionPaused;
- (IOReturn)write:(void *)data length:(UInt16)length sleep:(BOOL)sleep;
- (IOReturn)writeSimple:(void *)data length:(UInt16)length sleep:(BOOL)sleep bytesSent:(UInt32 *)numBytesSent;
- (IOReturn)setSerialParameters:(UInt32)speed dataBits:(UInt8)nBits parity:(BluetoothRFCOMMParityType)parity
                       stopBits:(UInt8)bitStop;
- (IOReturn)sendRemoteLineStatus:(BluetoothRFCOMMLineStatus)lineStatus;
- (IOReturn)registerIncomingDataListener:(IOBluetoothRFCOMMChannelIncomingDataListener)listener
                                  refCon:(void *)refCon;
- (IOReturn)registerIncomingEventListener:(IOBluetoothRFCOMMChannelIncomingEventListener)listener
                                   refCon:(void *)refCon;
- (BluetoothRFCOMMChannelID)getChannelID;
- (BOOL)isIncoming;
- (IOBluetoothDevice *)getDevice;
- (IOBluetoothObjectID)getObjectID;
- (IOBluetoothUserNotification *)registerForChannelCloseNotification:(id)observer selector:(SEL)inSelector;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
- (IOReturn)writeAsync:(void *)data length:(UInt16)length refcon:(void *)refcon;
- (IOReturn)writeSync:(void *)data length:(UInt16)length;
- (IOReturn)setDelegate:(id)delegate;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (id)delegate;
#endif
@end

