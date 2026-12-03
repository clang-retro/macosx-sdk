/*
 * IOBluetoothUserLib.h: the C interface of the IOBluetooth framework:
 * remote devices, L2CAP and RFCOMM channels, SDP service records, UUIDs
 * and data elements, device inquiries, notifications and the local
 * host controller.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#ifndef __IOBLUETOOTH_IOBLUETOOTHUSERLIB_H__
#define __IOBLUETOOTH_IOBLUETOOTHUSERLIB_H__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOReturn.h>
#include <IOKit/IOTypes.h>
#include <IOBluetooth/Bluetooth.h>
#include <IOBluetooth/IOBluetoothTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The opaque references of the C interface. Each one (except the
   inquiry reference) points to the same opaque type as
   IOBluetoothObjectRef. IOBluetoothObjectRetain and
   IOBluetoothObjectRelease manage its life. */
typedef struct OpaqueIOBluetoothObjectRef *IOBluetoothObjectRef;
typedef struct OpaqueIOBluetoothObjectRef *IOBluetoothDeviceRef;
typedef struct OpaqueIOBluetoothObjectRef *IOBluetoothL2CAPChannelRef;
typedef struct OpaqueIOBluetoothObjectRef *IOBluetoothRFCOMMChannelRef;
typedef struct OpaqueIOBluetoothObjectRef *IOBluetoothSDPServiceRecordRef;
typedef struct OpaqueIOBluetoothObjectRef *IOBluetoothSDPUUIDRef;
typedef struct OpaqueIOBluetoothObjectRef *IOBluetoothSDPDataElementRef;
typedef struct OpaqueIOBluetoothObjectRef *IOBluetoothUserNotificationRef;
typedef struct OpaqueIOBluetoothDeviceInquiryRef *IOBluetoothDeviceInquiryRef;

/* The direction of the channels that a channel open notification reports. */
typedef enum IOBluetoothUserNotificationChannelDirection {
	kIOBluetoothUserNotificationChannelDirectionAny = 0,
	kIOBluetoothUserNotificationChannelDirectionIncoming = 1,
	kIOBluetoothUserNotificationChannelDirectionOutgoing = 2
} IOBluetoothUserNotificationChannelDirection;

/* The events of an L2CAP channel. */
typedef enum IOBluetoothL2CAPChannelEventType {
	kIOBluetoothL2CAPChannelEventTypeData = 0x0001,
	kIOBluetoothL2CAPChannelEventTypeOpenComplete = 0x0002,
	kIOBluetoothL2CAPChannelEventTypeClosed = 0x0003,
	kIOBluetoothL2CAPChannelEventTypeReconfigured = 0x0004,
	kIOBluetoothL2CAPChannelEventTypeWriteComplete = 0x0005,
	kIOBluetoothL2CAPChannelEventTypeQueueSpaceAvailable = 0x0006
} IOBluetoothL2CAPChannelEventType;

/* The data of an L2CAP data event. */
typedef struct IOBluetoothL2CAPChannelDataBlock {
	void *dataPtr;
	size_t dataSize;
} IOBluetoothL2CAPChannelDataBlock;

/* An event of an L2CAP channel. */
typedef struct IOBluetoothL2CAPChannelEvent {
	IOBluetoothL2CAPChannelEventType eventType;
	union {
		IOBluetoothL2CAPChannelDataBlock data;
		void *writeRefCon;
		UInt8 padding[32];
	} u;
	IOReturn status;
} IOBluetoothL2CAPChannelEvent;

/* The events of an RFCOMM channel. */
typedef enum IOBluetoothRFCOMMChannelEventType {
	kIOBluetoothRFCOMMChannelEventTypeData = 0x0000,
	kIOBluetoothRFCOMMChannelEventTypeFlowControlChanged = 0x0001,
	kIOBluetoothRFCOMMChannelEventTypeClosed = 0x0002,
	kIOBluetoothRFCOMMChannelEventTypeOpenComplete = 0x0003,
	kIOBluetoothRFCOMMChannelEventTypeControlSignalsChanged = 0x0004,
	kIOBluetoothRFCOMMChannelEventTypeWriteComplete = 0x0005,
	kIOBluetoothRFCOMMChannelEventTypeQueueSpaceAvailable = 0x0006
} IOBluetoothRFCOMMChannelEventType;

/* The data of an RFCOMM data event. */
typedef struct IOBluetoothRFCOMMDataBlock {
	void *dataPtr;
	UInt32 dataSize;
} IOBluetoothRFCOMMDataBlock;

/* An event of an RFCOMM channel. */
typedef struct IOBluetoothRFCOMMChannelEvent {
	IOBluetoothRFCOMMChannelEventType eventType;
	union {
		IOBluetoothRFCOMMDataBlock data;
		void *writeRefCon;
		UInt8 padding[32];
	} u;
	IOReturn status;
} IOBluetoothRFCOMMChannelEvent;

/* The values of the callback arguments when there is no callback. */
#define kNoNotifyProc NULL
#define kNoUserRefCon NULL

/* The largest number of RFCOMM channels on each side of a connection. */
#define kMaxChannelIDPerSide 31

/* Return TRUE when CHANNEL is a valid RFCOMM channel identifier (1 to 30). */
#define RFCOMM_CHANNEL_ID_IS_VALID(CHANNEL) (( CHANNEL >= 1 ) && ( CHANNEL <= 30 ))

