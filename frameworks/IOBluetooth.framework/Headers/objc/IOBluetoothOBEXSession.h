/*
 * IOBluetoothOBEXSession.h: an OBEX session over a Bluetooth RFCOMM
 * channel.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <IOBluetooth/objc/OBEXSession.h>
#import <IOBluetooth/OBEXBluetooth.h>
#import <IOBluetooth/objc/IOBluetoothRFCOMMChannel.h>

@class IOBluetoothDevice, IOBluetoothRFCOMMChannel, IOBluetoothSDPServiceRecord;

/* An OBEX session with a Bluetooth transport. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@interface IOBluetoothOBEXSession : OBEXSession <IOBluetoothRFCOMMChannelDelegate> {
#else
@interface IOBluetoothOBEXSession : OBEXSession {
#endif
	void *_retro_IOBluetoothOBEXSession_reserved[13];
}
+ (IOBluetoothOBEXSession *)withSDPServiceRecord:(IOBluetoothSDPServiceRecord *)inSDPServiceRecord;
+ (IOBluetoothOBEXSession *)withDevice:(IOBluetoothDevice *)inDevice
                             channelID:(BluetoothRFCOMMChannelID)inRFCOMMChannelID;
+ (IOBluetoothOBEXSession *)withIncomingRFCOMMChannel:(IOBluetoothRFCOMMChannel *)inChannel
                                        eventSelector:(SEL)inEventSelector
                                       selectorTarget:(id)inEventSelectorTarget
                                               refCon:(void *)inUserRefCon;
- (id)initWithSDPServiceRecord:(IOBluetoothSDPServiceRecord *)inSDPServiceRecord;
- (id)initWithDevice:(IOBluetoothDevice *)inDevice channelID:(BluetoothRFCOMMChannelID)inChannelID;
- (id)initWithIncomingRFCOMMChannel:(IOBluetoothRFCOMMChannel *)inChannel
                      eventSelector:(SEL)inEventSelector
                     selectorTarget:(id)inEventSelectorTarget
                             refCon:(void *)inUserRefCon;
- (IOBluetoothRFCOMMChannel *)getRFCOMMChannel;
- (IOBluetoothDevice *)getDevice;
- (IOReturn)sendBufferTroughChannel;
- (void)restartTransmission;
- (BOOL)isSessionTargetAMac;
- (void)setOpenTransportConnectionAsyncSelector:(SEL)inSelector target:(id)inSelectorTarget
                                         refCon:(id)inUserRefCon;
- (void)setOBEXSessionOpenConnectionCallback:(IOBluetoothOBEXSessionOpenConnectionCallback)inCallback
                                      refCon:(void *)inUserRefCon;

/* The transport methods of OBEXSession, for the RFCOMM channel. */
- (OBEXError)sendDataToTransport:(void *)inDataToSend dataLength:(size_t)inDataLength;
- (OBEXError)openTransportConnection:(SEL)inSelector selectorTarget:(id)inTarget refCon:(void *)inUserRefCon;
- (BOOL)hasOpenTransportConnection;
- (OBEXError)closeTransportConnection;
@end
