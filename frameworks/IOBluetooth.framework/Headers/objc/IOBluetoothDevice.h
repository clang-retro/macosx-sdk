/*
 * IOBluetoothDevice.h: a remote Bluetooth device: its properties, the
 * baseband connection, the SDP services and new L2CAP and RFCOMM
 * channels.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/objc/IOBluetoothObject.h>

@class IOBluetoothDevice, IOBluetoothL2CAPChannel, IOBluetoothRFCOMMChannel, IOBluetoothSDPServiceRecord, IOBluetoothSDPUUID;
@class IOBluetoothUserNotification, IOBluetoothRFCOMMConnection;

/* A remote device. */
/* The names of the notifications of a device. */
#define kIOBluetoothDeviceNotificationNameConnected @"IOBluetoothDeviceConnected"
#define kIOBluetoothDeviceNotificationNameDisconnected @"IOBluetoothDeviceDisconnected"
#define kIOBluetoothDeviceNameChangedNotification @"IOBluetoothDeviceNameChanged"
#define kIOBluetoothDeviceServicesChangedNotification @"IOBluetoothDeviceServicesChanged"

/* The messages that a target of the asynchronous methods gets. */
@protocol IOBluetoothDeviceAsyncCallbacks
- (void)remoteNameRequestComplete:(IOBluetoothDevice *)device status:(IOReturn)status;
- (void)connectionComplete:(IOBluetoothDevice *)device status:(IOReturn)status;
- (void)sdpQueryComplete:(IOBluetoothDevice *)device status:(IOReturn)status;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@interface IOBluetoothDevice : IOBluetoothObject <NSCoding> {
#else
@interface IOBluetoothDevice : IOBluetoothObject {
#endif
	void *_retro_IOBluetoothDevice_reserved[15];
}
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
- (id)initWithCoder:(NSCoder *)coder;
- (void)encodeWithCoder:(NSCoder *)coder;
- (NSString *)description;
- (BOOL)isEqual:(id)cmpObject;
#endif
- (id)awakeAfterUsingCoder:(NSCoder *)coder;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
+ (IOBluetoothDevice *)deviceWithAddress:(const BluetoothDeviceAddress *)address;
+ (IOBluetoothDevice *)deviceWithAddressString:(NSString *)address;
#endif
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
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040 && (MAC_OS_X_VERSION_MAX_ALLOWED < 1050 || MAC_OS_X_VERSION_MAX_ALLOWED >= 1060)
/* The 10.5 SDK does not declare these methods. */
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
+ (NSArray *)recentDevices:(unsigned long)numDevices;
- (NSDate *)recentAccessDate;
+ (NSArray *)pairedDevices;
- (BOOL)isPaired;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (IOReturn)setSupervisionTimeout:(UInt16)timeout;

/* The name of the device, and the name or else the address. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@property (readonly, copy) NSString *name;
#else
@property (readonly) NSString *name;
#endif
@property (readonly) NSString *nameOrAddress;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The properties of 10.7. */
@property (readonly, retain) NSDate *lastNameUpdate;
@property (readonly) NSString *addressString;
@property (readonly) BluetoothClassOfDevice classOfDevice;
@property (readonly) BluetoothServiceClassMajor serviceClassMajor;
@property (readonly) BluetoothDeviceClassMajor deviceClassMajor;
@property (readonly) BluetoothDeviceClassMinor deviceClassMinor;
@property (assign, readonly) BluetoothConnectionHandle connectionHandle;
@property (readonly, retain) NSArray *services;

/* The signal strength of the connection, and the raw value of the
   controller. */
- (BluetoothHCIRSSIValue)RSSI;
- (BluetoothHCIRSSIValue)rawRSSI;

/* Make an SDP query for the services with the UUIDs in UUIDARRAY. */
- (IOReturn)performSDPQuery:(id)target uuids:(NSArray *)uuidArray;
#endif
@end
