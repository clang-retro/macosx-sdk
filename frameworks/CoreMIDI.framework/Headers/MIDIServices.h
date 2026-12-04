/*
 * MIDIServices.h: the client interface of CoreMIDI.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CoreMIDI documentation.
 *
 * A client finds the MIDI devices, entities and endpoints, makes ports,
 * and sends and receives MIDI packets through the MIDI server.
 */
#ifndef __MIDIServices_h__
#define __MIDIServices_h__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The error codes. */
enum {
	kMIDIInvalidClient = -10830,
	kMIDIInvalidPort = -10831,
	kMIDIWrongEndpointType = -10832,
	kMIDINoConnection = -10833,
	kMIDIUnknownEndpoint = -10834,
	kMIDIUnknownProperty = -10835,
	kMIDIWrongPropertyType = -10836,
	kMIDINoCurrentSetup = -10837,
	kMIDIMessageSendErr = -10838,
	kMIDIServerStartErr = -10839,
	kMIDISetupFormatErr = -10840,
	kMIDIWrongThread = -10841,
	kMIDIObjectNotFound = -10842,
	kMIDIIDNotUnique = -10843
};

/* The MIDI objects. */
typedef void *MIDIObjectRef;
typedef struct OpaqueMIDIClient *MIDIClientRef;
typedef struct OpaqueMIDIPort *MIDIPortRef;
typedef struct OpaqueMIDIDevice *MIDIDeviceRef;
typedef struct OpaqueMIDIEntity *MIDIEntityRef;
typedef struct OpaqueMIDIEndpoint *MIDIEndpointRef;

/* A host time (mach_absolute_time) at which an event occurs. 0 is now. */
typedef UInt64 MIDITimeStamp;

/* The type of a MIDI object. */
typedef SInt32 MIDIObjectType;
enum {
	kMIDIObjectType_Other = -1,
	kMIDIObjectType_Device = 0,
	kMIDIObjectType_Entity = 1,
	kMIDIObjectType_Source = 2,
	kMIDIObjectType_Destination = 3,
	kMIDIObjectType_ExternalMask = 0x10,
	kMIDIObjectType_ExternalDevice = kMIDIObjectType_ExternalMask | kMIDIObjectType_Device,
	kMIDIObjectType_ExternalEntity = kMIDIObjectType_ExternalMask | kMIDIObjectType_Entity,
	kMIDIObjectType_ExternalSource = kMIDIObjectType_ExternalMask | kMIDIObjectType_Source,
	kMIDIObjectType_ExternalDestination = kMIDIObjectType_ExternalMask | kMIDIObjectType_Destination
};

/* The unique ID of a MIDI object. */
typedef SInt32 MIDIUniqueID;
enum {
	kMIDIInvalidUniqueID = 0
};

/*
 * A MIDI packet: the time, the number of bytes and the bytes of one or
 * more complete MIDI messages (a SysEx message can span packets). The
 * structures have an alignment of 4.
 */
#pragma pack(push, 4)
typedef struct MIDIPacket {
	MIDITimeStamp timeStamp;
	UInt16 length;
	Byte data[256];
} MIDIPacket;

/* A list of MIDI packets. The packets follow each other in memory. */
typedef struct MIDIPacketList {
	UInt32 numPackets;
	MIDIPacket packet[1];
} MIDIPacketList;
#pragma pack(pop)

/*
 * Return the packet after PKT in a packet list. On Intel, a packet
 * starts on a 4-byte boundary.
 */
#if defined(__ppc__) || defined(__ppc64__)
#define MIDIPacketNext(pkt) ((MIDIPacket *)&(pkt)->data[(pkt)->length])
#else
#define MIDIPacketNext(pkt) ((MIDIPacket *)(((uintptr_t)(&(pkt)->data[(pkt)->length]) + 3) & ~3))
#endif

/* The notification messages. */
typedef SInt32 MIDINotificationMessageID;
enum {
	kMIDIMsgSetupChanged = 1,
	kMIDIMsgObjectAdded = 2,
	kMIDIMsgObjectRemoved = 3,
	kMIDIMsgPropertyChanged = 4,
	kMIDIMsgThruConnectionsChanged = 5,
	kMIDIMsgSerialPortOwnerChanged = 6,
	kMIDIMsgIOError = 7
};

/* The header of a notification. */
typedef struct MIDINotification {
	MIDINotificationMessageID messageID;
	UInt32 messageSize;
} MIDINotification;

