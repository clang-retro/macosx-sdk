/*
 * IOBluetoothOBEXSession.h: an OBEX session over a Bluetooth RFCOMM
 * channel.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <IOBluetooth/objc/OBEXSession.h>
#import <IOBluetooth/OBEXBluetooth.h>

@class IOBluetoothDevice, IOBluetoothRFCOMMChannel, IOBluetoothSDPServiceRecord;

/* An OBEX session with a Bluetooth transport. */
@interface IOBluetoothOBEXSession : OBEXSession {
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
                                         refCon:(void *)inUserRefCon;
- (void)setOBEXSessionOpenConnectionCallback:(IOBluetoothOBEXSessionOpenConnectionCallback)inCallback
                                      refCon:(void *)inUserRefCon;
@end
