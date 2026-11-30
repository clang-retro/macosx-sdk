/*
 * Bluetooth.h: the basic types and constants of Bluetooth: device
 * addresses, class of device, HCI, L2CAP, RFCOMM and SDP values.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation and the
 * Bluetooth core specification.
 */
#ifndef __IOBLUETOOTH_BLUETOOTH_H__
#define __IOBLUETOOTH_BLUETOOTH_H__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOReturn.h>
#include <IOBluetooth/BluetoothAssignedNumbers.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Baseband types. */
typedef UInt16 BluetoothConnectionHandle;
typedef UInt8 BluetoothLMPHandle;
typedef UInt8 BluetoothReasonCode;
typedef UInt8 BluetoothEncryptionEnable;
typedef UInt8 BluetoothKeyFlag;
typedef UInt8 BluetoothKeyType;
typedef UInt16 BluetoothPacketType;
typedef UInt8 BluetoothLAP[3];
typedef UInt8 BluetoothPageScanRepetitionMode;
typedef UInt8 BluetoothPageScanPeriodMode;
typedef UInt8 BluetoothPageScanMode;
typedef UInt16 BluetoothClockOffset;
typedef UInt8 BluetoothRole;
typedef UInt8 BluetoothAllowRoleSwitch;
typedef UInt8 BluetoothLinkType;
typedef UInt32 BluetoothClassOfDevice;
typedef UInt32 BluetoothServiceClassMajor;
typedef UInt32 BluetoothDeviceClassMajor;
typedef UInt32 BluetoothDeviceClassMinor;
typedef UInt16 BluetoothManufacturerName;
typedef UInt8 BluetoothLMPVersion;
typedef UInt16 BluetoothLMPSubversion;

enum {
	kBluetoothConnectionHandleNone = 0xFFFF
};

/* The kinds of a link. */
enum BluetoothLinkTypes {
	kBluetoothSCOConnection = 0,
	kBluetoothACLConnection = 1,
	kBluetoothESCOConnection = 2,
	kBluetoothLinkTypeNone = 0xFF
};

/* The roles of a device in a connection. */
enum {
	kBluetoothRoleBecomeMaster = 0x00,
	kBluetoothRoleRemainSlave = 0x01
};

enum {
	kBluetoothDontAllowRoleSwitch = 0x00,
	kBluetoothAllowRoleSwitch = 0x01
};

/* A Bluetooth device address (BD_ADDR), 6 bytes. */
typedef struct BluetoothDeviceAddress {
	UInt8 data[6];
} BluetoothDeviceAddress;

/* A link key, 16 bytes. */
typedef struct BluetoothKey {
	UInt8 data[16];
} BluetoothKey;

/* A PIN code, 1 to 16 bytes. */
typedef struct BluetoothPINCode {
	UInt8 data[16];
} BluetoothPINCode;

/* The user-friendly name of a device: UTF-8, up to 248 bytes, 0-terminated. */
typedef UInt8 BluetoothDeviceName[256];

/* Get the fields of a class of device value. */
#define BluetoothGetDeviceClassMajor(inCOD) (((inCOD) & 0x00001F00) >> 8)
#define BluetoothGetDeviceClassMinor(inCOD) (((inCOD) & 0x000000FC) >> 2)
#define BluetoothGetServiceClassMajor(inCOD) (((inCOD) & 0x00FFE000) >> 13)
#define BluetoothMakeClassOfDevice(inServiceClassMajor, inDeviceClassMajor, inDeviceClassMinor) \
	((((inServiceClassMajor) << 13) & 0x00FFE000) | (((inDeviceClassMajor) << 8) & 0x00001F00) | \
	 (((inDeviceClassMinor) << 2) & 0x000000FC))

/* L2CAP. */
typedef UInt16 BluetoothL2CAPPSM;
typedef UInt16 BluetoothL2CAPChannelID;
typedef UInt16 BluetoothL2CAPMTU;
typedef UInt16 BluetoothL2CAPFlushTimeout;
typedef UInt16 BluetoothL2CAPLinkTimeout;
typedef UInt8 BluetoothL2CAPCommandCode;
typedef UInt8 BluetoothL2CAPCommandID;
typedef UInt16 BluetoothL2CAPCommandByteCount;
typedef UInt16 BluetoothL2CAPCommandRejectReason;
typedef UInt16 BluetoothL2CAPConnectionResult;
typedef UInt16 BluetoothL2CAPConnectionStatus;
typedef UInt16 BluetoothL2CAPConfigurationResult;
typedef UInt8 BluetoothL2CAPConfigurationOption;
typedef UInt16 BluetoothL2CAPInformationType;
typedef UInt16 BluetoothL2CAPInformationResult;