/* kMIDIMsgObjectAdded and kMIDIMsgObjectRemoved. */
typedef struct MIDIObjectAddRemoveNotification {
	MIDINotificationMessageID messageID;
	UInt32 messageSize;
	MIDIObjectRef parent;
	MIDIObjectType parentType;
	MIDIObjectRef child;
	MIDIObjectType childType;
} MIDIObjectAddRemoveNotification;

/* kMIDIMsgPropertyChanged. */
typedef struct MIDIObjectPropertyChangeNotification {
	MIDINotificationMessageID messageID;
	UInt32 messageSize;
	MIDIObjectRef object;
	MIDIObjectType objectType;
	CFStringRef propertyName;
} MIDIObjectPropertyChangeNotification;

/* kMIDIMsgIOError. */
typedef struct MIDIIOErrorNotification {
	MIDINotificationMessageID messageID;
	UInt32 messageSize;
	MIDIDeviceRef driverDevice;
	OSStatus errorCode;
} MIDIIOErrorNotification;

/* The callbacks. */
typedef void (*MIDINotifyProc)(const MIDINotification *message, void *refCon);
typedef void (*MIDIReadProc)(const MIDIPacketList *pktlist, void *readProcRefCon, void *srcConnRefCon);

/* A request to send a SysEx message asynchronously (MIDISendSysex). */
typedef struct MIDISysexSendRequest MIDISysexSendRequest;
typedef void (*MIDICompletionProc)(MIDISysexSendRequest *request);
struct MIDISysexSendRequest {
	MIDIEndpointRef destination;
	const Byte *data;
	UInt32 bytesToSend;
	Boolean complete;
	Byte reserved[3];
	MIDICompletionProc completionProc;
	void *completionRefCon;
};

/* The names of the properties of the MIDI objects. */
extern const CFStringRef kMIDIPropertyAdvanceScheduleTimeMuSec;
extern const CFStringRef kMIDIPropertyCanRoute AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyConnectionUniqueID AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern const CFStringRef kMIDIPropertyDeviceID;
extern const CFStringRef kMIDIPropertyDisplayName AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kMIDIPropertyDriverDeviceEditorApp AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern const CFStringRef kMIDIPropertyDriverOwner AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020
/* A driver bundle that sets this key ("MIDIDriverUsesSerial") to YES uses serial ports. */
extern const CFStringRef kMIDIDriverPropertyUsesSerial AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#endif
extern const CFStringRef kMIDIPropertyDriverVersion AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyFactoryPatchNameFile AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern const CFStringRef kMIDIPropertyImage AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyIsBroadcast AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyIsDrumMachine AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyIsEffectUnit AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyIsEmbeddedEntity AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern const CFStringRef kMIDIPropertyIsMixer AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyIsSampler AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyManufacturer;
extern const CFStringRef kMIDIPropertyMaxReceiveChannels AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyMaxSysExSpeed;
extern const CFStringRef kMIDIPropertyMaxTransmitChannels AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyModel;
extern const CFStringRef kMIDIPropertyName;
extern const CFStringRef kMIDIPropertyNameConfiguration AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyOffline AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern const CFStringRef kMIDIPropertyPanDisruptsStereo AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyPrivate AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyReceiveChannels;
extern const CFStringRef kMIDIPropertyReceivesBankSelectLSB AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyReceivesBankSelectMSB AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyReceivesClock AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyReceivesMTC AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyReceivesNotes AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyReceivesProgramChanges AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertySingleRealtimeEntity AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertySupportsGeneralMIDI AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertySupportsMMC AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertySupportsShowControl AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern const CFStringRef kMIDIPropertyTransmitChannels AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyTransmitsBankSelectLSB AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyTransmitsBankSelectMSB AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyTransmitsClock AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyTransmitsMTC AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyTransmitsNotes AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyTransmitsProgramChanges AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern const CFStringRef kMIDIPropertyUniqueID;
extern const CFStringRef kMIDIPropertyUserPatchNameFile AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

/* Clients. */
extern OSStatus MIDIClientCreate(CFStringRef name, MIDINotifyProc notifyProc, void *notifyRefCon, MIDIClientRef *outClient);
extern OSStatus MIDIClientDispose(MIDIClientRef client);

/* Ports. */
extern OSStatus MIDIInputPortCreate(MIDIClientRef client, CFStringRef portName, MIDIReadProc readProc, void *refCon, MIDIPortRef *outPort);
extern OSStatus MIDIOutputPortCreate(MIDIClientRef client, CFStringRef portName, MIDIPortRef *outPort);
extern OSStatus MIDIPortDispose(MIDIPortRef port);
extern OSStatus MIDIPortConnectSource(MIDIPortRef port, MIDIEndpointRef source, void *connRefCon);
extern OSStatus MIDIPortDisconnectSource(MIDIPortRef port, MIDIEndpointRef source);

