/*
 * BluetoothAssignedNumbers.h: the Bluetooth assigned numbers: class of
 * device fields, protocol service multiplexers, SDP UUIDs and SDP
 * attribute identifiers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation and the
 * Bluetooth assigned numbers.
 */
#ifndef __IOBLUETOOTH_BLUETOOTHASSIGNEDNUMBERS_H__
#define __IOBLUETOOTH_BLUETOOTHASSIGNEDNUMBERS_H__

#include <AvailabilityMacros.h>

/* The major service classes (bits 13 to 23 of the class of device). */
enum {
	kBluetoothServiceClassMajorLimitedDiscoverableMode = 0x001,
	kBluetoothServiceClassMajorReserved1 = 0x002,
	kBluetoothServiceClassMajorReserved2 = 0x004,
	kBluetoothServiceClassMajorPositioning = 0x008,
	kBluetoothServiceClassMajorNetworking = 0x010,
	kBluetoothServiceClassMajorRendering = 0x020,
	kBluetoothServiceClassMajorCapturing = 0x040,
	kBluetoothServiceClassMajorObjectTransfer = 0x080,
	kBluetoothServiceClassMajorAudio = 0x100,
	kBluetoothServiceClassMajorTelephony = 0x200,
	kBluetoothServiceClassMajorInformation = 0x400,
	kBluetoothServiceClassMajorAny = 0x2A2A2A2A,  /* '****' */
	kBluetoothServiceClassMajorNone = 0x6E6F6E65, /* 'none' */
	kBluetoothServiceClassMajorEnd = 0x656E6420   /* 'end ' */
};

/* The major device classes (bits 8 to 12 of the class of device). */
enum {
	kBluetoothDeviceClassMajorMiscellaneous = 0x00,
	kBluetoothDeviceClassMajorComputer = 0x01,
	kBluetoothDeviceClassMajorPhone = 0x02,
	kBluetoothDeviceClassMajorLANAccessPoint = 0x03,
	kBluetoothDeviceClassMajorAudio = 0x04,
	kBluetoothDeviceClassMajorPeripheral = 0x05,
	kBluetoothDeviceClassMajorImaging = 0x06,
	kBluetoothDeviceClassMajorUnclassified = 0x1F,
	kBluetoothDeviceClassMajorAny = 0x2A2A2A2A,
	kBluetoothDeviceClassMajorNone = 0x6E6F6E65,
	kBluetoothDeviceClassMajorEnd = 0x656E6420
};

/* The minor device classes (bits 2 to 7 of the class of device). */
enum {
	kBluetoothDeviceClassMinorAny = 0x2A2A2A2A,
	kBluetoothDeviceClassMinorNone = 0x6E6F6E65,
	kBluetoothDeviceClassMinorEnd = 0x656E6420
};

/* The minor classes of a computer. */
enum {
	kBluetoothDeviceClassMinorComputerUnclassified = 0x00,
	kBluetoothDeviceClassMinorComputerDesktopWorkstation = 0x01,
	kBluetoothDeviceClassMinorComputerServer = 0x02,
	kBluetoothDeviceClassMinorComputerLaptop = 0x03,
	kBluetoothDeviceClassMinorComputerHandheld = 0x04,
	kBluetoothDeviceClassMinorComputerPalmSized = 0x05,
	kBluetoothDeviceClassMinorComputerWearable = 0x06
};

/* The minor classes of a phone. */
enum {
	kBluetoothDeviceClassMinorPhoneUnclassified = 0x00,
	kBluetoothDeviceClassMinorPhoneCellular = 0x01,
	kBluetoothDeviceClassMinorPhoneCordless = 0x02,
	kBluetoothDeviceClassMinorPhoneSmartPhone = 0x03,
	kBluetoothDeviceClassMinorPhoneWiredModemOrVoiceGateway = 0x04,
	kBluetoothDeviceClassMinorPhoneCommonISDNAccess = 0x05
};

/* The minor classes of an audio device. */
enum {
	kBluetoothDeviceClassMinorAudioUnclassified = 0x00,
	kBluetoothDeviceClassMinorAudioHeadset = 0x01,
	kBluetoothDeviceClassMinorAudioHandsFree = 0x02,
	kBluetoothDeviceClassMinorAudioReserved1 = 0x03,
	kBluetoothDeviceClassMinorAudioMicrophone = 0x04,
	kBluetoothDeviceClassMinorAudioLoudspeaker = 0x05,
	kBluetoothDeviceClassMinorAudioHeadphones = 0x06,
	kBluetoothDeviceClassMinorAudioPortable = 0x07,
	kBluetoothDeviceClassMinorAudioCar = 0x08,
	kBluetoothDeviceClassMinorAudioSetTopBox = 0x09,
	kBluetoothDeviceClassMinorAudioHiFi = 0x0A,
	kBluetoothDeviceClassMinorAudioVCR = 0x0B,
	kBluetoothDeviceClassMinorAudioVideoCamera = 0x0C,
	kBluetoothDeviceClassMinorAudioCamcorder = 0x0D,
	kBluetoothDeviceClassMinorAudioVideoMonitor = 0x0E,
	kBluetoothDeviceClassMinorAudioVideoDisplayAndLoudspeaker = 0x0F,
	kBluetoothDeviceClassMinorAudioVideoConferencing = 0x10,
	kBluetoothDeviceClassMinorAudioReserved2 = 0x11,
	kBluetoothDeviceClassMinorAudioGamingToy = 0x12
};

/* The minor classes of a peripheral: bits 6 and 7, then bits 2 to 5. */
enum {
	kBluetoothDeviceClassMinorPeripheral1Keyboard = 0x10,
	kBluetoothDeviceClassMinorPeripheral1Pointing = 0x20,
	kBluetoothDeviceClassMinorPeripheral1Combo = 0x30
};

enum {
	kBluetoothDeviceClassMinorPeripheral2Unclassified = 0x00,
	kBluetoothDeviceClassMinorPeripheral2Joystick = 0x01,
	kBluetoothDeviceClassMinorPeripheral2Gamepad = 0x02,
	kBluetoothDeviceClassMinorPeripheral2RemoteControl = 0x03,
	kBluetoothDeviceClassMinorPeripheral2SensingDevice = 0x04,
	kBluetoothDeviceClassMinorPeripheral2DigitizerTablet = 0x05,
	kBluetoothDeviceClassMinorPeripheral2CardReader = 0x06
};

/* The L2CAP protocol service multiplexers. */
enum {
	kBluetoothL2CAPPSMNone = 0x0000,
	kBluetoothL2CAPPSMSDP = 0x0001,
	kBluetoothL2CAPPSMRFCOMM = 0x0003,
	kBluetoothL2CAPPSMTCS_BIN = 0x0005,
	kBluetoothL2CAPPSMTCS_BIN_Cordless = 0x0007,
	kBluetoothL2CAPPSMBNEP = 0x000F,
	kBluetoothL2CAPPSMHIDControl = 0x0011,
	kBluetoothL2CAPPSMHIDInterrupt = 0x0013,
	kBluetoothL2CAPPSMAVCTP = 0x0017,
	kBluetoothL2CAPPSMAVDTP = 0x0019,
	kBluetoothL2CAPPSMReservedStart = 0x0001,
	kBluetoothL2CAPPSMReservedEnd = 0x1000,
	kBluetoothL2CAPPSMDynamicStart = 0x1001,
	kBluetoothL2CAPPSMDynamicEnd = 0xFFFF
};

/* The 16-bit SDP UUIDs of protocols. */
enum {
	kBluetoothSDPUUID16Base = 0x0000,
	kBluetoothSDPUUID16SDP = 0x0001,
	kBluetoothSDPUUID16UDP = 0x0002,
	kBluetoothSDPUUID16RFCOMM = 0x0003,
	kBluetoothSDPUUID16TCP = 0x0004,
	kBluetoothSDPUUID16TCSBIN = 0x0005,
	kBluetoothSDPUUID16TCSAT = 0x0006,
	kBluetoothSDPUUID16OBEX = 0x0008,
	kBluetoothSDPUUID16IP = 0x0009,
	kBluetoothSDPUUID16FTP = 0x000A,
	kBluetoothSDPUUID16HTTP = 0x000C,
	kBluetoothSDPUUID16WSP = 0x000E,
	kBluetoothSDPUUID16BNEP = 0x000F,
	kBluetoothSDPUUID16UPNP = 0x0010,
	kBluetoothSDPUUID16HIDP = 0x0011,
	kBluetoothSDPUUID16HardcopyControlChannel = 0x0012,
	kBluetoothSDPUUID16HardcopyDataChannel = 0x0014,
	kBluetoothSDPUUID16HardcopyNotification = 0x0016,
	kBluetoothSDPUUID16AVCTP = 0x0017,
	kBluetoothSDPUUID16AVDTP = 0x0019,
	kBluetoothSDPUUID16CMPT = 0x001B,
	kBluetoothSDPUUID16UDI_C_Plane = 0x001D,
	kBluetoothSDPUUID16L2CAP = 0x0100
};

/* The 16-bit SDP UUIDs of service classes. */
enum {
	kBluetoothSDPUUID16ServiceClassServiceDiscoveryServer = 0x1000,
	kBluetoothSDPUUID16ServiceClassBrowseGroupDescriptor = 0x1001,
	kBluetoothSDPUUID16ServiceClassPublicBrowseGroup = 0x1002,
	kBluetoothSDPUUID16ServiceClassSerialPort = 0x1101,
	kBluetoothSDPUUID16ServiceClassLANAccessUsingPPP = 0x1102,
	kBluetoothSDPUUID16ServiceClassDialupNetworking = 0x1103,
	kBluetoothSDPUUID16ServiceClassIrMCSync = 0x1104,
	kBluetoothSDPUUID16ServiceClassOBEXObjectPush = 0x1105,
	kBluetoothSDPUUID16ServiceClassOBEXFileTransfer = 0x1106,
	kBluetoothSDPUUID16ServiceClassIrMCSyncCommand = 0x1107,
	kBluetoothSDPUUID16ServiceClassHeadset = 0x1108,
	kBluetoothSDPUUID16ServiceClassCordlessTelephony = 0x1109,
	kBluetoothSDPUUID16ServiceClassAudioSource = 0x110A,
	kBluetoothSDPUUID16ServiceClassAudioSink = 0x110B,
	kBluetoothSDPUUID16ServiceClassAVRemoteControlTarget = 0x110C,
	kBluetoothSDPUUID16ServiceClassAdvancedAudioDistribution = 0x110D,
	kBluetoothSDPUUID16ServiceClassAVRemoteControl = 0x110E,
	kBluetoothSDPUUID16ServiceClassVideoConferencing = 0x110F,
	kBluetoothSDPUUID16ServiceClassIntercom = 0x1110,
	kBluetoothSDPUUID16ServiceClassFax = 0x1111,
	kBluetoothSDPUUID16ServiceClassHeadsetAudioGateway = 0x1112,
	kBluetoothSDPUUID16ServiceClassWAP = 0x1113,
	kBluetoothSDPUUID16ServiceClassWAPClient = 0x1114,
	kBluetoothSDPUUID16ServiceClassPANU = 0x1115,
	kBluetoothSDPUUID16ServiceClassNAP = 0x1116,
	kBluetoothSDPUUID16ServiceClassGN = 0x1117,
	kBluetoothSDPUUID16ServiceClassDirectPrinting = 0x1118,
	kBluetoothSDPUUID16ServiceClassReferencePrinting = 0x1119,
	kBluetoothSDPUUID16ServiceClassImaging = 0x111A,
	kBluetoothSDPUUID16ServiceClassImagingResponder = 0x111B,
	kBluetoothSDPUUID16ServiceClassImagingAutomaticArchive = 0x111C,
	kBluetoothSDPUUID16ServiceClassImagingReferencedObjects = 0x111D,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothSDPUUID16ServiceClassHandsFree = 0x111E,
	kBluetoothSDPUUID16ServiceClassHandsFreeAudioGateway = 0x111F,
#else
	/* Mac OS X 10.6 and earlier spell these names with "Handsfree". */
	kBluetoothSDPUUID16ServiceClassHandsfree = 0x111E,
	kBluetoothSDPUUID16ServiceClassHandsfreeAudioGateway = 0x111F,
#endif
	kBluetoothSDPUUID16ServiceClassDirectPrintingReferenceObjectsService = 0x1120,
	kBluetoothSDPUUID16ServiceClassReflectedUI = 0x1121,
	kBluetoothSDPUUID16ServiceClassBasicPrinting = 0x1122,
	kBluetoothSDPUUID16ServiceClassPrintingStatus = 0x1123,
	kBluetoothSDPUUID16ServiceClassHumanInterfaceDeviceService = 0x1124,
	kBluetoothSDPUUID16ServiceClassHardcopyCableReplacement = 0x1125,
	kBluetoothSDPUUID16ServiceClassHCR_Print = 0x1126,
	kBluetoothSDPUUID16ServiceClassHCR_Scan = 0x1127,
	kBluetoothSDPUUID16ServiceClassCommonISDNAccess = 0x1128,
	kBluetoothSDPUUID16ServiceClassVideoConferencingGW = 0x1129,
	kBluetoothSDPUUID16ServiceClassUDI_MT = 0x112A,
	kBluetoothSDPUUID16ServiceClassUDI_TA = 0x112B,
	kBluetoothSDPUUID16ServiceClassAudioVideo = 0x112C,
	kBluetoothSDPUUID16ServiceClassSIM_Access = 0x112D,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothSDPUUID16ServiceClassHeadset_HS = 0x1131,
#endif
	kBluetoothSDPUUID16ServiceClassPnPInformation = 0x1200,
	kBluetoothSDPUUID16ServiceClassGenericNetworking = 0x1201,
	kBluetoothSDPUUID16ServiceClassGenericFileTransfer = 0x1202,
	kBluetoothSDPUUID16ServiceClassGenericAudio = 0x1203,
	kBluetoothSDPUUID16ServiceClassGenericTelephony = 0x1204
};

/* The universal SDP attribute identifiers. */
enum {
	kBluetoothSDPAttributeIdentifierServiceRecordHandle = 0x0000,
	kBluetoothSDPAttributeIdentifierServiceClassIDList = 0x0001,
	kBluetoothSDPAttributeIdentifierServiceRecordState = 0x0002,
	kBluetoothSDPAttributeIdentifierServiceID = 0x0003,
	kBluetoothSDPAttributeIdentifierProtocolDescriptorList = 0x0004,
	kBluetoothSDPAttributeIdentifierBrowseGroupList = 0x0005,
	kBluetoothSDPAttributeIdentifierLanguageBaseAttributeIDList = 0x0006,
	kBluetoothSDPAttributeIdentifierServiceInfoTimeToLive = 0x0007,
	kBluetoothSDPAttributeIdentifierServiceAvailability = 0x0008,
	kBluetoothSDPAttributeIdentifierBluetoothProfileDescriptorList = 0x0009,
	kBluetoothSDPAttributeIdentifierDocumentationURL = 0x000A,
	kBluetoothSDPAttributeIdentifierClientExecutableURL = 0x000B,
	kBluetoothSDPAttributeIdentifierIconURL = 0x000C,
	kBluetoothSDPAttributeIdentifierAdditionalProtocolsDescriptorList = 0x000D,
	kBluetoothSDPAttributeIdentifierVersionNumberList = 0x0200,
	kBluetoothSDPAttributeIdentifierServiceDatabaseState = 0x0201,
	kBluetoothSDPAttributeIdentifierGroupID = 0x0200
};

/* The offsets of the text attributes from the language base. */
enum {
	kBluetoothSDPAttributeIdentifierServiceName = 0x0000,
	kBluetoothSDPAttributeIdentifierServiceDescription = 0x0001,
	kBluetoothSDPAttributeIdentifierProviderName = 0x0002
};

#endif