/* The largest length of a string of the transport information. */
#define kInfoStringMaxLength 25

/* Return TRUE when _pduID is an SDP request or response. */
#define IS_REQUEST_PDU(_pduID) ( ( _pduID == kBluetoothSDPPDUIDServiceSearchRequest ) || ( _pduID == kBluetoothSDPPDUIDServiceAttributeRequest ) || ( _pduID == kBluetoothSDPPDUIDServiceSearchAttributeRequest ) )
#define IS_RESPONSE_PDU(_pduID) ( ( _pduID == kBluetoothSDPPDUIDErrorResponse ) || ( _pduID == kBluetoothSDPPDUIDServiceSearchResponse ) || ( _pduID == kBluetoothSDPPDUIDServiceAttributeResponse ) || ( _pduID == kBluetoothSDPPDUIDServiceSearchAttributeResponse ) )

/* The old names of the RFCOMM channel events. */
typedef IOBluetoothRFCOMMChannelEventType IOBluetoothRFCOMMEvent;
enum {
	kIOBluetoothRFCOMMNewDataEvent = 0,
	kIOBluetoothRFCOMMFlowControlChangedEvent = 1,
	kIOBluetoothRFCOMMChannelTerminatedEvent = 2
};

/* The flow control states of an RFCOMM channel. */
typedef enum IOBluetoothRFCOMMFlowControlStatus {
	kIOBluetoothRFCOMMChannelFlowControlStatusIsOff = 0,
	kIOBluetoothRFCOMMChannelFlowControlStatusIsOn = 1
} IOBluetoothRFCOMMFlowControlStatus;

/* The options of a device search. */
typedef UInt32 IOBluetoothDeviceSearchOptions;
enum {
	kSearchOptionsNone = 0,
	kSearchOptionsAlwaysStartInquiry = 1 << 0,
	kSearchOptionsDiscardCachedResults = 1 << 1
};

/* The attributes of a device that a device search looks for. */
typedef struct IOBluetoothDeviceSearchDeviceAttributes IOBluetoothDeviceSearchDeviceAttributes;
struct IOBluetoothDeviceSearchDeviceAttributes {
	BluetoothDeviceAddress address;
	BluetoothDeviceName name;
	BluetoothServiceClassMajor serviceClassMajor;
	BluetoothDeviceClassMajor deviceClassMajor;
	BluetoothDeviceClassMinor deviceClassMinor;
};