/* Devices, entities and endpoints. */
extern ItemCount MIDIGetNumberOfDevices(void);
extern MIDIDeviceRef MIDIGetDevice(ItemCount deviceIndex0);
extern ItemCount MIDIDeviceGetNumberOfEntities(MIDIDeviceRef device);
extern MIDIEntityRef MIDIDeviceGetEntity(MIDIDeviceRef device, ItemCount entityIndex0);
extern ItemCount MIDIEntityGetNumberOfSources(MIDIEntityRef entity);
extern MIDIEndpointRef MIDIEntityGetSource(MIDIEntityRef entity, ItemCount sourceIndex0);
extern ItemCount MIDIEntityGetNumberOfDestinations(MIDIEntityRef entity);
extern MIDIEndpointRef MIDIEntityGetDestination(MIDIEntityRef entity, ItemCount destIndex0);
extern OSStatus MIDIEntityGetDevice(MIDIEntityRef inEntity, MIDIDeviceRef *outDevice) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern ItemCount MIDIGetNumberOfSources(void);
extern MIDIEndpointRef MIDIGetSource(ItemCount sourceIndex0);
extern ItemCount MIDIGetNumberOfDestinations(void);
extern MIDIEndpointRef MIDIGetDestination(ItemCount destIndex0);
extern OSStatus MIDIEndpointGetEntity(MIDIEndpointRef inEndpoint, MIDIEntityRef *outEntity) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MIDIDestinationCreate(MIDIClientRef client, CFStringRef name, MIDIReadProc readProc, void *refCon, MIDIEndpointRef *outDest);
extern OSStatus MIDISourceCreate(MIDIClientRef client, CFStringRef name, MIDIEndpointRef *outSrc);
extern OSStatus MIDIEndpointDispose(MIDIEndpointRef endpt);
extern ItemCount MIDIGetNumberOfExternalDevices(void) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern MIDIDeviceRef MIDIGetExternalDevice(ItemCount deviceIndex0) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

/* Properties. */
extern OSStatus MIDIObjectGetIntegerProperty(MIDIObjectRef obj, CFStringRef propertyID, SInt32 *outValue);
extern OSStatus MIDIObjectSetIntegerProperty(MIDIObjectRef obj, CFStringRef propertyID, SInt32 value);
extern OSStatus MIDIObjectGetStringProperty(MIDIObjectRef obj, CFStringRef propertyID, CFStringRef *str);
extern OSStatus MIDIObjectSetStringProperty(MIDIObjectRef obj, CFStringRef propertyID, CFStringRef str);
extern OSStatus MIDIObjectGetDataProperty(MIDIObjectRef obj, CFStringRef propertyID, CFDataRef *outData);
extern OSStatus MIDIObjectSetDataProperty(MIDIObjectRef obj, CFStringRef propertyID, CFDataRef data);
extern OSStatus MIDIObjectGetDictionaryProperty(MIDIObjectRef obj, CFStringRef propertyID, CFDictionaryRef *outDict) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MIDIObjectSetDictionaryProperty(MIDIObjectRef obj, CFStringRef propertyID, CFDictionaryRef dict) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MIDIObjectGetProperties(MIDIObjectRef obj, CFPropertyListRef *outProperties, Boolean deep) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus MIDIObjectRemoveProperty(MIDIObjectRef obj, CFStringRef propertyID) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MIDIObjectFindByUniqueID(MIDIUniqueID inUniqueID, MIDIObjectRef *outObject, MIDIObjectType *outObjectType) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

/* Sending and receiving. */
extern OSStatus MIDISend(MIDIPortRef port, MIDIEndpointRef dest, const MIDIPacketList *pktlist);
extern OSStatus MIDISendSysex(MIDISysexSendRequest *request);
extern OSStatus MIDIReceived(MIDIEndpointRef src, const MIDIPacketList *pktlist);
extern OSStatus MIDIFlushOutput(MIDIEndpointRef dest) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus MIDIRestart(void) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

/* Packet lists. */
extern MIDIPacket *MIDIPacketListInit(MIDIPacketList *pktlist);
extern MIDIPacket *MIDIPacketListAdd(MIDIPacketList *pktlist, ByteCount listSize, MIDIPacket *curPacket, MIDITimeStamp time, ByteCount nData, const Byte *data);

#ifdef __cplusplus
}
#endif

#endif
