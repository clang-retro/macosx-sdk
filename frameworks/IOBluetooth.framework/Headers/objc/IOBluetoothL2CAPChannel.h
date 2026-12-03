/*
 * IOBluetoothL2CAPChannel.h: an L2CAP channel to a remote device.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/objc/IOBluetoothObject.h>

@class IOBluetoothDevice, IOBluetoothUserNotification, IOBluetoothL2CAPChannel;

/* An L2CAP channel. The delegate gets the messages of
   IOBluetoothL2CAPChannelDelegate. */
/* The keys of the configuration dictionary of an L2CAP channel. */
#define kIOBluetoothL2CAPChannelMaxAllowedIncomingMTU @"MaxAllowedIncomingMTU"
#define kIOBluetoothL2CAPChannelDesiredOutgoingMTU @"DesiredOutgoingMTU"

/* The messages that the delegate of a channel gets. */
@protocol IOBluetoothL2CAPChannelDelegate
@optional
- (void)l2capChannelData:(IOBluetoothL2CAPChannel *)l2capChannel data:(void *)dataPointer length:(size_t)dataLength;
- (void)l2capChannelOpenComplete:(IOBluetoothL2CAPChannel *)l2capChannel status:(IOReturn)error;
- (void)l2capChannelClosed:(IOBluetoothL2CAPChannel *)l2capChannel;
- (void)l2capChannelReconfigured:(IOBluetoothL2CAPChannel *)l2capChannel;
- (void)l2capChannelWriteComplete:(IOBluetoothL2CAPChannel *)l2capChannel refcon:(void *)refcon
                           status:(IOReturn)error;
- (void)l2capChannelQueueSpaceAvailable:(IOBluetoothL2CAPChannel *)l2capChannel;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@interface IOBluetoothL2CAPChannel : IOBluetoothObject <NSPortDelegate> {
#else
@interface IOBluetoothL2CAPChannel : IOBluetoothObject {
#endif
	void *_retro_IOBluetoothL2CAPChannel_reserved[13];
}
+ (IOBluetoothUserNotification *)registerForChannelOpenNotifications:(id)object selector:(SEL)selector;
+ (IOBluetoothUserNotification *)registerForChannelOpenNotifications:(id)object selector:(SEL)selector
                                                              withPSM:(BluetoothL2CAPPSM)psm
                                                            direction:(IOBluetoothUserNotificationChannelDirection)inDirection;
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
+ (IOBluetoothL2CAPChannel *)withL2CAPChannelRef:(IOBluetoothL2CAPChannelRef)l2capChannelRef;
#endif
+ (IOBluetoothL2CAPChannel *)withObjectID:(IOBluetoothObjectID)objectID;
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
- (IOBluetoothL2CAPChannelRef)getL2CAPChannelRef;
#endif
- (IOReturn)closeChannel;
- (BluetoothL2CAPMTU)getOutgoingMTU;
- (BluetoothL2CAPMTU)getIncomingMTU;
- (IOReturn)requestRemoteMTU:(BluetoothL2CAPMTU)remoteMTU;
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
- (IOReturn)write:(void *)data length:(UInt16)length;
- (IOReturn)registerIncomingDataListener:(IOBluetoothL2CAPChannelIncomingDataListener)listener refCon:(void *)refCon;
- (NSString *)description;
#endif
- (IOBluetoothDevice *)getDevice;
- (IOBluetoothObjectID)getObjectID;
- (BluetoothL2CAPPSM)getPSM;
- (BluetoothL2CAPChannelID)getLocalChannelID;
- (BluetoothL2CAPChannelID)getRemoteChannelID;
- (BOOL)isIncoming;
- (IOBluetoothUserNotification *)registerForChannelCloseNotification:(id)observer selector:(SEL)inSelector;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
- (IOReturn)writeAsync:(void *)data length:(UInt16)length refcon:(void *)refcon;
- (IOReturn)writeSync:(void *)data length:(UInt16)length;
- (IOReturn)setDelegate:(id)channelDelegate;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040 && (MAC_OS_X_VERSION_MAX_ALLOWED < 1050 || MAC_OS_X_VERSION_MAX_ALLOWED >= 1060)
/* The 10.5 SDK does not declare these methods. */
- (IOReturn)setDelegate:(id)channelDelegate withConfiguration:(NSDictionary *)channelConfiguration;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (id)delegate;

/* The properties of 10.7. */
@property (readonly, retain) IOBluetoothDevice *device;
@property (assign, readonly) IOBluetoothObjectID objectID;
@property (assign, readonly) BluetoothL2CAPPSM PSM;
@property (assign, readonly) BluetoothL2CAPChannelID localChannelID;
@property (assign, readonly) BluetoothL2CAPChannelID remoteChannelID;
@property (readonly) BluetoothL2CAPMTU outgoingMTU;
@property (readonly) BluetoothL2CAPMTU incomingMTU;
#endif
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The methods that 10.7 deprecated. Use the delegate and the write
   methods in their place. */
@interface NSObject (IOBluetoothL2CAPChannelDeprecated)
+ (IOBluetoothL2CAPChannel *)withL2CAPChannelRef:(IOBluetoothL2CAPChannelRef)l2capChannelRef;
- (IOBluetoothL2CAPChannelRef)getL2CAPChannelRef;
- (IOReturn)registerIncomingDataListener:(IOBluetoothL2CAPChannelIncomingDataListener)listener refCon:(void *)refCon;
- (IOReturn)write:(void *)data length:(UInt16)length;
@end
#endif


#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The notifications that an L2CAP channel was published (opened) or
 * terminated (closed). The object is the channel. */
extern NSString * const IOBluetoothL2CAPChannelPublishedNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern NSString * const IOBluetoothL2CAPChannelTerminatedNotification AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