/* The fixed L2CAP channel identifiers. */
enum {
	kBluetoothL2CAPChannelNull = 0x0000,
	kBluetoothL2CAPChannelSignalling = 0x0001,
	kBluetoothL2CAPChannelConnectionLessData = 0x0002,
	kBluetoothL2CAPChannelReservedStart = 0x0003,
	kBluetoothL2CAPChannelReservedEnd = 0x003F,
	kBluetoothL2CAPChannelDynamicStart = 0x0040,
	kBluetoothL2CAPChannelDynamicEnd = 0xFFFF,
	kBluetoothL2CAPChannelEnd = 0xFFFF
};

/* The L2CAP signalling command codes. */
enum {
	kBluetoothL2CAPCommandCodeReserved = 0x00,
	kBluetoothL2CAPCommandCodeCommandReject = 0x01,
	kBluetoothL2CAPCommandCodeConnectionRequest = 0x02,
	kBluetoothL2CAPCommandCodeConnectionResponse = 0x03,
	kBluetoothL2CAPCommandCodeConfigureRequest = 0x04,
	kBluetoothL2CAPCommandCodeConfigureResponse = 0x05,
	kBluetoothL2CAPCommandCodeDisconnectionRequest = 0x06,
	kBluetoothL2CAPCommandCodeDisconnectionResponse = 0x07,
	kBluetoothL2CAPCommandCodeEchoRequest = 0x08,
	kBluetoothL2CAPCommandCodeEchoResponse = 0x09,
	kBluetoothL2CAPCommandCodeInformationRequest = 0x0A,
	kBluetoothL2CAPCommandCodeInformationResponse = 0x0B
};

/* The L2CAP connection results. */
enum {
	kBluetoothL2CAPConnectionResultSuccessful = 0x0000,
	kBluetoothL2CAPConnectionResultPending = 0x0001,
	kBluetoothL2CAPConnectionResultRefusedPSMNotSupported = 0x0002,
	kBluetoothL2CAPConnectionResultRefusedSecurityBlock = 0x0003,
	kBluetoothL2CAPConnectionResultRefusedNoResources = 0x0004
};

/* The L2CAP configuration results. */
enum {
	kBluetoothL2CAPConfigurationResultSuccess = 0x0000,
	kBluetoothL2CAPConfigurationResultUnacceptableParams = 0x0001,
	kBluetoothL2CAPConfigurationResultRejected = 0x0002,
	kBluetoothL2CAPConfigurationResultUnknownOptions = 0x0003
};

/* The L2CAP configuration options. */
enum {
	kBluetoothL2CAPConfigurationOptionMTU = 0x01,
	kBluetoothL2CAPConfigurationOptionFlushTimeout = 0x02,
	kBluetoothL2CAPConfigurationOptionQoS = 0x03
};

enum {
	kBluetoothL2CAPMTULowest = 0x0001,
	kBluetoothL2CAPMTUMinimum = 0x0030,
	kBluetoothL2CAPMTUMaximum = 0xFFFF
};

/* RFCOMM. */
typedef UInt8 BluetoothRFCOMMChannelID;
typedef UInt16 BluetoothRFCOMMMTU;

enum {
	kBluetoothRFCOMMChannelIDMin = 1,
	kBluetoothRFCOMMChannelIDMax = 30
};

/* The parity of an RFCOMM port. */
typedef enum BluetoothRFCOMMParityType {
	kBluetoothRFCOMMParityTypeNoParity = 0,
	kBluetoothRFCOMMParityTypeOddParity,
	kBluetoothRFCOMMParityTypeEvenParity,
	kBluetoothRFCOMMParityTypeMaxParity
} BluetoothRFCOMMParityType;

/* The line status of an RFCOMM port. */
typedef enum BluetoothRFCOMMLineStatus {
	BluetoothRFCOMMLineStatusNoError = 0,
	BluetoothRFCOMMLineStatusOverrunError,
	BluetoothRFCOMMLineStatusParityError,
	BluetoothRFCOMMLineStatusFramingError
} BluetoothRFCOMMLineStatus;

/* SDP. */
typedef UInt8 BluetoothSDPPDUID;
typedef UInt16 BluetoothSDPTransactionID;
typedef UInt16 BluetoothSDPErrorCode;
typedef UInt32 BluetoothSDPServiceRecordHandle;
typedef UInt8 BluetoothSDPDataElementTypeDescriptor;
typedef UInt8 BluetoothSDPDataElementSizeDescriptor;
typedef UInt16 BluetoothSDPUUID16;
typedef UInt32 BluetoothSDPUUID32;
typedef UInt16 BluetoothSDPServiceAttributeID;