/* The parameters of a device search. */
typedef struct IOBluetoothDeviceSearchAttributes IOBluetoothDeviceSearchAttributes;
struct IOBluetoothDeviceSearchAttributes {
	IOBluetoothDeviceSearchOptions options;
	IOItemCount maxResults;
	IOItemCount deviceAttributeCount;
	IOBluetoothDeviceSearchDeviceAttributes *attributeList;
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The kinds of devices that a device inquiry looks for. */
typedef UInt32 IOBluetoothDeviceSearchTypes;
enum {
	kIOBluetoothDeviceSearchClassic = 1
};
#endif

/* The callbacks. */
typedef void (*IOBluetoothUserNotificationCallback)(void *userRefCon, IOBluetoothUserNotificationRef inRef,
                                                    IOBluetoothObjectRef objectRef);
typedef void (*IOBluetoothRemoteNameRequestCallback)(void *userRefCon, IOBluetoothDeviceRef deviceRef,
                                                     IOReturn status);
typedef void (*IOBluetoothCreateConnectionCallback)(void *userRefCon, IOBluetoothDeviceRef deviceRef,
                                                    IOReturn status);
typedef void (*IOBluetoothSDPQueryCallback)(void *userRefCon, IOBluetoothDeviceRef deviceRef, IOReturn status);
typedef void (*IOBluetoothL2CAPChannelIncomingDataListener)(IOBluetoothL2CAPChannelRef l2capChannel, void *data,
                                                            UInt16 length, void *refCon);
typedef void (*IOBluetoothL2CAPChannelIncomingEventListener)(IOBluetoothL2CAPChannelRef l2capChannel, void *refCon,
                                                             IOBluetoothL2CAPChannelEvent *event);
typedef void (*IOBluetoothRFCOMMChannelIncomingDataListener)(IOBluetoothRFCOMMChannelRef rfcommChannel, void *data,
                                                             UInt16 length, void *refCon);
typedef void (*IOBluetoothRFCOMMChannelIncomingEventListener)(IOBluetoothRFCOMMChannelRef rfcommChannel,
                                                              void *refCon, IOBluetoothRFCOMMChannelEvent *event);

/* Objects. */
extern IOBluetoothObjectRef IOBluetoothObjectRetain(IOBluetoothObjectRef bluetoothObject);
extern void IOBluetoothObjectRelease(IOBluetoothObjectRef bluetoothObject);

/* Notifications. */
extern void IOBluetoothUserNotificationUnregister(IOBluetoothUserNotificationRef notificationRef);
extern IOBluetoothUserNotificationRef IOBluetoothRegisterForDeviceConnectNotifications(
	IOBluetoothUserNotificationCallback callback, void *inRefCon);
extern IOBluetoothUserNotificationRef IOBluetoothDeviceRegisterForDisconnectNotification(
	IOBluetoothDeviceRef inDevice, IOBluetoothUserNotificationCallback callback, void *inRefCon);
extern IOBluetoothUserNotificationRef IOBluetoothRegisterForL2CAPChannelOpenNotifications(
	IOBluetoothUserNotificationCallback callback, void *inRefCon);
extern IOBluetoothUserNotificationRef IOBluetoothRegisterForFilteredL2CAPChannelOpenNotifications(
	IOBluetoothUserNotificationCallback callback, void *inRefCon, BluetoothL2CAPPSM inPSM,
	IOBluetoothUserNotificationChannelDirection inDirection);
extern IOBluetoothUserNotificationRef IOBluetoothRegisterForRFCOMMChannelOpenNotifications(
	IOBluetoothUserNotificationCallback callback, void *inRefCon);
extern IOBluetoothUserNotificationRef IOBluetoothRegisterForFilteredRFCOMMChannelOpenNotifications(
	IOBluetoothUserNotificationCallback callback, void *inRefCon, BluetoothRFCOMMChannelID channelID,
	IOBluetoothUserNotificationChannelDirection inDirection);

/* Remote devices. */
extern IOBluetoothDeviceRef IOBluetoothDeviceCreateWithAddress(BluetoothDeviceAddress *bdAddr);
extern IOReturn IOBluetoothDeviceOpenConnection(IOBluetoothDeviceRef btDevice,
                                                IOBluetoothCreateConnectionCallback callback, void *refCon);
extern IOReturn IOBluetoothDeviceCloseConnection(IOBluetoothDeviceRef btDevice);
extern IOReturn IOBluetoothDeviceRemoteNameRequest(IOBluetoothDeviceRef btDevice,
                                                   IOBluetoothRemoteNameRequestCallback callback, void *refCon,
                                                   BluetoothDeviceName outDeviceName);
extern IOReturn IOBluetoothDeviceSendL2CAPEchoRequest(IOBluetoothDeviceRef btDevice, void *data, UInt16 length);
extern const BluetoothDeviceAddress *IOBluetoothDeviceGetAddress(IOBluetoothDeviceRef device);
extern BluetoothClassOfDevice IOBluetoothDeviceGetClassOfDevice(IOBluetoothDeviceRef device);
extern BluetoothServiceClassMajor IOBluetoothDeviceGetServiceClassMajor(IOBluetoothDeviceRef device);
extern BluetoothDeviceClassMajor IOBluetoothDeviceGetDeviceClassMajor(IOBluetoothDeviceRef device);
extern BluetoothDeviceClassMinor IOBluetoothDeviceGetDeviceClassMinor(IOBluetoothDeviceRef device);
extern CFStringRef IOBluetoothDeviceGetName(IOBluetoothDeviceRef device);
extern CFStringRef IOBluetoothDeviceGetNameOrAddress(IOBluetoothDeviceRef device);
extern CFDateRef IOBluetoothDeviceGetLastNameUpdate(IOBluetoothDeviceRef device);
extern BluetoothPageScanRepetitionMode IOBluetoothDeviceGetPageScanRepetitionMode(IOBluetoothDeviceRef device);
extern BluetoothPageScanPeriodMode IOBluetoothDeviceGetPageScanPeriodMode(IOBluetoothDeviceRef device);
extern BluetoothPageScanMode IOBluetoothDeviceGetPageScanMode(IOBluetoothDeviceRef device);
extern BluetoothClockOffset IOBluetoothDeviceGetClockOffset(IOBluetoothDeviceRef device);
extern CFDateRef IOBluetoothDeviceGetLastInquiryUpdate(IOBluetoothDeviceRef device);
extern Boolean IOBluetoothDeviceIsConnected(IOBluetoothDeviceRef device);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
/* Start the authentication of the baseband connection to a device. */
extern IOReturn IOBluetoothDeviceRequestAuthentication(IOBluetoothDeviceRef device);
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Return TRUE when the local device has a link key for the device. */
extern Boolean IOBluetoothDeviceIsPaired(IOBluetoothDeviceRef device);
/* Set the link supervision timeout of the connection to a device, in slots. */
extern IOReturn IOBluetoothSetSupervisionTimeout(IOBluetoothDeviceRef device, UInt16 timeout);
#endif
extern BluetoothConnectionHandle IOBluetoothDeviceGetConnectionHandle(IOBluetoothDeviceRef device);
extern BluetoothLinkType IOBluetoothDeviceGetLinkType(IOBluetoothDeviceRef device);
extern BluetoothHCIEncryptionMode IOBluetoothDeviceGetEncryptionMode(IOBluetoothDeviceRef device);
extern IOReturn IOBluetoothDevicePerformSDPQuery(IOBluetoothDeviceRef device, IOBluetoothSDPQueryCallback callback,
                                                 void *refCon);
extern CFArrayRef IOBluetoothDeviceGetServices(IOBluetoothDeviceRef device);
extern CFDateRef IOBluetoothDeviceGetLastServicesUpdate(IOBluetoothDeviceRef device);
extern IOBluetoothSDPServiceRecordRef IOBluetoothDeviceGetServiceRecordForUUID(IOBluetoothDeviceRef device,
                                                                              IOBluetoothSDPUUIDRef uuidRef);
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
extern IOReturn IOBluetoothDeviceOpenL2CAPChannel(IOBluetoothDeviceRef btDevice, BluetoothL2CAPPSM psm,
                                                  Boolean findExisting, IOBluetoothL2CAPChannelRef *newChannel);
extern IOReturn IOBluetoothDeviceOpenRFCOMMChannel(IOBluetoothDeviceRef btDevice, BluetoothRFCOMMChannelID channelID,
                                                   IOBluetoothRFCOMMChannelRef *rfcommChannel);
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1050
extern CFArrayRef IOBluetoothGetPairedDevices(void);
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern IOReturn IOBluetoothDeviceOpenConnectionWithOptions(IOBluetoothDeviceRef btDevice,
	IOBluetoothCreateConnectionCallback callback, void *refCon, BluetoothHCIPageTimeout pageTimeoutValue,
	Boolean authenticationRequired);
extern IOReturn IOBluetoothDeviceRemoteNameRequestWithTimeout(IOBluetoothDeviceRef btDevice,
	IOBluetoothRemoteNameRequestCallback callback, void *refCon, BluetoothDeviceName outDeviceName,
	BluetoothHCIPageTimeout timeout);
extern CFStringRef IOBluetoothDeviceGetAddressString(IOBluetoothDeviceRef device);
extern IOReturn IOBluetoothDeviceOpenL2CAPChannelSync(IOBluetoothDeviceRef btDevice,
	IOBluetoothL2CAPChannelRef *newChannel, BluetoothL2CAPPSM withPSM,
	IOBluetoothL2CAPChannelIncomingEventListener eventListener, void *refcon);
extern IOReturn IOBluetoothDeviceOpenL2CAPChannelAsync(IOBluetoothDeviceRef btDevice,
	IOBluetoothL2CAPChannelRef *newChannel, BluetoothL2CAPPSM withPSM,
	IOBluetoothL2CAPChannelIncomingEventListener eventListener, void *refcon);
extern IOReturn IOBluetoothDeviceOpenRFCOMMChannelSync(IOBluetoothDeviceRef btDevice,
	IOBluetoothRFCOMMChannelRef *newChannel, BluetoothRFCOMMChannelID channelID,
	IOBluetoothRFCOMMChannelIncomingEventListener eventListener, void *refcon);
extern IOReturn IOBluetoothDeviceOpenRFCOMMChannelAsync(IOBluetoothDeviceRef btDevice,
	IOBluetoothRFCOMMChannelRef *newChannel, BluetoothRFCOMMChannelID channelID,
	IOBluetoothRFCOMMChannelIncomingEventListener eventListener, void *refcon);
extern CFArrayRef IOBluetoothFavoriteDevices();
extern Boolean IOBluetoothDeviceIsFavorite(IOBluetoothDeviceRef device);
extern IOReturn IOBluetoothDeviceAddToFavorites(IOBluetoothDeviceRef device);
extern IOReturn IOBluetoothDeviceRemoveFromFavorites(IOBluetoothDeviceRef device);
extern CFArrayRef IOBluetoothRecentDevices(unsigned long numDevices);
extern CFDateRef IOBluetoothDeviceGetRecentAccessDate(IOBluetoothDeviceRef device);
extern CFArrayRef IOBluetoothPairedDevices();
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040 && MAC_OS_X_VERSION_MAX_ALLOWED < 1050
extern IOReturn IOBluetoothDeviceOpenL2CAPChannelSyncWithConfiguration(IOBluetoothDeviceRef btDevice,
	IOBluetoothL2CAPChannelRef *newChannel, BluetoothL2CAPPSM withPSM,
	IOBluetoothL2CAPChannelIncomingEventListener eventListener, void *refcon, CFDictionaryRef channelConfiguration);
extern IOReturn IOBluetoothDeviceOpenL2CAPChannelAsyncWithConfiguration(IOBluetoothDeviceRef btDevice,
	IOBluetoothL2CAPChannelRef *newChannel, BluetoothL2CAPPSM withPSM,
	IOBluetoothL2CAPChannelIncomingEventListener eventListener, void *refcon, CFDictionaryRef channelConfiguration);
#endif

/* L2CAP channels. */
extern IOBluetoothL2CAPChannelRef IOBluetoothL2CAPChannelCreateFromObjectID(IOBluetoothObjectID objectID);
extern IOBluetoothObjectID IOBluetoothL2CAPChannelGetObjectID(IOBluetoothL2CAPChannelRef l2capChannel);
extern IOReturn IOBluetoothL2CAPChannelCloseChannel(IOBluetoothL2CAPChannelRef l2capChannel);
extern IOReturn IOBluetoothL2CAPChannelRequestRemoteMTU(IOBluetoothL2CAPChannelRef l2capChannel,
                                                        BluetoothL2CAPMTU remoteMTU);
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
extern IOReturn IOBluetoothL2CAPChannelWrite(IOBluetoothL2CAPChannelRef l2capChannel, void *data, UInt16 length);
#endif
extern IOReturn IOBluetoothL2CAPChannelRegisterIncomingDataListener(IOBluetoothL2CAPChannelRef l2capChannel,
	IOBluetoothL2CAPChannelIncomingDataListener listener, void *refCon);
extern IOBluetoothUserNotificationRef IOBluetoothL2CAPChannelRegisterForChannelCloseNotification(
	IOBluetoothL2CAPChannelRef channel, IOBluetoothUserNotificationCallback callback, void *inRefCon);
extern IOBluetoothDeviceRef IOBluetoothL2CAPChannelGetDevice(IOBluetoothL2CAPChannelRef l2capChannel);
extern BluetoothL2CAPPSM IOBluetoothL2CAPChannelGetPSM(IOBluetoothL2CAPChannelRef l2capChannel);
extern BluetoothL2CAPChannelID IOBluetoothL2CAPChannelGetLocalChannelID(IOBluetoothL2CAPChannelRef l2capChannel);
extern BluetoothL2CAPChannelID IOBluetoothL2CAPChannelGetRemoteChannelID(IOBluetoothL2CAPChannelRef l2capChannel);
extern BluetoothL2CAPMTU IOBluetoothL2CAPChannelGetOutgoingMTU(IOBluetoothL2CAPChannelRef l2capChannel);
extern BluetoothL2CAPMTU IOBluetoothL2CAPChannelGetIncomingMTU(IOBluetoothL2CAPChannelRef l2capChannel);
extern Boolean IOBluetoothL2CAPChannelIsIncoming(IOBluetoothL2CAPChannelRef l2capChannel);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern IOReturn IOBluetoothL2CAPChannelWriteAsync(IOBluetoothL2CAPChannelRef l2capChannel, void *data,
                                                  UInt16 length, void *refcon);
extern IOReturn IOBluetoothL2CAPChannelWriteSync(IOBluetoothL2CAPChannelRef l2capChannel, void *data, UInt16 length);
extern IOReturn IOBluetoothL2CAPChannelRegisterIncomingEventListener(IOBluetoothL2CAPChannelRef l2capChannel,
	IOBluetoothL2CAPChannelIncomingEventListener listener, void *refCon);
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040 && MAC_OS_X_VERSION_MAX_ALLOWED < 1050
extern IOReturn IOBluetoothL2CAPChannelRegisterIncomingEventListenerWithConfiguration(
	IOBluetoothL2CAPChannelRef l2capChannel, IOBluetoothL2CAPChannelIncomingEventListener listener, void *refCon,
	CFDictionaryRef channelConfiguration);
#endif

/* RFCOMM channels. */
extern IOBluetoothRFCOMMChannelRef IOBluetoothRFCOMMChannelCreateFromObjectID(IOBluetoothObjectID objectID);
extern IOBluetoothObjectID IOBluetoothRFCOMMChannelGetObjectID(IOBluetoothRFCOMMChannelRef rfcommChannel);
extern IOReturn IOBluetoothRFCOMMChannelCloseChannel(IOBluetoothRFCOMMChannelRef rfcommChannel);
extern Boolean IOBluetoothRFCOMMChannelIsOpen(IOBluetoothRFCOMMChannelRef rfcommChannel);
extern BluetoothRFCOMMMTU IOBluetoothRFCOMMChannelGetMTU(IOBluetoothRFCOMMChannelRef rfcommChannel);
extern Boolean IOBluetoothRFCOMMChannelIsTransmissionPaused(IOBluetoothRFCOMMChannelRef rfcommChannel);
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
extern IOReturn IOBluetoothRFCOMMChannelWrite(IOBluetoothRFCOMMChannelRef rfcommChannel, void *data, UInt16 length,
                                              Boolean sleepFlag);
extern IOReturn IOBluetoothRFCOMMChannelWriteSimple(IOBluetoothRFCOMMChannelRef rfcommChannel, void *data,
                                                    UInt16 length, Boolean sleepFlag, UInt32 *numBytesSent);
#endif
extern IOReturn IOBluetoothRFCOMMSetSerialParameters(IOBluetoothRFCOMMChannelRef rfcommChannel, UInt32 speed,
                                                     UInt8 nBits, BluetoothRFCOMMParityType parity, UInt8 bitStop);
extern IOReturn IOBluetoothRFCOMMSendRemoteLineStatus(IOBluetoothRFCOMMChannelRef rfcommChannel,
                                                      BluetoothRFCOMMLineStatus lineStatus);
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
extern IOReturn IOBluetoothRFCOMMChannelRegisterIncomingDataListener(IOBluetoothRFCOMMChannelRef rfcommChannel,
	IOBluetoothRFCOMMChannelIncomingDataListener listener, void *refCon);
#endif
extern IOReturn IOBluetoothRFCOMMChannelRegisterIncomingEventListener(IOBluetoothRFCOMMChannelRef rfcommChannel,
	IOBluetoothRFCOMMChannelIncomingEventListener listener, void *refCon);
extern BluetoothRFCOMMChannelID IOBluetoothRFCOMMChannelGetChannelID(IOBluetoothRFCOMMChannelRef rfcommChannel);
extern Boolean IOBluetoothRFCOMMChannelIsIncoming(IOBluetoothRFCOMMChannelRef rfcommChannel);
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1050
extern Boolean IOBluetoothRFCOMMChannelIsInitiatorLocal(IOBluetoothRFCOMMChannelRef rfcommChannel);
#endif
extern IOBluetoothDeviceRef IOBluetoothRFCOMMChannelGetDevice(IOBluetoothRFCOMMChannelRef rfcommChannel);
extern IOBluetoothUserNotificationRef IOBluetoothRFCOMMChannelRegisterForChannelCloseNotification(
	IOBluetoothRFCOMMChannelRef inChannel, IOBluetoothUserNotificationCallback callback, void *inRefCon);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern IOReturn IOBluetoothRFCOMMChannelWriteAsync(IOBluetoothRFCOMMChannelRef rfcommChannel, void *data,
                                                   UInt16 length, void *refcon);
extern IOReturn IOBluetoothRFCOMMChannelWriteSync(IOBluetoothRFCOMMChannelRef rfcommChannel, void *data,
                                                  UInt16 length);
#endif

/* SDP service records. */
extern IOBluetoothDeviceRef IOBluetoothSDPServiceRecordGetDevice(IOBluetoothSDPServiceRecordRef serviceRecord);
extern CFDictionaryRef IOBluetoothSDPServiceRecordGetAttributes(IOBluetoothSDPServiceRecordRef serviceRecord);
extern IOBluetoothSDPDataElementRef IOBluetoothSDPServiceRecordGetAttributeDataElement(
	IOBluetoothSDPServiceRecordRef serviceRecord, BluetoothSDPServiceAttributeID attributeID);
extern CFStringRef IOBluetoothSDPServiceRecordGetServiceName(IOBluetoothSDPServiceRecordRef serviceRecord);
extern IOReturn IOBluetoothSDPServiceRecordGetRFCOMMChannelID(IOBluetoothSDPServiceRecordRef serviceRecord,
                                                              BluetoothRFCOMMChannelID *rfcommChannelID);
extern IOReturn IOBluetoothSDPServiceRecordGetL2CAPPSM(IOBluetoothSDPServiceRecordRef serviceRecord,
                                                       BluetoothL2CAPPSM *outPSM);
extern IOReturn IOBluetoothSDPServiceRecordGetServiceRecordHandle(IOBluetoothSDPServiceRecordRef serviceRecord,
	BluetoothSDPServiceRecordHandle *outServiceRecordHandle);
extern Boolean IOBluetoothSDPServiceRecordHasServiceFromArray(IOBluetoothSDPServiceRecordRef serviceRecord,
                                                              CFArrayRef array);

/* Services of the local device. */
extern IOReturn IOBluetoothAddServiceDict(CFDictionaryRef serviceDict, IOBluetoothSDPServiceRecordRef *outServiceRecord);
extern IOReturn IOBluetoothRemoveServiceWithRecordHandle(BluetoothSDPServiceRecordHandle serviceRecordHandle);

/* Get the object ID of the channel that started a launched service from
   the arguments of main(). */
extern IOBluetoothObjectID IOBluetoothGetObjectIDFromArguments(int argc, const char *argv[]);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
/* Make a remote device available as an SCO (headset) audio device, and
   remove it again. */
extern IOReturn IOBluetoothAddSCOAudioDevice(IOBluetoothDeviceRef device, CFDictionaryRef configDict);
extern IOReturn IOBluetoothRemoveSCOAudioDevice(IOBluetoothDeviceRef device);
#endif

/* SDP UUIDs. */
extern IOBluetoothSDPUUIDRef IOBluetoothSDPUUIDCreateWithBytes(const void *bytes, UInt8 length);
extern IOBluetoothSDPUUIDRef IOBluetoothSDPUUIDCreateWithData(CFDataRef data);
extern IOBluetoothSDPUUIDRef IOBluetoothSDPUUIDCreateUUID16(BluetoothSDPUUID16 uuid16);
extern IOBluetoothSDPUUIDRef IOBluetoothSDPUUIDCreateUUID32(BluetoothSDPUUID32 uuid32);
extern IOBluetoothSDPUUIDRef IOBluetoothSDPUUIDGetUUIDWithLength(IOBluetoothSDPUUIDRef uuid, UInt8 newLength);
extern const void *IOBluetoothSDPUUIDGetBytes(IOBluetoothSDPUUIDRef uuid);
extern UInt8 IOBluetoothSDPUUIDGetLength(IOBluetoothSDPUUIDRef uuid);
extern Boolean IOBluetoothSDPUUIDIsEqualToUUID(IOBluetoothSDPUUIDRef uuid1, IOBluetoothSDPUUIDRef uuid2);

/* SDP data elements. */
extern BluetoothSDPDataElementTypeDescriptor IOBluetoothSDPDataElementGetTypeDescriptor(
	IOBluetoothSDPDataElementRef dataElement);
extern BluetoothSDPDataElementSizeDescriptor IOBluetoothSDPDataElementGetSizeDescriptor(
	IOBluetoothSDPDataElementRef dataElement);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
extern uint32_t IOBluetoothSDPDataElementGetSize(IOBluetoothSDPDataElementRef dataElement);
#else
extern UInt32 IOBluetoothSDPDataElementGetSize(IOBluetoothSDPDataElementRef dataElement);
#endif
extern CFNumberRef IOBluetoothSDPDataElementGetNumberValue(IOBluetoothSDPDataElementRef dataElement);
extern CFDataRef IOBluetoothSDPDataElementGetDataValue(IOBluetoothSDPDataElementRef dataElement);
extern CFStringRef IOBluetoothSDPDataElementGetStringValue(IOBluetoothSDPDataElementRef dataElement);
extern CFArrayRef IOBluetoothSDPDataElementGetArrayValue(IOBluetoothSDPDataElementRef dataElement);
extern IOBluetoothSDPUUIDRef IOBluetoothSDPDataElementGetUUIDValue(IOBluetoothSDPDataElementRef dataElement);
extern Boolean IOBluetoothSDPDataElementIsEqualToDataElement(IOBluetoothSDPDataElementRef dataElement,
                                                             IOBluetoothSDPDataElementRef otherDataElement);
extern Boolean IOBluetoothSDPDataElementContainsDataElement(IOBluetoothSDPDataElementRef dataElement,
                                                            IOBluetoothSDPDataElementRef subDataElement);

/* Device inquiries (10.4 and later). */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
typedef void (*IOBluetoothDeviceInquiryStartedCallback)(void *userRefCon, IOBluetoothDeviceInquiryRef inquiryRef);
typedef void (*IOBluetoothDeviceInquiryDeviceFoundCallback)(void *userRefCon, IOBluetoothDeviceInquiryRef inquiryRef,
                                                            IOBluetoothDeviceRef deviceRef);
typedef void (*IOBluetoothDeviceInquiryUpdatingNamesStartedCallback)(void *userRefCon,
	IOBluetoothDeviceInquiryRef inquiryRef, uint32_t devicesRemaining);
typedef void (*IOBluetoothDeviceInquiryDeviceNameUpdatedCallback)(void *userRefCon,
	IOBluetoothDeviceInquiryRef inquiryRef, IOBluetoothDeviceRef deviceRef, uint32_t devicesRemaining);
typedef void (*IOBluetoothDeviceInquiryCompleteCallback)(void *userRefCon, IOBluetoothDeviceInquiryRef inquiryRef,
                                                         IOReturn error, Boolean aborted);

extern IOBluetoothDeviceInquiryRef IOBluetoothDeviceInquiryCreateWithCallbackRefCon(void *inUserRefCon);
extern IOReturn IOBluetoothDeviceInquiryDelete(IOBluetoothDeviceInquiryRef inquiryRef);
extern IOReturn IOBluetoothDeviceInquirySetStartedCallback(IOBluetoothDeviceInquiryRef inquiryRef,
	IOBluetoothDeviceInquiryStartedCallback callback);
extern IOReturn IOBluetoothDeviceInquirySetDeviceFoundCallback(IOBluetoothDeviceInquiryRef inquiryRef,
	IOBluetoothDeviceInquiryDeviceFoundCallback callback);
extern IOReturn IOBluetoothDeviceInquirySetUpdatingNamesStartedCallback(IOBluetoothDeviceInquiryRef inquiryRef,
	IOBluetoothDeviceInquiryUpdatingNamesStartedCallback callback);
extern IOReturn IOBluetoothDeviceInquirySetDeviceNameUpdatedCallback(IOBluetoothDeviceInquiryRef inquiryRef,
	IOBluetoothDeviceInquiryDeviceNameUpdatedCallback callback);
extern IOReturn IOBluetoothDeviceInquirySetCompleteCallback(IOBluetoothDeviceInquiryRef inquiryRef,
	IOBluetoothDeviceInquiryCompleteCallback callback);
extern void *IOBluetoothDeviceInquiryGetUserRefCon(IOBluetoothDeviceInquiryRef inquiryRef);
extern IOReturn IOBluetoothDeviceInquirySetUserRefCon(IOBluetoothDeviceInquiryRef inquiryRef, void *inUserRefCon);
extern IOReturn IOBluetoothDeviceInquirySetInquiryLength(IOBluetoothDeviceInquiryRef inquiryRef, int8_t seconds);
extern uint8_t IOBluetoothDeviceInquiryGetInquiryLength(IOBluetoothDeviceInquiryRef inquiryRef);
extern IOReturn IOBluetoothDeviceInquirySetSearchCriteria(IOBluetoothDeviceInquiryRef inquiryRef,
	BluetoothServiceClassMajor inServiceClassMajor, BluetoothDeviceClassMajor inMajorDeviceClass,
	BluetoothDeviceClassMinor inMinorDeviceClass);
extern IOReturn IOBluetoothDeviceInquirySetUpdateNewDeviceNames(IOBluetoothDeviceInquiryRef inquiryRef,
                                                                Boolean inUpdateNames);
extern Boolean IOBluetoothDeviceInquiryGetUpdateNewDeviceNames(IOBluetoothDeviceInquiryRef inquiryRef);
extern CFArrayRef IOBluetoothDeviceInquiryGetFoundDevices(IOBluetoothDeviceInquiryRef inquiryRef);
extern IOReturn IOBluetoothDeviceInquiryClearFoundDevices(IOBluetoothDeviceInquiryRef inquiryRef);
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern IOReturn IOBluetoothDeviceInquiryStart(IOBluetoothDeviceInquiryRef inquiryRef);
extern IOReturn IOBluetoothDeviceInquiryStop(IOBluetoothDeviceInquiryRef inquiryRef);
#endif

/* The local host controller. */
/* The callbacks of the asynchronous reads of the local host controller.
   Each one gets the refCon of the read, the HCI status and the value. */
typedef void (*IOBluetoothReadNameCallback)(void *userRefCon, BluetoothHCIStatus status, const BluetoothDeviceName name);
typedef void (*IOBluetoothReadAddressCallback)(void *userRefCon, BluetoothHCIStatus status,
                                               const BluetoothDeviceAddress *address);
typedef void (*IOBluetoothReadLocalVersionInformationCallback)(void *userRefCon, BluetoothHCIStatus status,
                                                               BluetoothHCIVersionInfo *versionInfo);
typedef void (*IOBluetoothReadLocalSupportedFeaturesCallback)(void *userRefCon, BluetoothHCIStatus status,
                                                              BluetoothHCISupportedFeatures *features);
typedef void (*IOBluetoothReadClassOfDeviceCallback)(void *userRefCon, BluetoothHCIStatus status,
                                                     BluetoothClassOfDevice classOfDevice);
typedef void (*IOBluetoothReadAuthenticationEnableCallback)(void *userRefCon, BluetoothHCIStatus status,
                                                            BluetoothHCIAuthenticationEnable authenticationEnable);
typedef void (*IOBluetoothReadEncryptionModeCallback)(void *userRefCon, BluetoothHCIStatus status,
                                                      BluetoothHCIEncryptionMode encryptionMode);
typedef void (*IOBluetoothReadConnectionAcceptTimeoutCallback)(void *userRefCon, BluetoothHCIStatus status,
                                                               BluetoothHCIConnectionAcceptTimeout timeout);
typedef void (*IOBluetoothReadPageTimeoutCallback)(void *userRefCon, BluetoothHCIStatus status,
                                                   BluetoothHCIPageTimeout pageTimeout);
typedef void (*IOBluetoothReadPageScanEnableCallback)(void *userRefCon, BluetoothHCIStatus status,
                                                      BluetoothHCIPageScanMode scanEnable);
typedef void (*IOBluetoothReadPageScanModeCallback)(void *userRefCon, BluetoothHCIStatus status,
                                                    BluetoothHCIPageScanMode pageScanMode);
typedef void (*IOBluetoothReadPageScanPeriodModeCallback)(void *userRefCon, BluetoothHCIStatus status,
                                                          BluetoothHCIPageScanPeriodMode pageScanPeriodMode);

extern Boolean IOBluetoothLocalDeviceAvailable();
/* Read a value of the local host controller. When inCallback is NULL,
   the function waits for the value and writes it to the out argument.
   Otherwise, the function returns at once and inCallback gets the
   value. */
extern IOReturn IOBluetoothLocalDeviceReadSupportedFeatures(BluetoothHCISupportedFeatures *outFeatures, IOBluetoothReadLocalSupportedFeaturesCallback inCallback,
	void *inUserRefCon, void *inReserved);
extern IOReturn IOBluetoothLocalDeviceReadName(BluetoothDeviceName outName, IOBluetoothReadNameCallback inCallback,
	void *inUserRefCon, void *inReserved);
extern IOReturn IOBluetoothLocalDeviceReadAddress(BluetoothDeviceAddress *outAddress, IOBluetoothReadAddressCallback inCallback,
	void *inUserRefCon, void *inReserved);
extern IOReturn IOBluetoothLocalDeviceReadVersionInformation(BluetoothHCIVersionInfo *outVersionInfo, IOBluetoothReadLocalVersionInformationCallback inCallback,
	void *inUserRefCon, void *inReserved);
extern IOReturn IOBluetoothLocalDeviceReadClassOfDevice(BluetoothClassOfDevice *outClassOfDevice, IOBluetoothReadClassOfDeviceCallback inCallback,
	void *inUserRefCon, void *inReserved);
extern IOReturn IOBluetoothLocalDeviceReadAuthenticationEnable(BluetoothHCIAuthenticationEnable *outAuthenticationState, IOBluetoothReadAuthenticationEnableCallback inCallback,
	void *inUserRefCon, void *inReserved);
extern IOReturn IOBluetoothLocalDeviceReadEncryptionMode(BluetoothHCIEncryptionMode *outEncryptionState, IOBluetoothReadEncryptionModeCallback inCallback,
	void *inUserRefCon, void *inReserved);
extern IOReturn IOBluetoothLocalDeviceReadConnectionAcceptTimeout(BluetoothHCIConnectionAcceptTimeout *outConnectionAcceptTimeout, IOBluetoothReadConnectionAcceptTimeoutCallback inCallback,
	void *inUserRefCon, void *inReserved);
extern IOReturn IOBluetoothLocalDeviceReadPageTimeout(BluetoothHCIPageTimeout *outPageTimeout, IOBluetoothReadPageTimeoutCallback inCallback,
	void *inUserRefCon, void *inReserved);
extern IOReturn IOBluetoothLocalDeviceReadScanEnable(BluetoothHCIPageScanMode *outState, IOBluetoothReadPageScanEnableCallback inCallback,
	void *inUserRefCon, void *inReserved);
extern IOReturn IOBluetoothLocalDeviceReadPageScanMode(BluetoothHCIPageScanMode *outPageScanMode, IOBluetoothReadPageScanModeCallback inCallback,
	void *inUserRefCon, void *inReserved);
extern IOReturn IOBluetoothLocalDeviceReadPageScanPeriodMode(BluetoothHCIPageScanPeriodMode *outPageScanPeriodMode, IOBluetoothReadPageScanPeriodModeCallback inCallback,
	void *inUserRefCon, void *inReserved);
extern IOReturn IOBluetoothLocalDeviceGetDiscoverable(Boolean *outDiscoverableStatus);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern IOReturn IOBluetoothLocalDeviceGetPowerState(BluetoothHCIPowerState *powerState);
#endif

/* The version of the framework and of the local host controller. */
extern IOReturn IOBluetoothGetVersion(NumVersion *outLibVersion, BluetoothHCIVersionInfo *outHardwareVersion);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Tell the system not to connect the HID device DEVICE automatically. */
extern void IOBluetoothIgnoreHIDDevice(IOBluetoothDeviceRef device) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
/* Remove DEVICE from the list of ignored HID devices. */
extern void IOBluetoothRemoveIgnoredHIDDevice(IOBluetoothDeviceRef device) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif
