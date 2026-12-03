/*
 * IOBluetoothDevice.h: a remote Bluetooth device: its properties, the
 * baseband connection, the SDP services and new L2CAP and RFCOMM
 * channels.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/NSObject.h>
#import <IOBluetooth/objc/IOBluetoothObject.h>

@class NSArray, NSDate, NSDictionary, NSString;
@class IOBluetoothL2CAPChannel, IOBluetoothRFCOMMChannel, IOBluetoothSDPServiceRecord, IOBluetoothSDPUUID;
@class IOBluetoothUserNotification;

/* A remote device. */
/* The names of the notifications of a device. */
#define kIOBluetoothDeviceNotificationNameConnected @"IOBluetoothDeviceConnected"
#define kIOBluetoothDeviceNotificationNameDisconnected @"IOBluetoothDeviceDisconnected"
#define kIOBluetoothDeviceNameChangedNotification @"IOBluetoothDeviceNameChanged"
#define kIOBluetoothDeviceServicesChangedNotification @"IOBluetoothDeviceServicesChanged"

@interface IOBluetoothDevice : IOBluetoothObject {
	void *_retro_IOBluetoothDevice_reserved[15];
}
+ (IOBluetoothUserNotification *)registerForConnectNotifications:(id)observer selector:(SEL)inSelector;
- (IOBluetoothUserNotification *)registerForDisconnectNotification:(id)observer selector:(SEL)inSelector;
+ (IOBluetoothDevice *)withAddress:(const BluetoothDeviceAddress *)address;
+ (IOBluetoothDevice *)withDeviceRef:(IOBluetoothDeviceRef)deviceRef;
- (IOBluetoothDeviceRef)getDeviceRef;

/* Channels. */
- (IOReturn)openL2CAPChannel:(BluetoothL2CAPPSM)psm findExisting:(BOOL)findExisting
                  newChannel:(IOBluetoothL2CAPChannel **)newChannel;
- (IOReturn)sendL2CAPEchoRequest:(void *)data length:(UInt16)length;
- (IOReturn)openRFCOMMChannel:(BluetoothRFCOMMChannelID)channelID channel:(IOBluetoothRFCOMMChannel **)rfcommChannel;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
- (IOReturn)openL2CAPChannelSync:(IOBluetoothL2CAPChannel **)newChannel withPSM:(BluetoothL2CAPPSM)psm
                        delegate:(id)channelDelegate;
- (IOReturn)openL2CAPChannelAsync:(IOBluetoothL2CAPChannel **)newChannel withPSM:(BluetoothL2CAPPSM)psm
                         delegate:(id)channelDelegate;
- (IOReturn)openRFCOMMChannelSync:(IOBluetoothRFCOMMChannel **)rfcommChannel
                    withChannelID:(BluetoothRFCOMMChannelID)channelID delegate:(id)channelDelegate;
- (IOReturn)openRFCOMMChannelAsync:(IOBluetoothRFCOMMChannel **)rfcommChannel
                     withChannelID:(BluetoothRFCOMMChannelID)channelID delegate:(id)channelDelegate;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
- (IOReturn)openL2CAPChannelSync:(IOBluetoothL2CAPChannel **)newChannel withPSM:(BluetoothL2CAPPSM)psm
               withConfiguration:(NSDictionary *)channelConfiguration delegate:(id)channelDelegate;
- (IOReturn)openL2CAPChannelAsync:(IOBluetoothL2CAPChannel **)newChannel withPSM:(BluetoothL2CAPPSM)psm
                withConfiguration:(NSDictionary *)channelConfiguration delegate:(id)channelDelegate;
#endif

/* Properties. */
- (BluetoothClassOfDevice)getClassOfDevice;
- (BluetoothServiceClassMajor)getServiceClassMajor;
- (BluetoothDeviceClassMajor)getDeviceClassMajor;
- (BluetoothDeviceClassMinor)getDeviceClassMinor;
- (NSString *)getName;
- (NSString *)getNameOrAddress;
- (NSDate *)getLastNameUpdate;
- (const BluetoothDeviceAddress *)getAddress;
- (BluetoothPageScanRepetitionMode)getPageScanRepetitionMode;
- (BluetoothPageScanPeriodMode)getPageScanPeriodMode;
- (BluetoothPageScanMode)getPageScanMode;
- (BluetoothClockOffset)getClockOffset;
- (NSDate *)getLastInquiryUpdate;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
- (NSString *)getAddressString;
#endif

/* The baseband connection. */
- (BOOL)isConnected;
- (IOReturn)openConnection;
- (IOReturn)openConnection:(id)target;
- (IOReturn)closeConnection;
- (IOReturn)remoteNameRequest:(id)target;
- (IOReturn)requestAuthentication;
- (BluetoothConnectionHandle)getConnectionHandle;
- (BOOL)isIncoming;
- (BluetoothLinkType)getLinkType;
- (BluetoothHCIEncryptionMode)getEncryptionMode;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
- (IOReturn)openConnection:(id)target withPageTimeout:(BluetoothHCIPageTimeout)pageTimeoutValue
    authenticationRequired:(BOOL)authenticationRequired;
- (IOReturn)remoteNameRequest:(id)target withPageTimeout:(BluetoothHCIPageTimeout)pageTimeoutValue;
#endif

/* SDP services. */
- (IOReturn)performSDPQuery:(id)target;
- (NSArray *)getServices;
- (NSDate *)getLastServicesUpdate;
- (IOBluetoothSDPServiceRecord *)getServiceRecordForUUID:(IOBluetoothSDPUUID *)sdpUUID;

/* Favorite, recent and paired devices. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
+ (NSArray *)favoriteDevices;
- (BOOL)isFavorite;
- (IOReturn)addToFavorites;
- (IOReturn)removeFromFavorites;
+ (NSArray *)recentDevices:(UInt32)numDevices;
- (NSDate *)getRecentAccessDate;
+ (NSArray *)pairedDevices;
- (BOOL)isPaired;
#endif
@end

/* The messages that a target of the asynchronous methods gets. */
@interface NSObject (IOBluetoothDeviceAsyncCallbacks)
- (void)remoteNameRequestComplete:(IOBluetoothDevice *)device status:(IOReturn)status;
- (void)connectionComplete:(IOBluetoothDevice *)device status:(IOReturn)status;
- (void)sdpQueryComplete:(IOBluetoothDevice *)device status:(IOReturn)status;
@end