/* The SDP protocol data units. */
enum {
	kBluetoothSDPPDUIDReserved = 0,
	kBluetoothSDPPDUIDErrorResponse = 1,
	kBluetoothSDPPDUIDServiceSearchRequest = 2,
	kBluetoothSDPPDUIDServiceSearchResponse = 3,
	kBluetoothSDPPDUIDServiceAttributeRequest = 4,
	kBluetoothSDPPDUIDServiceAttributeResponse = 5,
	kBluetoothSDPPDUIDServiceSearchAttributeRequest = 6,
	kBluetoothSDPPDUIDServiceSearchAttributeResponse = 7
};

/* The SDP error codes. */
enum {
	kBluetoothSDPErrorCodeSuccess = 0x0000,
	kBluetoothSDPErrorCodeReserved = 0x0000,
	kBluetoothSDPErrorCodeInvalidSDPVersion = 0x0001,
	kBluetoothSDPErrorCodeInvalidServiceRecordHandle = 0x0002,
	kBluetoothSDPErrorCodeInvalidRequestSyntax = 0x0003,
	kBluetoothSDPErrorCodeInvalidPDUSize = 0x0004,
	kBluetoothSDPErrorCodeInvalidContinuationState = 0x0005,
	kBluetoothSDPErrorCodeInsufficientResources = 0x0006
};

/* The types of an SDP data element. */
enum {
	kBluetoothSDPDataElementTypeNil = 0,
	kBluetoothSDPDataElementTypeUnsignedInt = 1,
	kBluetoothSDPDataElementTypeSignedInt = 2,
	kBluetoothSDPDataElementTypeUUID = 3,
	kBluetoothSDPDataElementTypeString = 4,
	kBluetoothSDPDataElementTypeBoolean = 5,
	kBluetoothSDPDataElementTypeDataElementSequence = 6,
	kBluetoothSDPDataElementTypeDataElementAlternative = 7,
	kBluetoothSDPDataElementTypeURL = 8,
	kBluetoothSDPDataElementTypeReservedStart = 9,
	kBluetoothSDPDataElementTypeReservedEnd = 31
};

/* HCI. */
typedef UInt16 BluetoothHCICommandOpCode;
typedef UInt8 BluetoothHCICommandOpCodeGroup;
typedef UInt16 BluetoothHCICommandOpCodeCommand;
typedef UInt8 BluetoothHCIEventCode;
typedef UInt32 BluetoothHCIVendorCommandSelector;
typedef UInt8 BluetoothHCIStatus;
typedef UInt8 BluetoothHCIErrorCode;
typedef UInt8 BluetoothHCIVersion;
typedef UInt16 BluetoothHCIRevision;
typedef UInt16 BluetoothHCIPageTimeout;
typedef UInt16 BluetoothHCIConnectionAcceptTimeout;
typedef UInt8 BluetoothHCIAuthenticationEnable;
typedef UInt8 BluetoothHCIEncryptionMode;
typedef UInt8 BluetoothHCIPageScanMode;
typedef UInt8 BluetoothHCIPageScanPeriodMode;
typedef UInt8 BluetoothHCIPageScanEnableState;
typedef UInt8 BluetoothHCIInquiryLength;
typedef UInt8 BluetoothHCIResponseCount;
typedef UInt8 BluetoothHCIRSSIValue;
typedef UInt8 BluetoothHCILinkQualityInfo;
typedef UInt16 BluetoothHCILinkPolicySettings;
typedef UInt8 BluetoothHCIRoleInfo;
typedef UInt8 BluetoothHCIQoSFlags;
typedef UInt8 BluetoothHCIDeleteStoredLinkKeyFlag;
typedef UInt8 BluetoothHCIReadStoredLinkKeysFlag;

/* The fields of an HCI command opcode. */
#define BluetoothHCIMakeCommandOpCode(cmdGroup, cmdNumber) \
	((((cmdGroup) & 0x003F) << 10) | ((cmdNumber) & 0x03FF))
#define BluetoothHCIExtractCommandOpCodeGroup(opCode) (((opCode) >> 10) & 0x003F)
#define BluetoothHCIExtractCommandOpCodeCommand(opCode) ((opCode) & 0x03FF)

/* The authentication settings. */
enum {
	kAuthenticationDisabled = 0x00,
	kAuthenticationEnabled = 0x01
};

/* The encryption settings. */
enum {
	kEncryptionDisabled = 0x00,
	kEncryptionOnlyForPointToPointPackets = 0x01,
	kEncryptionForBothPointToPointAndBroadcastPackets = 0x02
};

/* The page and inquiry scan settings. */
enum {
	kNoScansEnabled = 0x00,
	kInquiryScanEnabledPageScanDisabled = 0x01,
	kInquiryScanDisabledPageScanEnabled = 0x02,
	kInquiryScanEnabledPageScanEnabled = 0x03
};

/* The power state of the host controller. */
typedef enum BluetoothHCIPowerState {
	kBluetoothHCIPowerStateON = 0x01,
	kBluetoothHCIPowerStateOFF = 0x00,
	kBluetoothHCIPowerStateUnintialized = 0xFF
} BluetoothHCIPowerState;

/* The version of the local host controller. */
typedef struct BluetoothHCIVersionInfo {
	BluetoothManufacturerName manufacturerName;
	BluetoothLMPVersion lmpVersion;
	BluetoothLMPSubversion lmpSubVersion;
	BluetoothHCIVersion hciVersion;
	BluetoothHCIRevision hciRevision;
} BluetoothHCIVersionInfo;

/* The LMP features of a device: a bit mask of 8 bytes. */
typedef struct BluetoothHCISupportedFeatures {
	UInt8 data[8];
} BluetoothHCISupportedFeatures;

/* The callback information of an asynchronous HCI request. */
typedef struct BluetoothHCIRequestCallbackInfo {
	UInt32 userCallback;
	UInt32 userRefCon;
	UInt32 internalRefCon;
	UInt32 asyncIDRefCon;
	UInt32 reserved;
} BluetoothHCIRequestCallbackInfo;

/* The HCI error codes. */
enum {
	kBluetoothHCIErrorSuccess = 0x00,
	kBluetoothHCIErrorUnknownHCICommand = 0x01,
	kBluetoothHCIErrorNoConnection = 0x02,
	kBluetoothHCIErrorHardwareFailure = 0x03,
	kBluetoothHCIErrorPageTimeout = 0x04,
	kBluetoothHCIErrorAuthenticationFailure = 0x05,
	kBluetoothHCIErrorKeyMissing = 0x06,
	kBluetoothHCIErrorMemoryFull = 0x07,
	kBluetoothHCIErrorConnectionTimeout = 0x08,
	kBluetoothHCIErrorMaxNumberOfConnections = 0x09,
	kBluetoothHCIErrorMaxNumberOfSCOConnectionsToADevice = 0x0A,
	kBluetoothHCIErrorACLConnectionAlreadyExists = 0x0B,
	kBluetoothHCIErrorCommandDisallowed = 0x0C,
	kBluetoothHCIErrorHostRejectedLimitedResources = 0x0D,
	kBluetoothHCIErrorHostRejectedSecurityReasons = 0x0E,
	kBluetoothHCIErrorHostRejectedRemoteDeviceIsPersonal = 0x0F,
	kBluetoothHCIErrorHostTimeout = 0x10,
	kBluetoothHCIErrorUnsupportedFeatureOrParameterValue = 0x11,
	kBluetoothHCIErrorInvalidHCICommandParameters = 0x12,
	kBluetoothHCIErrorOtherEndTerminatedConnectionUserEnded = 0x13,
	kBluetoothHCIErrorOtherEndTerminatedConnectionLowResources = 0x14,
	kBluetoothHCIErrorOtherEndTerminatedConnectionAboutToPowerOff = 0x15,
	kBluetoothHCIErrorConnectionTerminatedByLocalHost = 0x16,
	kBluetoothHCIErrorRepeatedAttempts = 0x17,
	kBluetoothHCIErrorPairingNotAllowed = 0x18,
	kBluetoothHCIErrorUnknownLMPPDU = 0x19,
	kBluetoothHCIErrorUnsupportedRemoteFeature = 0x1A,
	kBluetoothHCIErrorSCOOffsetRejected = 0x1B,
	kBluetoothHCIErrorSCOIntervalRejected = 0x1C,
	kBluetoothHCIErrorSCOAirModeRejected = 0x1D,
	kBluetoothHCIErrorInvalidLMPParameters = 0x1E,
	kBluetoothHCIErrorUnspecifiedError = 0x1F,
	kBluetoothHCIErrorUnsupportedLMPParameterValue = 0x20,
	kBluetoothHCIErrorRoleChangeNotAllowed = 0x21,
	kBluetoothHCIErrorLMPResponseTimeout = 0x22,
	kBluetoothHCIErrorLMPErrorTransactionCollision = 0x23,
	kBluetoothHCIErrorLMPPDUNotAllowed = 0x24,
	kBluetoothHCIErrorEncryptionModeNotAcceptable = 0x25,
	kBluetoothHCIErrorUnitKeyUsed = 0x26,
	kBluetoothHCIErrorQoSNotSupported = 0x27,
	kBluetoothHCIErrorInstantPassed = 0x28,
	kBluetoothHCIErrorPairingWithUnitKeyNotSupported = 0x29,
	kBluetoothHCIErrorMax = 0x29
};

#ifdef __cplusplus
}
#endif

#endif
