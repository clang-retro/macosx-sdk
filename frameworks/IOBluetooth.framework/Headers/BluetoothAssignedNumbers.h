/*
 * BluetoothAssignedNumbers.h: the numbers that the Bluetooth SIG
 * assigns: class of device fields, L2CAP PSMs, SDP UUIDs and
 * attribute identifiers, LMP and HCI versions and company identifiers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the Bluetooth assigned numbers documents. The names and
 * the values agree with the measured API of the 10.5, 10.6 and 10.7
 * SDKs.
 */
#ifndef __IOBLUETOOTH_BLUETOOTHASSIGNEDNUMBERS_H__
#define __IOBLUETOOTH_BLUETOOTHASSIGNEDNUMBERS_H__

#include <AvailabilityMacros.h>

/* The major service classes (bits 13 to 23 of the class of device). */
enum {
	kBluetoothServiceClassMajorLimitedDiscoverableMode = 1,
	kBluetoothServiceClassMajorReserved1 = 2,
	kBluetoothServiceClassMajorReserved2 = 4,
	kBluetoothServiceClassMajorPositioning = 8,
	kBluetoothServiceClassMajorNetworking = 0x0010,
	kBluetoothServiceClassMajorRendering = 0x0020,
	kBluetoothServiceClassMajorCapturing = 0x0040,
	kBluetoothServiceClassMajorObjectTransfer = 0x0080,
	kBluetoothServiceClassMajorAudio = 0x0100,
	kBluetoothServiceClassMajorTelephony = 0x0200,
	kBluetoothServiceClassMajorInformation = 0x0400,
	kBluetoothServiceClassMajorAny = '****',
	kBluetoothServiceClassMajorNone = 'none',
	kBluetoothServiceClassMajorEnd = 'nonf',
};

/* The major device classes (bits 8 to 12 of the class of device). */
enum {
	kBluetoothDeviceClassMajorMiscellaneous = 0,
	kBluetoothDeviceClassMajorComputer = 1,
	kBluetoothDeviceClassMajorPhone = 2,
	kBluetoothDeviceClassMajorLANAccessPoint = 3,
	kBluetoothDeviceClassMajorAudio = 4,
	kBluetoothDeviceClassMajorPeripheral = 5,
	kBluetoothDeviceClassMajorImaging = 6,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothDeviceClassMajorWearable = 7,
	kBluetoothDeviceClassMajoToy = 8,
	kBluetoothDeviceClassMajoHealth = 9,
#endif
	kBluetoothDeviceClassMajorUnclassified = 0x001F,
	kBluetoothDeviceClassMajorAny = '****',
	kBluetoothDeviceClassMajorNone = 'none',
	kBluetoothDeviceClassMajorEnd = 'nonf',
};

/* The minor classes of a computer. */
enum {
	kBluetoothDeviceClassMinorComputerUnclassified = 0,
	kBluetoothDeviceClassMinorComputerDesktopWorkstation = 1,
	kBluetoothDeviceClassMinorComputerServer = 2,
	kBluetoothDeviceClassMinorComputerLaptop = 3,
	kBluetoothDeviceClassMinorComputerHandheld = 4,
	kBluetoothDeviceClassMinorComputerPalmSized = 5,
	kBluetoothDeviceClassMinorComputerWearable = 6,
};

/* The minor classes of a phone. */
enum {
	kBluetoothDeviceClassMinorPhoneUnclassified = 0,
	kBluetoothDeviceClassMinorPhoneCellular = 1,
	kBluetoothDeviceClassMinorPhoneCordless = 2,
	kBluetoothDeviceClassMinorPhoneSmartPhone = 3,
	kBluetoothDeviceClassMinorPhoneWiredModemOrVoiceGateway = 4,
	kBluetoothDeviceClassMinorPhoneCommonISDNAccess = 5,
};

/* The minor classes of an audio device. */
enum {
	kBluetoothDeviceClassMinorAudioUnclassified = 0,
	kBluetoothDeviceClassMinorAudioHeadset = 1,
	kBluetoothDeviceClassMinorAudioHandsFree = 2,
	kBluetoothDeviceClassMinorAudioReserved1 = 3,
	kBluetoothDeviceClassMinorAudioMicrophone = 4,
	kBluetoothDeviceClassMinorAudioLoudspeaker = 5,
	kBluetoothDeviceClassMinorAudioHeadphones = 6,
	kBluetoothDeviceClassMinorAudioPortable = 7,
	kBluetoothDeviceClassMinorAudioCar = 8,
	kBluetoothDeviceClassMinorAudioSetTopBox = 9,
	kBluetoothDeviceClassMinorAudioHiFi = 0x000A,
	kBluetoothDeviceClassMinorAudioVCR = 0x000B,
	kBluetoothDeviceClassMinorAudioVideoCamera = 0x000C,
	kBluetoothDeviceClassMinorAudioCamcorder = 0x000D,
	kBluetoothDeviceClassMinorAudioVideoMonitor = 0x000E,
	kBluetoothDeviceClassMinorAudioVideoDisplayAndLoudspeaker = 0x000F,
	kBluetoothDeviceClassMinorAudioVideoConferencing = 0x0010,
	kBluetoothDeviceClassMinorAudioReserved2 = 0x0011,
	kBluetoothDeviceClassMinorAudioGamingToy = 0x0012,
};

/* The first minor class field of a peripheral (bits 6 and 7). */
enum {
	kBluetoothDeviceClassMinorPeripheral1Keyboard = 0x0010,
	kBluetoothDeviceClassMinorPeripheral1Pointing = 0x0020,
	kBluetoothDeviceClassMinorPeripheral1Combo = 0x0030,
};

/* The second minor class field of a peripheral (bits 2 to 5). */
enum {
	kBluetoothDeviceClassMinorPeripheral2Unclassified = 0,
	kBluetoothDeviceClassMinorPeripheral2Joystick = 1,
	kBluetoothDeviceClassMinorPeripheral2Gamepad = 2,
	kBluetoothDeviceClassMinorPeripheral2RemoteControl = 3,
	kBluetoothDeviceClassMinorPeripheral2SensingDevice = 4,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothDeviceClassMinorPeripheral2DigitizerTablet = 5,
	kBluetoothDeviceClassMinorPeripheral2CardReader = 6,
	kBluetoothDeviceClassMinorPeripheral2DigitalPen = 7,
	kBluetoothDeviceClassMinorPeripheral2HandheldScanner = 8,
	kBluetoothDeviceClassMinorPeripheral2GesturalInputDevice = 9,
	kBluetoothDeviceClassMinorPeripheral2AnyPointing = 'poin',
#endif
};

/* The first minor class field of an imaging device (bits 4 to 7). */
enum {
	kBluetoothDeviceClassMinorImaging1Display = 4,
	kBluetoothDeviceClassMinorImaging1Camera = 8,
	kBluetoothDeviceClassMinorImaging1Scanner = 0x0010,
	kBluetoothDeviceClassMinorImaging1Printer = 0x0020,
};

/* The second minor class field of an imaging device (bits 2 and 3). */
enum {
	kBluetoothDeviceClassMinorImaging2Unclassified = 0,
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The minor classes of a wearable device. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothDeviceClassMinorWearableWristWatch = 1,
	kBluetoothDeviceClassMinorWearablePager = 2,
	kBluetoothDeviceClassMinorWearableJacket = 3,
	kBluetoothDeviceClassMinorWearableHelmet = 4,
	kBluetoothDeviceClassMinorWearableGlasses = 5,
#endif
};
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The minor classes of a toy. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothDeviceClassMinorToyRobot = 1,
	kBluetoothDeviceClassMinorToyVehicle = 2,
	kBluetoothDeviceClassMinorToyDollActionFigure = 3,
	kBluetoothDeviceClassMinorToyController = 4,
	kBluetoothDeviceClassMinorToyGame = 5,
#endif
};
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The minor classes of a health device. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothDeviceClassMinorHealthUndefined = 0,
	kBluetoothDeviceClassMinorHealthBloodPressureMonitor = 1,
	kBluetoothDeviceClassMinorHealthThermometer = 2,
	kBluetoothDeviceClassMinorHealthScale = 3,
	kBluetoothDeviceClassMinorHealthGlucoseMeter = 4,
	kBluetoothDeviceClassMinorHealthPulseOximeter = 5,
	kBluetoothDeviceClassMinorHealthHeartRateMonitor = 6,
	kBluetoothDeviceClassMinorHealthDataDisplay = 7,
#endif
};
#endif

/* The minor device classes (bits 2 to 7 of the class of device). */
enum {
	kBluetoothDeviceClassMinorAny = '****',
	kBluetoothDeviceClassMinorNone = 'none',
	kBluetoothDeviceClassMinorEnd = 'nonf',
};

/* The L2CAP protocol service multiplexers. */
enum {
	kBluetoothL2CAPPSMNone = 0,
	kBluetoothL2CAPPSMReservedStart = 1,
	kBluetoothL2CAPPSMSDP = 1,
	kBluetoothL2CAPPSMRFCOMM = 3,
	kBluetoothL2CAPPSMTCS_BIN = 5,
	kBluetoothL2CAPPSMTCS_BIN_Cordless = 7,
	kBluetoothL2CAPPSMBNEP = 0x000F,
	kBluetoothL2CAPPSMHIDControl = 0x0011,
	kBluetoothL2CAPPSMHIDInterrupt = 0x0013,
	kBluetoothL2CAPPSMAVCTP = 0x0017,
	kBluetoothL2CAPPSMAVDTP = 0x0019,
	kBluetoothL2CAPPSMUID_C_Plane = 0x001D,
	kBluetoothL2CAPPSMReservedEnd = 0x1000,
	kBluetoothL2CAPPSMDynamicStart = 0x1001,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothL2CAPPSMD2D = 0x100F,
#endif
	kBluetoothL2CAPPSMDynamicEnd = 0xFFFF,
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
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
	kBluetoothSDPUUID16ServiceClassHandsfree = 0x111E,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothSDPUUID16ServiceClassHandsFreeAudioGateway = 0x111F,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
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
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothSDPUUID16ServiceClassAudioVideo = 0x112C,
	kBluetoothSDPUUID16ServiceClassSIM_Access = 0x112D,
	kBluetoothSDPUUID16ServiceClassPhonebookAccess_PCE = 0x112E,
	kBluetoothSDPUUID16ServiceClassPhonebookAccess_PSE = 0x112F,
	kBluetoothSDPUUID16ServiceClassPhonebookAccess = 0x1130,
	kBluetoothSDPUUID16ServiceClassHeadset_HS = 0x1131,
	kBluetoothSDPUUID16ServiceClassMessageAccessServer = 0x1132,
	kBluetoothSDPUUID16ServiceClassMessageNotificationServer = 0x1133,
	kBluetoothSDPUUID16ServiceClassMessageAccessProfile = 0x1134,
#endif
	kBluetoothSDPUUID16ServiceClassPnPInformation = 0x1200,
	kBluetoothSDPUUID16ServiceClassGenericNetworking = 0x1201,
	kBluetoothSDPUUID16ServiceClassGenericFileTransfer = 0x1202,
	kBluetoothSDPUUID16ServiceClassGenericAudio = 0x1203,
	kBluetoothSDPUUID16ServiceClassGenericTelephony = 0x1204,
};

/* The 16-bit SDP UUIDs of protocols. */
enum {
	kBluetoothSDPUUID16Base = 0,
	kBluetoothSDPUUID16SDP = 1,
	kBluetoothSDPUUID16UDP = 2,
	kBluetoothSDPUUID16RFCOMM = 3,
	kBluetoothSDPUUID16TCP = 4,
	kBluetoothSDPUUID16TCSBIN = 5,
	kBluetoothSDPUUID16TCSAT = 6,
	kBluetoothSDPUUID16OBEX = 8,
	kBluetoothSDPUUID16IP = 9,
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
	kBluetoothSDPUUID16L2CAP = 0x0100,
};

/* The SDP attributes of the device identification profile. */
enum {
	kBluetoothSDPAttributeDeviceIdentifierServiceDescription = 1,
	kBluetoothSDPAttributeDeviceIdentifierDocumentationURL = 0x000A,
	kBluetoothSDPAttributeDeviceIdentifierClientExecutableURL = 0x000B,
	kBluetoothSDPAttributeDeviceIdentifierSpecificationID = 0x0200,
	kBluetoothSDPAttributeDeviceIdentifierVendorID = 0x0201,
	kBluetoothSDPAttributeDeviceIdentifierProductID = 0x0202,
	kBluetoothSDPAttributeDeviceIdentifierVersion = 0x0203,
	kBluetoothSDPAttributeDeviceIdentifierPrimaryRecord = 0x0204,
	kBluetoothSDPAttributeDeviceIdentifierVendorIDSource = 0x0205,
	kBluetoothSDPAttributeDeviceIdentifierReservedRangeStart = 0x0206,
	kBluetoothSDPAttributeDeviceIdentifierReservedRangeEnd = 0x02FF,
};

/* The SDP attributes of a language base. */
enum {
	kBluetoothSDPAttributeIdentifierLanguageBaseAttributeIDList = 6,
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The SDP attributes of the HID profile. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothSDPAttributeIdentifierHIDReleaseNumber = 0x0200,
	kBluetoothSDPAttributeIdentifierHIDParserVersion = 0x0201,
	kBluetoothSDPAttributeIdentifierHIDDeviceSubclass = 0x0202,
	kBluetoothSDPAttributeIdentifierHIDCountryCode = 0x0203,
	kBluetoothSDPAttributeIdentifierHIDVirtualCable = 0x0204,
	kBluetoothSDPAttributeIdentifierHIDReconnectInitiate = 0x0205,
	kBluetoothSDPAttributeIdentifierHIDDescriptorList = 0x0206,
	kBluetoothSDPAttributeIdentifierHIDLangIDBaseList = 0x0207,
	kBluetoothSDPAttributeIdentifierHIDSDPDisable = 0x0208,
	kBluetoothSDPAttributeIdentifierHIDBatteryPower = 0x0209,
	kBluetoothSDPAttributeIdentifierHIDRemoteWake = 0x020A,
	kBluetoothSDPAttributeIdentifierHIDProfileVersion = 0x020B,
	kBluetoothSDPAttributeIdentifierHIDSupervisionTimeout = 0x020C,
	kBluetoothSDPAttributeIdentifierHIDNormallyConnectable = 0x020D,
	kBluetoothSDPAttributeIdentifierHIDBootDevice = 0x020E,
#endif
};
#endif

/* The offsets of the text attributes from the language base. */
enum {
	kBluetoothSDPAttributeIdentifierServiceName = 0,
	kBluetoothSDPAttributeIdentifierServiceDescription = 1,
	kBluetoothSDPAttributeIdentifierProviderName = 2,
};

/* The SDP attribute identifiers. */
enum {
	kBluetoothSDPAttributeIdentifierServiceRecordHandle = 0,
	kBluetoothSDPAttributeIdentifierServiceClassIDList = 1,
	kBluetoothSDPAttributeIdentifierServiceRecordState = 2,
	kBluetoothSDPAttributeIdentifierServiceID = 3,
	kBluetoothSDPAttributeIdentifierProtocolDescriptorList = 4,
	kBluetoothSDPAttributeIdentifierBrowseGroupList = 5,
	kBluetoothSDPAttributeIdentifierServiceInfoTimeToLive = 7,
	kBluetoothSDPAttributeIdentifierServiceAvailability = 8,
	kBluetoothSDPAttributeIdentifierBluetoothProfileDescriptorList = 9,
	kBluetoothSDPAttributeIdentifierDocumentationURL = 0x000A,
	kBluetoothSDPAttributeIdentifierClientExecutableURL = 0x000B,
	kBluetoothSDPAttributeIdentifierIconURL = 0x000C,
	kBluetoothSDPAttributeIdentifierAdditionalProtocolsDescriptorList = 0x000D,
	kBluetoothSDPAttributeIdentifierGroupID = 0x0200,
	kBluetoothSDPAttributeIdentifierIPSubnet = 0x0200,
	kBluetoothSDPAttributeIdentifierVersionNumberList = 0x0200,
	kBluetoothSDPAttributeIdentifierServiceDatabaseState = 0x0201,
	kBluetoothSDPAttributeIdentifierServiceVersion = 0x0300,
	kBluetoothSDPAttributeIdentifierExternalNetwork = 0x0301,
	kBluetoothSDPAttributeIdentifierNetwork = 0x0301,
	kBluetoothSDPAttributeIdentifierSupportedDataStoresList = 0x0301,
	kBluetoothSDPAttributeIdentifierFaxClass1Support = 0x0302,
	kBluetoothSDPAttributeIdentifierRemoteAudioVolumeControl = 0x0302,
	kBluetoothSDPAttributeIdentifierFaxClass2_0Support = 0x0303,
	kBluetoothSDPAttributeIdentifierSupporterFormatsList = 0x0303,
	kBluetoothSDPAttributeIdentifierFaxClass2Support = 0x0304,
	kBluetoothSDPAttributeIdentifierAudioFeedbackSupport = 0x0305,
	kBluetoothSDPAttributeIdentifierNetworkAddress = 0x0306,
	kBluetoothSDPAttributeIdentifierWAPGateway = 0x0307,
	kBluetoothSDPAttributeIdentifierHomepageURL = 0x0308,
	kBluetoothSDPAttributeIdentifierWAPStackType = 0x0309,
	kBluetoothSDPAttributeIdentifierSecurityDescription = 0x030A,
	kBluetoothSDPAttributeIdentifierNetAccessType = 0x030B,
	kBluetoothSDPAttributeIdentifierMaxNetAccessRate = 0x030C,
	kBluetoothSDPAttributeIdentifierSupportedCapabilities = 0x0310,
	kBluetoothSDPAttributeIdentifierSupportedFeatures = 0x0311,
	kBluetoothSDPAttributeIdentifierSupportedFunctions = 0x0312,
	kBluetoothSDPAttributeIdentifierTotalImagingDataCapacity = 0x0313,
};

/* The protocol parameters of an SDP protocol descriptor. */
enum {
	kBluetoothSDPProtocolParameterBNEPVersion = 1,
	kBluetoothSDPProtocolParameterL2CAPPSM = 1,
	kBluetoothSDPProtocolParameterRFCOMMChannel = 1,
	kBluetoothSDPProtocolParameterTCPPort = 1,
	kBluetoothSDPProtocolParameterUDPPort = 1,
	kBluetoothSDPProtocolParameterBNEPSupportedNetworkPacketTypeList = 2,
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The LMP versions. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothLMPVersionCoreSpecification1_0b = 0,
	kBluetoothLMPVersionCoreSpecification1_1 = 1,
	kBluetoothLMPVersionCoreSpecification1_2 = 2,
	kBluetoothLMPVersionCoreSpecification2_0EDR = 3,
	kBluetoothLMPVersionCoreSpecification2_1EDR = 4,
	kBluetoothLMPVersionCoreSpecification3_0HS = 5,
	kBluetoothLMPVersionCoreSpecification4_0 = 6,
#endif
};
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The HCI versions. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCIVersionCoreSpecification1_0b = 0,
	kBluetoothHCIVersionCoreSpecification1_1 = 1,
	kBluetoothHCIVersionCoreSpecification1_2 = 2,
	kBluetoothHCIVersionCoreSpecification2_0EDR = 3,
	kBluetoothHCIVersionCoreSpecification2_1EDR = 4,
	kBluetoothHCIVersionCoreSpecification3_0HS = 5,
	kBluetoothHCIVersionCoreSpecification4_0 = 6,
#endif
};
#endif

/* The data types of an extended inquiry response. */
enum {
	kBluetoothHCIExtendedInquiryResponseDataTypeFlags = 1,
	kBluetoothHCIExtendedInquiryResponseDataType16BitServiceClassUUIDsWithMoreAvailable = 2,
	kBluetoothHCIExtendedInquiryResponseDataType16BitServiceClassUUIDsCompleteList = 3,
	kBluetoothHCIExtendedInquiryResponseDataType32BitServiceClassUUIDsWithMoreAvailable = 4,
	kBluetoothHCIExtendedInquiryResponseDataType32BitServiceClassUUIDsCompleteList = 5,
	kBluetoothHCIExtendedInquiryResponseDataType128BitServiceClassUUIDsWithMoreAvailable = 6,
	kBluetoothHCIExtendedInquiryResponseDataType128BitServiceClassUUIDsCompleteList = 7,
	kBluetoothHCIExtendedInquiryResponseDataTypeShortenedLocalName = 8,
	kBluetoothHCIExtendedInquiryResponseDataTypeCompleteLocalName = 9,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCIExtendedInquiryResponseDataTypeTransmitPowerLevel = 0x000A,
	kBluetoothHCIExtendedInquiryResponseDataTypeSSPOOBClassOfDevice = 0x000D,
	kBluetoothHCIExtendedInquiryResponseDataTypeSSPOOBSimplePairingHashC = 0x000E,
	kBluetoothHCIExtendedInquiryResponseDataTypeSSPOOBSimplePairingRandomizerR = 0x000F,
	kBluetoothHCIExtendedInquiryResponseDataTypeDeviceID = 0x0010,
	kBluetoothHCIExtendedInquiryResponseDataTypeSecurityManagerTKValue = 0x0010,
	kBluetoothHCIExtendedInquiryResponseDataTypeSecurityManagerOOBFlags = 0x0011,
	kBluetoothHCIExtendedInquiryResponseDataTypeSlaveConnectionIntervalRange = 0x0012,
	kBluetoothHCIExtendedInquiryResponseDataTypeServiceSolicitation16BitUUIDs = 0x0014,
	kBluetoothHCIExtendedInquiryResponseDataTypeServiceSolicitation128BitUUIDs = 0x0015,
	kBluetoothHCIExtendedInquiryResponseDataTypeServiceData = 0x0016,
#endif
	kBluetoothHCIExtendedInquiryResponseDataTypeManufacturerSpecificData = 0x00FF,
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The company identifiers. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothCompanyIdentiferEricssonTechnologyLicensing = 0,
	kBluetoothCompanyIdentiferNokiaMobilePhones = 1,
	kBluetoothCompanyIdentiferIntel = 2,
	kBluetoothCompanyIdentiferIBM = 3,
	kBluetoothCompanyIdentiferToshiba = 4,
	kBluetoothCompanyIdentifer3Com = 5,
	kBluetoothCompanyIdentiferMicrosoft = 6,
	kBluetoothCompanyIdentiferLucent = 7,
	kBluetoothCompanyIdentiferMotorola = 8,
	kBluetoothCompanyIdentiferInfineonTechnologiesAG = 9,
	kBluetoothCompanyIdentiferCambridgeSiliconRadio = 0x000A,
	kBluetoothCompanyIdentiferSiliconWave = 0x000B,
	kBluetoothCompanyIdentiferDigianswerAS = 0x000C,
	kBluetoothCompanyIdentiferTexasInstruments = 0x000D,
	kBluetoothCompanyIdentiferParthusTechnologies = 0x000E,
	kBluetoothCompanyIdentiferBroadcom = 0x000F,
	kBluetoothCompanyIdentiferMitelSemiconductor = 0x0010,
	kBluetoothCompanyIdentiferWidcomm = 0x0011,
	kBluetoothCompanyIdentiferZeevo = 0x0012,
	kBluetoothCompanyIdentiferAtmel = 0x0013,
	kBluetoothCompanyIdentiferMistubishiElectric = 0x0014,
	kBluetoothCompanyIdentiferRTXTelecom = 0x0015,
	kBluetoothCompanyIdentiferKCTechnology = 0x0016,
	kBluetoothCompanyIdentiferNewlogic = 0x0017,
	kBluetoothCompanyIdentiferTransilica = 0x0018,
	kBluetoothCompanyIdentiferRohdeandSchwarz = 0x0019,
	kBluetoothCompanyIdentiferTTPCom = 0x001A,
	kBluetoothCompanyIdentiferSigniaTechnologies = 0x001B,
	kBluetoothCompanyIdentiferConexantSystems = 0x001C,
	kBluetoothCompanyIdentiferQualcomm = 0x001D,
	kBluetoothCompanyIdentiferInventel = 0x001E,
	kBluetoothCompanyIdentiferAVMBerlin = 0x001F,
	kBluetoothCompanyIdentiferBandspeed = 0x0020,
	kBluetoothCompanyIdentiferMansella = 0x0021,
	kBluetoothCompanyIdentiferNEC = 0x0022,
	kBluetoothCompanyIdentiferWavePlusTechnology = 0x0023,
	kBluetoothCompanyIdentiferAlcatel = 0x0024,
	kBluetoothCompanyIdentiferPhilipsSemiconductor = 0x0025,
	kBluetoothCompanyIdentiferCTechnologies = 0x0026,
	kBluetoothCompanyIdentiferOpenInterface = 0x0027,
	kBluetoothCompanyIdentiferRFCMicroDevices = 0x0028,
	kBluetoothCompanyIdentiferHitachi = 0x0029,
	kBluetoothCompanyIdentiferSymbolTechnologies = 0x002A,
	kBluetoothCompanyIdentiferTenovis = 0x002B,
	kBluetoothCompanyIdentiferMacronixInternational = 0x002C,
	kBluetoothCompanyIdentiferGCTSemiconductor = 0x002D,
	kBluetoothCompanyIdentiferNorwoodSystems = 0x002E,
	kBluetoothCompanyIdentiferMewTelTechnology = 0x002F,
	kBluetoothCompanyIdentiferSTMicroelectronics = 0x0030,
	kBluetoothCompanyIdentiferSynopsys = 0x0031,
	kBluetoothCompanyIdentiferRedMCommunications = 0x0032,
	kBluetoothCompanyIdentiferCommil = 0x0033,
	kBluetoothCompanyIdentiferCATC = 0x0034,
	kBluetoothCompanyIdentiferEclipse = 0x0035,
	kBluetoothCompanyIdentiferRenesasTechnology = 0x0036,
	kBluetoothCompanyIdentiferMobilian = 0x0037,
	kBluetoothCompanyIdentiferTerax = 0x0038,
	kBluetoothCompanyIdentiferIntegratedSystemSolution = 0x0039,
	kBluetoothCompanyIdentiferMatsushitaElectricIndustrial = 0x003A,
	kBluetoothCompanyIdentiferGennum = 0x003B,
	kBluetoothCompanyIdentiferResearchInMotion = 0x003C,
	kBluetoothCompanyIdentiferIPextreme = 0x003D,
	kBluetoothCompanyIdentiferSystemsAndChips = 0x003E,
	kBluetoothCompanyIdentiferBluetoothSIG = 0x003F,
	kBluetoothCompanyIdentiferSeikoEpson = 0x0040,
	kBluetoothCompanyIdentiferIntegratedSiliconSolution = 0x0041,
	kBluetoothCompanyIdentiferCONWISETechnology = 0x0042,
	kBluetoothCompanyIdentiferParrotSA = 0x0043,
	kBluetoothCompanyIdentiferSocketCommunications = 0x0044,
	kBluetoothCompanyIdentiferAtherosCommunications = 0x0045,
	kBluetoothCompanyIdentiferMediaTek = 0x0046,
	kBluetoothCompanyIdentiferBluegiga = 0x0047,
	kBluetoothCompanyIdentiferMarvellTechnologyGroup = 0x0048,
	kBluetoothCompanyIdentifer3DSP = 0x0049,
	kBluetoothCompanyIdentiferAccelSemiconductor = 0x004A,
	kBluetoothCompanyIdentiferContinentialAutomotiveSystems = 0x004B,
	kBluetoothCompanyIdentiferApple = 0x004C,
	kBluetoothCompanyIdentiferStaccatoCommunications = 0x004D,
	kBluetoothCompanyIdentiferAvagoTechnologies = 0x004E,
	kBluetoothCompanyIdentiferAPT = 0x004F,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothCompanyIdentiferSiRFTechnology = 0x0050,
	kBluetoothCompanyIdentiferTZeroTechnologies = 0x0051,
	kBluetoothCompanyIdentiferJandM = 0x0052,
	kBluetoothCompanyIdentiferFree2Move = 0x0053,
	kBluetoothCompanyIdentifer3DiJoy = 0x0054,
	kBluetoothCompanyIdentiferPlantronics = 0x0055,
	kBluetoothCompanyIdentiferSonyEricssonMobileCommunications = 0x0056,
	kBluetoothCompanyIdentiferHarmonInternational = 0x0057,
	kBluetoothCompanyIdentiferVisio = 0x0058,
	kBluetoothCompanyIdentiferNordicSemiconductor = 0x0059,
	kBluetoothCompanyIdentiferEMMicroElectronicMarin = 0x005A,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothCompanyIdentiferInteropIdentifier = 0xFFFF,
#endif
};
#endif
#endif /* __IOBLUETOOTH_BLUETOOTHASSIGNEDNUMBERS_H__ */
