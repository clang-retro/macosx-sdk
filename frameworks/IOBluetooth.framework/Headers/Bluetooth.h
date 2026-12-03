/*
 * Bluetooth.h: the basic types and constants of Bluetooth: device
 * addresses, class of device, baseband, HCI, L2CAP, RFCOMM, SDP, AMP
 * and LE values, and the HCI event structures.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation and the
 * Bluetooth core specification. The names and the values agree with
 * the measured API of the 10.5, 10.6 and 10.7 SDKs.
 */
#ifndef __IOBLUETOOTH_BLUETOOTH_H__
#define __IOBLUETOOTH_BLUETOOTH_H__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOReturn.h>
#include <libkern/OSByteOrder.h>
#include <IOBluetooth/BluetoothAssignedNumbers.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * The integer types of the Bluetooth types. The 10.7 SDK uses the C99
 * names. The earlier SDKs use the Carbon names.
 */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#define _RETRO_BT_U8 uint8_t
#define _RETRO_BT_U16 uint16_t
#define _RETRO_BT_U32 uint32_t
#define _RETRO_BT_U64 uint64_t
#else
#define _RETRO_BT_U8 UInt8
#define _RETRO_BT_U16 UInt16
#define _RETRO_BT_U32 UInt32
#define _RETRO_BT_U64 uint64_t
#endif

/* The scalar types. */
typedef _RETRO_BT_U8 BluetoothAFHMode;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef _RETRO_BT_U8 BluetoothAirMode;
#endif
typedef _RETRO_BT_U8 BluetoothAllowRoleSwitch;
typedef _RETRO_BT_U8 BluetoothAuthenticationRequirements;
typedef _RETRO_BT_U32 BluetoothClassOfDevice;
typedef _RETRO_BT_U16 BluetoothClockOffset;
typedef _RETRO_BT_U16 BluetoothConnectionHandle;
typedef _RETRO_BT_U32 BluetoothDeviceClassMajor;
typedef _RETRO_BT_U32 BluetoothDeviceClassMinor;
typedef _RETRO_BT_U8 BluetoothDeviceName[256];
typedef _RETRO_BT_U8 BluetoothEncryptionEnable;
typedef _RETRO_BT_U16 BluetoothHCIACLDataByteCount;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
typedef _RETRO_BT_U8 BluetoothHCIAFHChannelAssessmentMode;
#endif
typedef _RETRO_BT_U8 BluetoothHCIAuthenticationEnable;
typedef _RETRO_BT_U16 BluetoothHCIAutomaticFlushTimeout;
typedef _RETRO_BT_U16 BluetoothHCICommandOpCode;
typedef _RETRO_BT_U16 BluetoothHCICommandOpCodeCommand;
typedef _RETRO_BT_U8 BluetoothHCICommandOpCodeGroup;
typedef _RETRO_BT_U16 BluetoothHCIConnectionAcceptTimeout;
typedef _RETRO_BT_U8 BluetoothHCIConnectionMode;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef _RETRO_BT_U16 BluetoothHCIContentFormat;
#endif
typedef _RETRO_BT_U8 BluetoothHCICountryCode;
typedef _RETRO_BT_U8 BluetoothHCIDeleteStoredLinkKeyFlag;
typedef _RETRO_BT_U8 BluetoothHCIEncryptionMode;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef _RETRO_BT_U8 BluetoothHCIErroneousDataReporting;
#endif
typedef _RETRO_BT_U8 BluetoothHCIEventCode;
typedef _RETRO_BT_U64 BluetoothHCIEventMask;
typedef _RETRO_BT_U8 BluetoothHCIEventStatus;
typedef _RETRO_BT_U8 BluetoothHCIExtendedInquiryResponseDataType;
typedef _RETRO_BT_U8 BluetoothHCIFECRequired;
typedef _RETRO_BT_U16 BluetoothHCIFailedContactCount;
typedef _RETRO_BT_U8 BluetoothHCIFlowControlState;
typedef _RETRO_BT_U8 BluetoothHCIHoldModeActivity;
typedef _RETRO_BT_U8 BluetoothHCIInquiryAccessCodeCount;
typedef _RETRO_BT_U8 BluetoothHCIInquiryLength;
typedef _RETRO_BT_U8 BluetoothHCIInquiryMode;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef _RETRO_BT_U8 BluetoothHCIInquiryScanType;
#endif
typedef _RETRO_BT_U16 BluetoothHCILinkPolicySettings;
typedef _RETRO_BT_U8 BluetoothHCILinkQuality;
typedef _RETRO_BT_U8 BluetoothHCILoopbackMode;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef _RETRO_BT_U16 BluetoothHCIMaxLatency;
#endif
typedef _RETRO_BT_U16 BluetoothHCIModeInterval;
typedef _RETRO_BT_U8 BluetoothHCINumBroadcastRetransmissions;
typedef _RETRO_BT_U16 BluetoothHCINumLinkKeysDeleted;
typedef _RETRO_BT_U8 BluetoothHCINumLinkKeysToWrite;
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
typedef struct OpaqueBluetoothHCIOperationID *BluetoothHCIOperationID;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
typedef _RETRO_BT_U32 BluetoothHCIOperationID;
typedef _RETRO_BT_U8 BluetoothHCIPageNumber;
#endif
typedef _RETRO_BT_U8 BluetoothHCIPageScanEnableState;
typedef _RETRO_BT_U8 BluetoothHCIPageScanMode;
typedef _RETRO_BT_U8 BluetoothHCIPageScanPeriodMode;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef _RETRO_BT_U8 BluetoothHCIPageScanType;
#endif
typedef _RETRO_BT_U16 BluetoothHCIPageTimeout;
typedef _RETRO_BT_U8 BluetoothHCIParamByteCount;
typedef _RETRO_BT_U16 BluetoothHCIParkModeBeaconInterval;
typedef _RETRO_BT_U8 BluetoothHCIQoSFlags;
typedef SInt8 BluetoothHCIRSSIValue;
typedef _RETRO_BT_U8 BluetoothHCIReadStoredLinkKeysFlag;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef _RETRO_BT_U32 BluetoothHCIReceiveBandwidth;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
typedef struct OpaqueBluetoothHCIRequestID *BluetoothHCIRequestID;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
typedef _RETRO_BT_U32 BluetoothHCIRequestID;
#endif
typedef _RETRO_BT_U8 BluetoothHCIResponseCount;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef _RETRO_BT_U8 BluetoothHCIRetransmissionEffort;
#endif
typedef _RETRO_BT_U8 BluetoothHCIRole;
typedef _RETRO_BT_U8 BluetoothHCISCODataByteCount;
typedef _RETRO_BT_U8 BluetoothHCISimplePairingMode;
typedef _RETRO_BT_U16 BluetoothHCISniffAttemptCount;
typedef _RETRO_BT_U16 BluetoothHCISniffTimeout;
typedef _RETRO_BT_U8 BluetoothHCIStatus;
typedef _RETRO_BT_U8 BluetoothHCISupportedIAC;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef _RETRO_BT_U32 BluetoothHCITransmitBandwidth;
#endif
typedef SInt8 BluetoothHCITransmitPowerLevel;
typedef _RETRO_BT_U8 BluetoothHCITransmitPowerLevelType;
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
typedef struct OpaqueBluetoothHCITransportCommandID *BluetoothHCITransportCommandID;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
typedef _RETRO_BT_U32 BluetoothHCITransportCommandID;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
typedef struct OpaqueBluetoothHCITransportID *BluetoothHCITransportID;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
typedef _RETRO_BT_U32 BluetoothHCITransportID;
#endif
typedef _RETRO_BT_U32 BluetoothHCIVendorCommandSelector;
typedef _RETRO_BT_U16 BluetoothHCIVoiceSetting;
typedef _RETRO_BT_U8 BluetoothIOCapability;
typedef _RETRO_BT_U8 BluetoothKeyFlag;
typedef _RETRO_BT_U8 BluetoothKeyType;
typedef _RETRO_BT_U8 BluetoothKeypressNotificationType;
typedef _RETRO_BT_U16 BluetoothL2CAPByteCount;
typedef _RETRO_BT_U16 BluetoothL2CAPChannelID;
typedef _RETRO_BT_U16 BluetoothL2CAPCommandByteCount;
typedef _RETRO_BT_U8 BluetoothL2CAPCommandID;
typedef _RETRO_BT_U16 BluetoothL2CAPFlushTimeout;
typedef _RETRO_BT_U16 BluetoothL2CAPLinkTimeout;
typedef _RETRO_BT_U16 BluetoothL2CAPMTU;
typedef _RETRO_BT_U16 BluetoothL2CAPPSM;
typedef _RETRO_BT_U32 BluetoothLAP;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef _RETRO_BT_U8 BluetoothLMPHandle;
#endif
typedef _RETRO_BT_U16 BluetoothLMPSubversion;
typedef _RETRO_BT_U8 BluetoothLMPVersion;
typedef _RETRO_BT_U8 BluetoothLinkType;
typedef _RETRO_BT_U16 BluetoothManufacturerName;
typedef _RETRO_BT_U8 BluetoothMaxSlots;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
typedef _RETRO_BT_U32 BluetoothNumericValue;
#endif
typedef _RETRO_BT_U8 BluetoothOOBDataPresence;
typedef _RETRO_BT_U8 BluetoothPINType;
typedef _RETRO_BT_U16 BluetoothPacketType;
typedef _RETRO_BT_U8 BluetoothPageScanMode;
typedef _RETRO_BT_U8 BluetoothPageScanPeriodMode;
typedef _RETRO_BT_U8 BluetoothPageScanRepetitionMode;
typedef _RETRO_BT_U32 BluetoothPasskey;
typedef _RETRO_BT_U8 BluetoothRFCOMMChannelID;
typedef _RETRO_BT_U16 BluetoothRFCOMMMTU;
typedef _RETRO_BT_U8 BluetoothReasonCode;
typedef _RETRO_BT_U8 BluetoothRole;
typedef _RETRO_BT_U8 BluetoothSDPDataElementSizeDescriptor;
typedef _RETRO_BT_U8 BluetoothSDPDataElementTypeDescriptor;
typedef _RETRO_BT_U16 BluetoothSDPErrorCode;
typedef _RETRO_BT_U8 BluetoothSDPPDUID;
typedef _RETRO_BT_U16 BluetoothSDPServiceAttributeID;
typedef _RETRO_BT_U32 BluetoothSDPServiceRecordHandle;
typedef _RETRO_BT_U16 BluetoothSDPTransactionID;
typedef _RETRO_BT_U16 BluetoothSDPUUID16;
typedef _RETRO_BT_U32 BluetoothSDPUUID32;
typedef _RETRO_BT_U32 BluetoothServiceClassMajor;
typedef _RETRO_BT_U8 BluetoothSimplePairingDebugMode;
typedef SInt8 TransmissionPower;
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
typedef BluetoothHCIOperationID BluetoothHCIDataID;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
typedef _RETRO_BT_U32 BluetoothHCIDataID;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
typedef BluetoothHCIOperationID BluetoothHCIEventID;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
typedef _RETRO_BT_U32 BluetoothHCIEventID;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
typedef BluetoothHCIOperationID BluetoothHCISignalID;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
typedef _RETRO_BT_U32 BluetoothHCISignalID;
#endif
typedef BluetoothL2CAPChannelID BluetoothL2CAPGroupID;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The values of BluetoothAMPCommandRejectReason. */
enum BluetoothAMPCommandRejectReason {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothAMPManagerCommandRejectReasonCommandNotRecognized = 0,
#endif
};
typedef enum BluetoothAMPCommandRejectReason BluetoothAMPCommandRejectReason;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The values of BluetoothAMPCreatePhysicalLinkResponseStatus. */
enum BluetoothAMPCreatePhysicalLinkResponseStatus {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothAMPManagerCreatePhysicalLinkResponseSuccess = 0,
	kBluetoothAMPManagerCreatePhysicalLinkResponseInvalidControllerID = 1,
	kBluetoothAMPManagerCreatePhysicalLinkResponseUnableToStartLinkCreation = 2,
	kBluetoothAMPManagerCreatePhysicalLinkResponseCollisionOccurred = 3,
	kBluetoothAMPManagerCreatePhysicalLinkResponseAMPDisconnectedPhysicalLinkRequestReceived = 4,
	kBluetoothAMPManagerCreatePhysicalLinkResponsePhysicalLinkAlreadyExists = 5,
	kBluetoothAMPManagerCreatePhysicalLinkResponseSecurityViolation = 6,
#endif
};
typedef enum BluetoothAMPCreatePhysicalLinkResponseStatus BluetoothAMPCreatePhysicalLinkResponseStatus;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The values of BluetoothAMPDisconnectPhysicalLinkResponseStatus. */
enum BluetoothAMPDisconnectPhysicalLinkResponseStatus {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothAMPManagerDisconnectPhysicalLinkResponseSuccess = 0,
	kBluetoothAMPManagerDisconnectPhysicalLinkResponseInvalidControllerID = 1,
	kBluetoothAMPManagerDisconnectPhysicalLinkResponseNoPhysicalLink = 2,
#endif
};
typedef enum BluetoothAMPDisconnectPhysicalLinkResponseStatus BluetoothAMPDisconnectPhysicalLinkResponseStatus;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The values of BluetoothAMPDiscoverResponseControllerStatus. */
enum BluetoothAMPDiscoverResponseControllerStatus {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothAMPManagerDiscoverResponseControllerStatusPoweredDown = 0,
	kBluetoothAMPManagerDiscoverResponseControllerStatusBluetoothOnly = 1,
	kBluetoothAMPManagerDiscoverResponseControllerStatusNoCapacity = 2,
	kBluetoothAMPManagerDiscoverResponseControllerStatusLowCapacity = 3,
	kBluetoothAMPManagerDiscoverResponseControllerStatusMediumCapacity = 4,
	kBluetoothAMPManagerDiscoverResponseControllerStatusHighCapacity = 5,
	kBluetoothAMPManagerDiscoverResponseControllerStatusFullCapacity = 6,
#endif
};
typedef enum BluetoothAMPDiscoverResponseControllerStatus BluetoothAMPDiscoverResponseControllerStatus;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The values of BluetoothAMPGetAssocResponseStatus. */
enum BluetoothAMPGetAssocResponseStatus {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothAMPManagerGetAssocResponseSuccess = 0,
	kBluetoothAMPManagerGetAssocResponseInvalidControllerID = 1,
#endif
};
typedef enum BluetoothAMPGetAssocResponseStatus BluetoothAMPGetAssocResponseStatus;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The values of BluetoothAMPGetInfoResponseStatus. */
enum BluetoothAMPGetInfoResponseStatus {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothAMPManagerGetInfoResponseSuccess = 0,
	kBluetoothAMPManagerGetInfoResponseInvalidControllerID = 1,
#endif
};
typedef enum BluetoothAMPGetInfoResponseStatus BluetoothAMPGetInfoResponseStatus;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The values of BluetoothAMPManagerCode. */
enum BluetoothAMPManagerCode {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothAMPManagerCodeReserved = 0,
	kBluetoothAMPManagerCodeAMPCommandReject = 1,
	kBluetoothAMPManagerCodeAMPDiscoverRequest = 2,
	kBluetoothAMPManagerCodeAMPDiscoverResponse = 3,
	kBluetoothAMPManagerCodeAMPChangeNotify = 4,
	kBluetoothAMPManagerCodeAMPChangeResponse = 5,
	kBluetoothAMPManagerCodeAMPGetInfoRequest = 6,
	kBluetoothAMPManagerCodeAMPGetInfoResponse = 7,
	kBluetoothAMPManagerCodeAMPGetAssocRequest = 8,
	kBluetoothAMPManagerCodeAMPGetAssocResponse = 9,
	kBluetoothAMPManagerCodeAMPCreatePhysicalLinkRequest = 0xA,
	kBluetoothAMPManagerCodeAMPCreatePhysicalLinkResponse = 0xB,
	kBluetoothAMPManagerCodeAMPDisconnectPhysicalLinkRequest = 0xC,
	kBluetoothAMPManagerCodeAMPDisconnectPhysicalLinkResponse = 0xD,
#endif
};
typedef enum BluetoothAMPManagerCode BluetoothAMPManagerCode;
#endif

/* The values of BluetoothHCIPowerState. */
enum BluetoothHCIPowerState {
	kBluetoothHCIPowerStateOFF = 0,
	kBluetoothHCIPowerStateON = 1,
	kBluetoothHCIPowerStateUnintialized = 0xFF,
};
typedef enum BluetoothHCIPowerState BluetoothHCIPowerState;

/* The values of BluetoothL2CAPCommandCode. */
enum BluetoothL2CAPCommandCode {
	kBluetoothL2CAPCommandCodeReserved = 0,
	kBluetoothL2CAPCommandCodeCommandReject = 1,
	kBluetoothL2CAPCommandCodeConnectionRequest = 2,
	kBluetoothL2CAPCommandCodeConnectionResponse = 3,
	kBluetoothL2CAPCommandCodeConfigureRequest = 4,
	kBluetoothL2CAPCommandCodeConfigureResponse = 5,
	kBluetoothL2CAPCommandCodeDisconnectionRequest = 6,
	kBluetoothL2CAPCommandCodeDisconnectionResponse = 7,
	kBluetoothL2CAPCommandCodeEchoRequest = 8,
	kBluetoothL2CAPCommandCodeEchoResponse = 9,
	kBluetoothL2CAPCommandCodeInformationRequest = 0xA,
	kBluetoothL2CAPCommandCodeInformationResponse = 0xB,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothL2CAPCommandCodeCreateChannelRequest = 0xC,
	kBluetoothL2CAPCommandCodeCreateChannelResponse = 0xD,
	kBluetoothL2CAPCommandCodeMoveChannelRequest = 0xE,
	kBluetoothL2CAPCommandCodeMoveChannelResponse = 0xF,
	kBluetoothL2CAPCommandCodeMoveChannelConfirmation = 0x10,
	kBluetoothL2CAPCommandCodeMoveChannelConfirmationResponse = 0x11,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothL2CAPCommandCodeConnectionParameterUpdateRequest = 0x12,
	kBluetoothL2CAPCommandCodeConnectionParameterUpdateResponse = 0x13,
#endif
};
typedef enum BluetoothL2CAPCommandCode BluetoothL2CAPCommandCode;

/* The values of BluetoothL2CAPCommandRejectReason. */
enum BluetoothL2CAPCommandRejectReason {
	kBluetoothL2CAPCommandRejectReasonCommandNotUnderstood = 0,
	kBluetoothL2CAPCommandRejectReasonSignallingMTUExceeded = 1,
	kBluetoothL2CAPCommandRejectReasonInvalidCIDInRequest = 2,
};
typedef enum BluetoothL2CAPCommandRejectReason BluetoothL2CAPCommandRejectReason;

/* The values of BluetoothL2CAPConfigurationOption. */
enum BluetoothL2CAPConfigurationOption {
	kBluetoothL2CAPConfigurationOptionMTU = 1,
	kBluetoothL2CAPConfigurationOptionFlushTimeout = 2,
	kBluetoothL2CAPConfigurationOptionFlushTimeoutLength = 2,
	kBluetoothL2CAPConfigurationOptionMTULength = 2,
	kBluetoothL2CAPConfigurationOptionQoS = 3,
	kBluetoothL2CAPConfigurationOptionRetransmissionAndFlowControl = 4,
	kBluetoothL2CAPConfigurationOptionRetransmissionAndFlowControlLength = 9,
	kBluetoothL2CAPConfigurationOptionQoSLength = 0x16,
};
typedef enum BluetoothL2CAPConfigurationOption BluetoothL2CAPConfigurationOption;

/* The values of BluetoothL2CAPConfigurationResult. */
enum BluetoothL2CAPConfigurationResult {
	kBluetoothL2CAPConfigurationResultSuccess = 0,
	kBluetoothL2CAPConfigurationResultUnacceptableParams = 1,
	kBluetoothL2CAPConfigurationResultRejected = 2,
	kBluetoothL2CAPConfigurationResultUnknownOptions = 3,
};
typedef enum BluetoothL2CAPConfigurationResult BluetoothL2CAPConfigurationResult;

/* The values of BluetoothL2CAPConfigurationRetransmissionAndFlowControlFlags. */
enum BluetoothL2CAPConfigurationRetransmissionAndFlowControlFlags {
	kBluetoothL2CAPConfigurationBasicL2CAPModeFlag = 0,
	kBluetoothL2CAPConfigurationRetransmissionModeFlag = 1,
	kBluetoothL2CAPConfigurationFlowControlModeFlag = 2,
};
typedef enum BluetoothL2CAPConfigurationRetransmissionAndFlowControlFlags BluetoothL2CAPConfigurationRetransmissionAndFlowControlFlags;

/* The values of BluetoothL2CAPConnectionResult. */
enum BluetoothL2CAPConnectionResult {
	kBluetoothL2CAPConnectionResultSuccessful = 0,
	kBluetoothL2CAPConnectionResultPending = 1,
	kBluetoothL2CAPConnectionResultRefusedPSMNotSupported = 2,
	kBluetoothL2CAPConnectionResultRefusedSecurityBlock = 3,
	kBluetoothL2CAPConnectionResultRefusedNoResources = 4,
};
typedef enum BluetoothL2CAPConnectionResult BluetoothL2CAPConnectionResult;

/* The values of BluetoothL2CAPConnectionStatus. */
enum BluetoothL2CAPConnectionStatus {
	kBluetoothL2CAPConnectionStatusNoInfoAvailable = 0,
	kBluetoothL2CAPConnectionStatusAuthenticationPending = 1,
	kBluetoothL2CAPConnectionStatusAuthorizationPending = 2,
};
typedef enum BluetoothL2CAPConnectionStatus BluetoothL2CAPConnectionStatus;

/* The values of BluetoothL2CAPInformationExtendedFeaturesMask. */
enum BluetoothL2CAPInformationExtendedFeaturesMask {
	kBluetoothL2CAPInformationNoExtendedFeatures = 0,
	kBluetoothL2CAPInformationFlowControlMode = 1,
	kBluetoothL2CAPInformationRetransmissionMode = 2,
	kBluetoothL2CAPInformationBidirectionalQoS = 4,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothL2CAPInformationEnhancedRetransmissionMode = 8,
	kBluetoothL2CAPInformationStreamingMode = 0x10,
	kBluetoothL2CAPInformationFCSOption = 0x20,
	kBluetoothL2CAPInformationExtendedFlowSpecification = 0x40,
	kBluetoothL2CAPInformationFixedChannels = 0x80,
	kBluetoothL2CAPInformationExtendedWindowSize = 0x100,
	kBluetoothL2CAPUnicastConnectionlessDataReception = 0x200,
#endif
};
typedef enum BluetoothL2CAPInformationExtendedFeaturesMask BluetoothL2CAPInformationExtendedFeaturesMask;

/* The values of BluetoothL2CAPInformationResult. */
enum BluetoothL2CAPInformationResult {
	kBluetoothL2CAPInformationResultSuccess = 0,
	kBluetoothL2CAPInformationResultNotSupported = 1,
};
typedef enum BluetoothL2CAPInformationResult BluetoothL2CAPInformationResult;

/* The values of BluetoothL2CAPInformationType. */
enum BluetoothL2CAPInformationType {
	kBluetoothL2CAPInformationTypeConnectionlessMTU = 1,
	kBluetoothL2CAPInformationTypeExtendedFeatures = 2,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothL2CAPInformationTypeFixedChannelsSupported = 3,
#endif
};
typedef enum BluetoothL2CAPInformationType BluetoothL2CAPInformationType;

/* The values of BluetoothL2CAPQoSType. */
enum BluetoothL2CAPQoSType {
	kBluetoothL2CAPQoSTypeNoTraffic = 0,
	kBluetoothL2CAPQoSTypeBestEffort = 1,
	kBluetoothL2CAPQoSTypeGuaranteed = 2,
};
typedef enum BluetoothL2CAPQoSType BluetoothL2CAPQoSType;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The values of BluetoothLESecurityManagerCommandCode. */
enum BluetoothLESecurityManagerCommandCode {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothLESecurityManagerCommandCodeReserved = 0,
	kBluetoothLESecurityManagerCommandCodePairingRequest = 1,
	kBluetoothLESecurityManagerCommandCodePairingResponse = 2,
	kBluetoothLESecurityManagerCommandCodePairingConfirm = 3,
	kBluetoothLESecurityManagerCommandCodePairingRandom = 4,
	kBluetoothLESecurityManagerCommandCodePairingFailed = 5,
	kBluetoothLESecurityManagerCommandCodeEncryptionInfo = 6,
	kBluetoothLESecurityManagerCommandCodeMasterIdentification = 7,
	kBluetoothLESecurityManagerCommandCodeIdentityInfo = 8,
	kBluetoothLESecurityManagerCommandCodeIdentityAddressInfo = 9,
	kBluetoothLESecurityManagerCommandCodeSigningInfo = 0xA,
	kBluetoothLESecurityManagerCommandCodeSecurityRequest = 0xB,
	kBluetoothLESecurityManagerCommandCodeReservedStart = 0xC,
	kBluetoothLESecurityManagerCommandCodeReservedEnd = 0xFF,
#endif
};
typedef enum BluetoothLESecurityManagerCommandCode BluetoothLESecurityManagerCommandCode;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The values of BluetoothLESecurityManagerIOCapability. */
enum BluetoothLESecurityManagerIOCapability {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothLESecurityManagerIOCapabilityDisplayOnly = 0,
	kBluetoothLESecurityManagerIOCapabilityDisplayYesNo = 1,
	kBluetoothLESecurityManagerIOCapabilityKeyboardOnly = 2,
	kBluetoothLESecurityManagerIOCapabilityNoInputNoOutput = 3,
	kBluetoothLESecurityManagerIOCapabilityKeyboardDisplay = 4,
	kBluetoothLESecurityManagerIOCapabilityReservedStart = 5,
	kBluetoothLESecurityManagerIOCapabilityReservedEnd = 0xFF,
#endif
};
typedef enum BluetoothLESecurityManagerIOCapability BluetoothLESecurityManagerIOCapability;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The values of BluetoothLESecurityManagerOOBData. */
enum BluetoothLESecurityManagerOOBData {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothLESecurityManagerOOBDataReservedStart = 2,
	kBluetoothLESecurityManagerOOBDataReservedEnd = 0xFF,
#endif
};
typedef enum BluetoothLESecurityManagerOOBData BluetoothLESecurityManagerOOBData;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The values of BluetoothLESecurityManagerPairingFailedReasonCode. */
enum BluetoothLESecurityManagerPairingFailedReasonCode {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothLESecurityManagerReasonCodeReserved = 0,
	kBluetoothLESecurityManagerReasonCodePasskeyEntryFailed = 1,
	kBluetoothLESecurityManagerReasonCodeOOBNotAvailbale = 2,
	kBluetoothLESecurityManagerReasonCodeAuthenticationRequirements = 3,
	kBluetoothLESecurityManagerReasonCodeConfirmValueFailed = 4,
	kBluetoothLESecurityManagerReasonCodePairingNotSupported = 5,
	kBluetoothLESecurityManagerReasonCodeEncryptionKeySize = 6,
	kBluetoothLESecurityManagerReasonCodeCommandNotSupported = 7,
	kBluetoothLESecurityManagerReasonCodeUnspecifiedReason = 8,
	kBluetoothLESecurityManagerReasonCodeRepeatedAttempts = 9,
	kBluetoothLESecurityManagerReasonCodeInvalidParameters = 0xA,
	kBluetoothLESecurityManagerReasonCodeReservedStart = 0xB,
	kBluetoothLESecurityManagerReasonCodeReservedEnd = 0xFF,
#endif
};
typedef enum BluetoothLESecurityManagerPairingFailedReasonCode BluetoothLESecurityManagerPairingFailedReasonCode;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The values of BluetoothLESecurityManagerUserInputCapability. */
enum BluetoothLESecurityManagerUserInputCapability {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothLESecurityManagerUserInputCapabilityNoInput = 1,
	kBluetoothLESecurityManagerUserInputCapabilityYesNo = 2,
	kBluetoothLESecurityManagerUserInputCapabilityKeyboard = 3,
#endif
};
typedef enum BluetoothLESecurityManagerUserInputCapability BluetoothLESecurityManagerUserInputCapability;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The values of BluetoothLESecurityManagerUserOutputCapability. */
enum BluetoothLESecurityManagerUserOutputCapability {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothLESecurityManagerUserOutputCapabilityNoOutput = 1,
	kBluetoothLESecurityManagerUserOutputCapabilityNumericOutput = 2,
#endif
};
typedef enum BluetoothLESecurityManagerUserOutputCapability BluetoothLESecurityManagerUserOutputCapability;
#endif

/* The values of BluetoothRFCOMMLineStatus. */
enum BluetoothRFCOMMLineStatus {
	BluetoothRFCOMMLineStatusNoError = 0,
	BluetoothRFCOMMLineStatusOverrunError = 1,
	BluetoothRFCOMMLineStatusParityError = 2,
	BluetoothRFCOMMLineStatusFramingError = 3,
};
typedef enum BluetoothRFCOMMLineStatus BluetoothRFCOMMLineStatus;

/* The values of BluetoothRFCOMMParityType. */
enum BluetoothRFCOMMParityType {
	kBluetoothRFCOMMParityTypeNoParity = 0,
	kBluetoothRFCOMMParityTypeOddParity = 1,
	kBluetoothRFCOMMParityTypeEvenParity = 2,
	kBluetoothRFCOMMParityTypeMaxParity = 3,
};
typedef enum BluetoothRFCOMMParityType BluetoothRFCOMMParityType;

/* The connection handle values. */
enum {
	kBluetoothConnectionHandleNone = 0xFFFF,
};

/* The link types. */
enum {
	kBluetoothSCOConnection = 0,
	kBluetoothACLConnection = 1,
	kBluetoothESCOConnection = 2,
	kBluetoothLinkTypeNone = 0xFF,
};

/* The roles of a device in a connection. */
enum {
	kBluetoothRoleBecomeMaster = 0,
	kBluetoothRoleRemainSlave = 1,
};

/* The role switch settings. */
enum {
	kBluetoothDontAllowRoleSwitch = 0,
	kBluetoothAllowRoleSwitch = 1,
};

/* The link key flags. */
enum {
	kBluetoothKeyFlagSemiPermanent = 0,
	kBluetoothKeyFlagTemporary = 1,
};

/* The link key types. */
enum {
	kBluetoothKeyTypeCombination = 0,
	kBluetoothKeyTypeLocalUnit = 1,
	kBluetoothKeyTypeRemoteUnit = 2,
	kBluetoothKeyTypeDebugCombination = 3,
	kBluetoothKeyTypeUnauthenticatedCombination = 4,
	kBluetoothKeyTypeAuthenticatedCombination = 5,
	kBluetoothKeyTypeChangedCombination = 6,
};

/* The ACL packet types. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothPacketTypeReserved1 = 1,
	kBluetoothPacketType2DH1Omit = 2,
	kBluetoothPacketType3DH1Omit = 4,
#endif
	kBluetoothPacketTypeDM1 = 8,
	kBluetoothPacketTypeDH1 = 0x10,
	kBluetoothPacketTypeHV1 = 0x20,
	kBluetoothPacketTypeHV2 = 0x40,
	kBluetoothPacketTypeHV3 = 0x80,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothPacketType2DH3Omit = 0x100,
#endif
	kBluetoothPacketTypeDV = 0x100,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothPacketType3DH3Omit = 0x200,
#endif
	kBluetoothPacketTypeAUX = 0x200,
	kBluetoothPacketTypeDM3 = 0x400,
	kBluetoothPacketTypeDH3 = 0x800,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothPacketType2DH5Omit = 0x1000,
	kBluetoothPacketType3DM5Omit = 0x2000,
#endif
	kBluetoothPacketTypeDM5 = 0x4000,
	kBluetoothPacketTypeDH5 = 0x8000,
	kBluetoothPacketTypeEnd = 0x8001,
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The synchronous connection packet types. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothSynchronousConnectionPacketTypeNone = 0,
	kBluetoothSynchronousConnectionPacketTypeHV1 = 1,
	kBluetoothSynchronousConnectionPacketTypeHV2 = 2,
	kBluetoothSynchronousConnectionPacketTypeHV3 = 4,
	kBluetoothSynchronousConnectionPacketTypeEV3 = 8,
	kBluetoothSynchronousConnectionPacketTypeEV4 = 0x10,
	kBluetoothSynchronousConnectionPacketTypeEV5 = 0x20,
	kBluetoothSynchronousConnectionPacketType2EV3Omit = 0x40,
	kBluetoothSynchronousConnectionPacketType3EV3Omit = 0x80,
	kBluetoothSynchronousConnectionPacketType2EV5Omit = 0x100,
	kBluetoothSynchronousConnectionPacketType3EV5Omit = 0x200,
	kBluetoothSynchronousConnectionPacketTypeFutureUse = 0xFC00,
	kBluetoothSynchronousConnectionPacketTypeAll = 0xFFFF,
	kBluetoothSynchronousConnectionPacketTypeEnd = 0x10000,
#endif
};
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The voice setting fields. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothVoiceSettingAirCodingFormatCVSD = 0,
	kBluetoothVoiceSettingInputCodingLinearInputCoding = 0,
	kBluetoothVoiceSettingInputDataFormat1sComplement = 0,
	kBluetoothVoiceSettingInputSampleSize8Bit = 0,
	kBluetoothVoiceSettingAirCodingFormatULaw = 1,
	kBluetoothVoiceSettingAirCodingFormatALaw = 2,
	kBluetoothVoiceSettingAirCodingFormatMask = 3,
	kBluetoothVoiceSettingAirCodingFormatTransparentData = 3,
	kBluetoothVoiceSettingPCMBitPositionMask = 0x1C,
	kBluetoothVoiceSettingInputSampleSize16Bit = 0x20,
	kBluetoothVoiceSettingInputSampleSizeMask = 0x20,
	kBluetoothVoiceSettingInputDataFormat2sComplement = 0x40,
	kBluetoothVoiceSettingInputDataFormatSignMagnitude = 0x80,
	kBluetoothVoiceSettingInputDataFormatMask = 0xC0,
	kBluetoothVoiceSettingInputDataFormatUnsigned = 0xC0,
	kBluetoothVoiceSettingInputCodingULawInputCoding = 0x100,
	kBluetoothVoiceSettingInputCodingALawInputCoding = 0x200,
	kBluetoothVoiceSettingInputCodingMask = 0x300,
#endif
};
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The air modes of a synchronous connection. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothAirModeULawLog = 0,
	kBluetoothAirModeALawLog = 1,
	kBluetoothAirModeCVSD = 2,
	kBluetoothAirModeTransparentData = 3,
#endif
};
#endif

/* The LMP feature bits. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
	kBluetoothFeature5SlotEnhancedDataRateACLPackets = 0x40,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothFeature5SlotEnhancedDataRateACLPackets = 1,
#endif
	kBluetoothFeatureCVSD = 1,
	kBluetoothFeatureEV4Packets = 1,
	kBluetoothFeatureExtendedInquiryResponse = 1,
	kBluetoothFeatureLinkSupervisionTimeoutChangedEvent = 1,
	kBluetoothFeatureParkMode = 1,
	kBluetoothFeatureScatterMode = 1,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothFeatureSimpleSecurePairingHostMode = 1,
#endif
	kBluetoothFeatureThreeSlotPackets = 1,
	kBluetoothFeatureEV5Packets = 2,
	kBluetoothFeatureEnhancedDataRateACL2MbpsMode = 2,
	kBluetoothFeatureFiveSlotPackets = 2,
	kBluetoothFeatureInquiryTransmissionPowerLevel = 2,
	kBluetoothFeaturePagingScheme = 2,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothFeaturePowerControlRequests = 2,
#endif
	kBluetoothFeatureRSSI = 2,
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
	kBluetoothFeatureReserved1 = 2,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothFeatureSniffSubrating = 2,
#endif
	kBluetoothFeatureAbsenceMasks = 4,
	kBluetoothFeatureChannelQuality = 4,
	kBluetoothFeatureEncryption = 4,
	kBluetoothFeatureEnhancedDataRateACL3MbpsMode = 4,
	kBluetoothFeaturePauseEncryption = 4,
	kBluetoothFeaturePowerControl = 4,
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
	kBluetoothFeatureReserved2 = 4,
#endif
	kBluetoothFeatureAFHCapableMaster = 8,
	kBluetoothFeatureAFHCapableSlave = 8,
	kBluetoothFeatureEnhancedInquiryScan = 8,
	kBluetoothFeatureSCOLink = 8,
	kBluetoothFeatureSecureSimplePairing = 8,
	kBluetoothFeatureSlotOffset = 8,
	kBluetoothFeatureTransparentSCOData = 8,
	kBluetoothFeatureAFHClassificationMaster = 0x10,
	kBluetoothFeatureAFHClassificationSlave = 0x10,
	kBluetoothFeatureEncapsulatedPDU = 0x10,
	kBluetoothFeatureFlowControlLagBit0 = 0x10,
	kBluetoothFeatureHV2Packets = 0x10,
	kBluetoothFeatureInterlacedInquiryScan = 0x10,
	kBluetoothFeatureTimingAccuracy = 0x10,
	kBluetoothFeatureAliasAuhentication = 0x20,
	kBluetoothFeatureEnhancedDataRateeSCO2MbpsMode = 0x20,
	kBluetoothFeatureErroneousDataReporting = 0x20,
	kBluetoothFeatureFlowControlLagBit1 = 0x20,
	kBluetoothFeatureHV3Packets = 0x20,
	kBluetoothFeatureInterlacedPageScan = 0x20,
	kBluetoothFeatureSwitchRoles = 0x20,
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
	kBluetoothFeatureAnonymityMode = 0x40,
#endif
	kBluetoothFeatureEnhancedDataRateeSCO3MbpsMode = 0x40,
	kBluetoothFeatureFlowControlLagBit2 = 0x40,
	kBluetoothFeatureHoldMode = 0x40,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothFeatureLESupportedController = 0x40,
#endif
	kBluetoothFeatureNonFlushablePacketBoundaryFlag = 0x40,
	kBluetoothFeatureRSSIWithInquiryResult = 0x40,
	kBluetoothFeatureULawLog = 0x40,
	kBluetoothFeature3SlotEnhancedDataRateACLPackets = 0x80,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothFeature3SlotEnhancedDataRateeSCOPackets = 0x80,
#endif
	kBluetoothFeatureALawLog = 0x80,
	kBluetoothFeatureBroadcastEncryption = 0x80,
	kBluetoothFeatureExtendedFeatures = 0x80,
	kBluetoothFeatureExtendedSCOLink = 0x80,
	kBluetoothFeatureSniffMode = 0x80,
};

/* The inquiry access codes. */
enum {
	kBluetoothGeneralInquiryAccessCodeIndex = 0,
	kBluetoothLimitedInquiryAccessCodeIndex = 1,
	kBluetoothLimitedInquiryAccessCodeLAPValue = 0x9E8B00,
	kBluetoothLimitedInquiryAccessCodeEnd = 0x9E8B01,
	kBluetoothGeneralInquiryAccessCodeLAPValue = 0x9E8B33,
};

/* The page scan modes. */
enum {
	kBluetoothPageScanModeMandatory = 0,
	kBluetoothPageScanPeriodModeP0 = 0,
	kBluetoothPageScanRepetitionModeR0 = 0,
	kMandatoryPageScanMode = 0,
	kP0Mode = 0,
	kBluetoothPageScanModeOptional1 = 1,
	kBluetoothPageScanPeriodModeP1 = 1,
	kBluetoothPageScanRepetitionModeR1 = 1,
	kOptionalPageScanMode1 = 1,
	kP1Mode = 1,
	kBluetoothPageScanModeOptional2 = 2,
	kBluetoothPageScanPeriodModeP2 = 2,
	kBluetoothPageScanRepetitionModeR2 = 2,
	kOptionalPageScanMode2 = 2,
	kP2Mode = 2,
	kBluetoothPageScanModeOptional3 = 3,
	kOptionalPageScanMode3 = 3,
};

/* The device name limits. */
enum {
	kBluetoothDeviceNameMaxLength = 0xF8,
};

/* The encryption settings of a link. */
enum {
	kBluetoothEncryptionEnableOff = 0,
	kBluetoothEncryptionEnableOn = 1,
};

/* The input and output capabilities of a device. */
enum {
	kBluetoothCapabilityTypeDisplayOnly = 0,
	kBluetoothCapabilityTypeDisplayYesNo = 1,
	kBluetoothCapabilityTypeKeyboardOnly = 2,
	kBluetoothCapabilityTypeNoInputNoOutput = 3,
};

/* The authentication requirements. */
enum {
	kBluetoothAuthenticationRequirementsMITMProtectionNotRequired = 0,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothAuthenticationRequirementsMITMProtectionNotRequiredNoBonding = 0,
#endif
	kBluetoothAuthenticationRequirementsMITMProtectionRequired = 1,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothAuthenticationRequirementsMITMProtectionRequiredNoBonding = 1,
	kBluetoothAuthenticationRequirementsMITMProtectionNotRequiredDedicatedBonding = 2,
	kBluetoothAuthenticationRequirementsMITMProtectionRequiredDedicatedBonding = 3,
	kBluetoothAuthenticationRequirementsMITMProtectionNotRequiredGeneralBonding = 4,
	kBluetoothAuthenticationRequirementsMITMProtectionRequiredGeneralBonding = 5,
#endif
};

/* The out-of-band data settings. */
enum {
	kBluetoothOOBAuthenticationDataNotPresent = 0,
	kBluetoothOOBAuthenticationDataFromRemoteDevicePresent = 1,
};

/* The keypress notification types. */
enum {
	kBluetoothKeypressNotificationTypePasskeyEntryStarted = 0,
	kBluetoothKeypressNotificationTypePasskeyDigitEntered = 1,
	kBluetoothKeypressNotificationTypePasskeyDigitErased = 2,
	kBluetoothKeypressNotificationTypePasskeyCleared = 3,
	kBluetoothKeypressNotificationTypePasskeyEntryCompleted = 4,
};

/* The transport types of a host controller. */
enum {
	kBluetoothTransportTypeUSB = 1,
	kBluetoothTransportTypePCCard = 2,
	kBluetoothTransportTypePCICard = 3,
};

/* The ACL logical channels. */
enum {
	kBluetoothACLLogicalChannelReserved = 0,
	kBluetoothACLLogicalChannelL2CAPContinue = 1,
	kBluetoothACLLogicalChannelL2CAPStart = 2,
	kBluetoothACLLogicalChannelLMP = 3,
};

/* The L2CAP test commands. */
enum {
	kBluetoothL2CAPTCICommandReserved = 0,
	kBluetoothL2CAPTCICommandL2CA_ConnectReq = 1,
	kBluetoothL2CAPTCICommandL2CA_DisconnectReq = 2,
	kBluetoothL2CAPTCICommandL2CA_ConfigReq = 3,
	kBluetoothL2CAPTCICommandL2CA_DisableCLT = 4,
	kBluetoothL2CAPTCICommandL2CA_EnableCLT = 5,
	kBluetoothL2CAPTCICommandL2CA_GroupCreate = 6,
	kBluetoothL2CAPTCICommandL2CA_GroupClose = 7,
	kBluetoothL2CAPTCICommandL2CA_GroupAddMember = 8,
	kBluetoothL2CAPTCICommandL2CA_GroupRemoveMember = 9,
	kBluetoothL2CAPTCICommandL2CA_GroupMembership = 0xA,
	kBluetoothL2CAPTCICommandL2CA_WriteData = 0xB,
	kBluetoothL2CAPTCICommandL2CA_ReadData = 0xC,
	kBluetoothL2CAPTCICommandL2CA_Ping = 0xD,
	kBluetoothL2CAPTCICommandL2CA_GetInfo = 0xE,
	kBluetoothL2CAPTCICommandL2CA_Reserved1 = 0xF,
	kBluetoothL2CAPTCICommandL2CA_Reserved2 = 0x10,
	kBluetoothL2CAPTCICommandL2CA_ConnectResp = 0x11,
	kBluetoothL2CAPTCICommandL2CA_DisconnectResp = 0x12,
	kBluetoothL2CAPTCICommandL2CA_ConfigResp = 0x13,
};

/* The L2CAP test events. */
enum {
	kBluetoothL2CAPTCIEventIDReserved = 0,
	kBluetoothL2CAPTCIEventIDL2CA_ConnectInd = 1,
	kBluetoothL2CAPTCIEventIDL2CA_ConfigInd = 2,
	kBluetoothL2CAPTCIEventIDL2CA_DisconnectInd = 3,
	kBluetoothL2CAPTCIEventIDL2CA_QoSViolationInd = 4,
	kBluetoothL2CAPTCIEventIDL2CA_TimeOutInd = 5,
};

/* The L2CAP channel identifiers. */
enum {
	kBluetoothL2CAPChannelNull = 0,
	kBluetoothL2CAPChannelSignalling = 1,
	kBluetoothL2CAPChannelConnectionLessData = 2,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothL2CAPChannelAMPManagerProtocol = 3,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothL2CAPChannelAttributeProtocol = 4,
	kBluetoothL2CAPChannelLESignalling = 5,
	kBluetoothL2CAPChannelSecurityManager = 6,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
	kBluetoothL2CAPChannelReservedStart = 3,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060 && MAC_OS_X_VERSION_MAX_ALLOWED < 1070
	kBluetoothL2CAPChannelReservedStart = 4,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothL2CAPChannelReservedStart = 7,
#endif
	kBluetoothL2CAPChannelReservedEnd = 0x3F,
	kBluetoothL2CAPChannelDynamicStart = 0x40,
	kBluetoothL2CAPChannelDynamicEnd = 0xFFFF,
	kBluetoothL2CAPChannelEnd = 0xFFFF,
};

/* The L2CAP packet and MTU sizes. */
enum {
	kBluetoothL2CAPPacketHeaderSize = 4,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothL2CAPMTULowEnergyDefault = 0x1B,
#endif
	kBluetoothL2CAPMTUMinimum = 0x30,
	kBluetoothL2CAPMTUSIG = 0x30,
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
	kBluetoothL2CAPMTUDefault = 0x2A0,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothL2CAPMTUDefault = 0x3F9,
#endif
	kBluetoothL2CAPMTUStart = 0x7FFF,
	kBluetoothL2CAPMTUMaximum = 0xFFFF,
	kBluetoothL2CAPMaxPacketSize = 0xFFFF,
};

/* The L2CAP flush timeout values. */
enum {
	kBluetoothL2CAPFlushTimeoutUseExisting = 0,
	kBluetoothL2CAPFlushTimeoutImmediate = 1,
	kBluetoothL2CAPFlushTimeoutDefault = 0xFFFF,
	kBluetoothL2CAPFlushTimeoutForever = 0xFFFF,
	kBluetoothL2CAPFlushTimeoutEnd = 0x10000,
};

/* The L2CAP quality of service values. */
enum {
	kBluetoothL2CAPQoSFlagsDefault = 0,
	kBluetoothL2CAPQoSPeakBandwidthDefault = 0,
	kBluetoothL2CAPQoSTokenBucketSizeDefault = 0,
	kBluetoothL2CAPQoSTokenRateDefault = 0,
	kBluetoothL2CAPQoSTypeDefault = 1,
	kBluetoothL2CAPQoSDelayVariationDefault = 0xFFFFFFFF,
	kBluetoothL2CAPQoSLatencyDefault = 0xFFFFFFFF,
};

/* Other L2CAP values. */
enum {
	kBluetoothL2CAPInfoTypeMaxConnectionlessMTUSize = 1,
};

/* The SDP protocol data units. */
enum {
	kBluetoothSDPPDUIDReserved = 0,
	kBluetoothSDPPDUIDErrorResponse = 1,
	kBluetoothSDPPDUIDServiceSearchRequest = 2,
	kBluetoothSDPPDUIDServiceSearchResponse = 3,
	kBluetoothSDPPDUIDServiceAttributeRequest = 4,
	kBluetoothSDPPDUIDServiceAttributeResponse = 5,
	kBluetoothSDPPDUIDServiceSearchAttributeRequest = 6,
	kBluetoothSDPPDUIDServiceSearchAttributeResponse = 7,
};

/* The SDP error codes. */
enum {
	kBluetoothSDPErrorCodeReserved = 0,
	kBluetoothSDPErrorCodeSuccess = 0,
	kBluetoothSDPErrorCodeInvalidSDPVersion = 1,
	kBluetoothSDPErrorCodeInvalidServiceRecordHandle = 2,
	kBluetoothSDPErrorCodeInvalidRequestSyntax = 3,
	kBluetoothSDPErrorCodeInvalidPDUSize = 4,
	kBluetoothSDPErrorCodeInvalidContinuationState = 5,
	kBluetoothSDPErrorCodeInsufficientResources = 6,
	kBluetoothSDPErrorCodeReservedStart = 7,
	kBluetoothSDPErrorCodeReservedEnd = 0xFFFF,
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
	kBluetoothSDPDataElementTypeReservedEnd = 0x1F,
};

/* The HCI command groups and commands. */
enum {
	kBluetoothHCICommandGroupNoOp = 0,
	kBluetoothHCICommandNoOp = 0,
	kBluetoothHCICommandGroupLinkControl = 1,
	kBluetoothHCICommandHoldMode = 1,
	kBluetoothHCICommandInquiry = 1,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLESetEventMask = 1,
#endif
	kBluetoothHCICommandReadFailedContactCounter = 1,
	kBluetoothHCICommandReadLocalVersionInformation = 1,
	kBluetoothHCICommandReadLoopbackMode = 1,
	kBluetoothHCICommandSetEventMask = 1,
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
	kBluetoothHCICommandWriteDeviceAddress = 1,
#endif
	kBluetoothHCICommandGroupLinkPolicy = 2,
	kBluetoothHCICommandInquiryCancel = 2,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLEReadBufferSize = 2,
#endif
	kBluetoothHCICommandReadLocalSupportedCommands = 2,
	kBluetoothHCICommandResetFailedContactCounter = 2,
	kBluetoothHCICommandWriteLoopbackMode = 2,
	kBluetoothHCICommandEnableDeviceUnderTestMode = 3,
	kBluetoothHCICommandGetLinkQuality = 3,
	kBluetoothHCICommandGroupHostController = 3,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLEReadLocalSupportedFeatures = 3,
#endif
	kBluetoothHCICommandPacketHeaderSize = 3,
	kBluetoothHCICommandPeriodicInquiryMode = 3,
	kBluetoothHCICommandReadLocalSupportedFeatures = 3,
	kBluetoothHCICommandReset = 3,
	kBluetoothHCICommandSniffMode = 3,
	kBluetoothHCICommandExitPeriodicInquiryMode = 4,
	kBluetoothHCICommandExitSniffMode = 4,
	kBluetoothHCICommandGroupInformational = 4,
	kBluetoothHCICommandReadLocalExtendedFeatures = 4,
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
	kBluetoothHCICommandWriteSimplePairingDebugMode = 0x56,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothHCICommandWriteSimplePairingDebugMode = 4,
#endif
	kBluetoothHCICommandCreateConnection = 5,
	kBluetoothHCICommandGroupStatus = 5,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLESetRandomAddress = 5,
#endif
	kBluetoothHCICommandParkMode = 5,
	kBluetoothHCICommandReadBufferSize = 5,
	kBluetoothHCICommandReadRSSI = 5,
	kBluetoothHCICommandSetEventFilter = 5,
	kBluetoothHCICommandDisconnect = 6,
	kBluetoothHCICommandExitParkMode = 6,
	kBluetoothHCICommandGroupTesting = 6,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLESetAdvertisingParameters = 6,
#endif
	kBluetoothHCICommandReadAFHMappings = 6,
	kBluetoothHCICommandAddSCOConnection = 7,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandEnableAMPReceiverReports = 7,
	kBluetoothHCICommandLEReadAdvertisingChannelTxPower = 7,
#endif
	kBluetoothHCICommandQoSSetup = 7,
	kBluetoothHCICommandReadClock = 7,
	kBluetoothHCICommandReadCountryCode = 7,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandAMPTestEnd = 8,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothHCICommandCreateConnectionCancel = 8,
#endif
	kBluetoothHCICommandFlush = 8,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandGroupLowEnergy = 8,
	kBluetoothHCICommandLESetAdvertisingData = 8,
	kBluetoothHCICommandReadEncryptionKeySize = 8,
	kBluetoothHCICommandAMPTest = 9,
#endif
	kBluetoothHCICommandAcceptConnectionRequest = 9,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLESetScanResponseData = 9,
#endif
	kBluetoothHCICommandReadDeviceAddress = 9,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandReadLocalAMPInfo = 9,
#endif
	kBluetoothHCICommandReadPINType = 9,
	kBluetoothHCICommandRoleDiscovery = 9,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLESetAdvertiseEnable = 0xA,
	kBluetoothHCICommandReadLocalAMPASSOC = 0xA,
#endif
	kBluetoothHCICommandRejectConnectionRequest = 0xA,
	kBluetoothHCICommandWritePINType = 0xA,
	kBluetoothHCICommandCreateNewUnitKey = 0xB,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLESetScanParameters = 0xB,
#endif
	kBluetoothHCICommandLinkKeyRequestReply = 0xB,
	kBluetoothHCICommandSwitchRole = 0xB,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandWriteRemoteAMPASSOC = 0xB,
	kBluetoothHCICommandLESetScanEnable = 0xC,
#endif
	kBluetoothHCICommandLinkKeyRequestNegativeReply = 0xC,
	kBluetoothHCICommandReadLinkPolicySettings = 0xC,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLECreateConnection = 0xD,
#endif
	kBluetoothHCICommandPINCodeRequestReply = 0xD,
	kBluetoothHCICommandReadStoredLinkKey = 0xD,
	kBluetoothHCICommandWriteLinkPolicySettings = 0xD,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLECreateConnectionCancel = 0xE,
#endif
	kBluetoothHCICommandPINCodeRequestNegativeReply = 0xE,
	kBluetoothHCICommandReadDefaultLinkPolicySettings = 0xE,
	kBluetoothHCICommandChangeConnectionPacketType = 0xF,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLEReadWhiteListSize = 0xF,
#endif
	kBluetoothHCICommandWriteDefaultLinkPolicySettings = 0xF,
	kBluetoothHCICommandFlowSpecification = 0x10,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLEClearWhiteList = 0x10,
#endif
	kBluetoothHCICommandAuthenticationRequested = 0x11,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLEAddDeviceToWhiteList = 0x11,
#endif
	kBluetoothHCICommandSniffSubrating = 0x11,
	kBluetoothHCICommandWriteStoredLinkKey = 0x11,
	kBluetoothHCICommandDeleteStoredLinkKey = 0x12,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLERemoveDeviceFromWhiteList = 0x12,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
	kBluetoothHCICommandWriteHoppingChannels = 0x12,
#endif
	kBluetoothHCICommandChangeLocalName = 0x13,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLEConnectionUpdate = 0x13,
#endif
	kBluetoothHCICommandSetConnectionEncryption = 0x13,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLESetHostChannelClassification = 0x14,
#endif
	kBluetoothHCICommandReadLocalName = 0x14,
	kBluetoothHCICommandChangeConnectionLinkKey = 0x15,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLEReadChannelMap = 0x15,
#endif
	kBluetoothHCICommandReadConnectionAcceptTimeout = 0x15,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLEReadRemoteUsedFeatures = 0x16,
#endif
	kBluetoothHCICommandWriteConnectionAcceptTimeout = 0x16,
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
	kBluetoothHCICommandInvalidateFlashAndReboot = 0x17,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLEEncrypt = 0x17,
#endif
	kBluetoothHCICommandMasterLinkKey = 0x17,
	kBluetoothHCICommandReadPageTimeout = 0x17,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLERand = 0x18,
#endif
	kBluetoothHCICommandWritePageTimeout = 0x18,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLEStartEncryption = 0x19,
#endif
	kBluetoothHCICommandReadScanEnable = 0x19,
	kBluetoothHCICommandRemoteNameRequest = 0x19,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLELongTermKeyRequestReply = 0x1A,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothHCICommandRemoteNameRequestCancel = 0x1A,
#endif
	kBluetoothHCICommandWriteScanEnable = 0x1A,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLELongTermKeyRequestNegativeReply = 0x1B,
#endif
	kBluetoothHCICommandReadPageScanActivity = 0x1B,
	kBluetoothHCICommandReadRemoteSupportedFeatures = 0x1B,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLEReadSupportedStates = 0x1C,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothHCICommandReadRemoteExtendedFeatures = 0x1C,
#endif
	kBluetoothHCICommandWritePageScanActivity = 0x1C,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLEReceiverTest = 0x1D,
#endif
	kBluetoothHCICommandReadInquiryScanActivity = 0x1D,
	kBluetoothHCICommandReadRemoteVersionInformation = 0x1D,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLETransmitterTest = 0x1E,
#endif
	kBluetoothHCICommandWriteInquiryScanActivity = 0x1E,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandLETestEnd = 0x1F,
#endif
	kBluetoothHCICommandReadAuthenticationEnable = 0x1F,
	kBluetoothHCICommandReadClockOffset = 0x1F,
	kBluetoothHCICommandReadLMPHandle = 0x20,
	kBluetoothHCICommandWriteAuthenticationEnable = 0x20,
	kBluetoothHCICommandReadEncryptionMode = 0x21,
	kBluetoothHCICommandWriteEncryptionMode = 0x22,
	kBluetoothHCICommandReadClassOfDevice = 0x23,
	kBluetoothHCICommandWriteClassOfDevice = 0x24,
	kBluetoothHCICommandReadVoiceSetting = 0x25,
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
	kBluetoothHCICommandSetMaxPower = 0x26,
#endif
	kBluetoothHCICommandWriteVoiceSetting = 0x26,
	kBluetoothHCICommandReadAutomaticFlushTimeout = 0x27,
	kBluetoothHCICommandSetupSynchronousConnection = 0x28,
	kBluetoothHCICommandWriteAutomaticFlushTimeout = 0x28,
	kBluetoothHCICommandAcceptSynchronousConnectionRequest = 0x29,
	kBluetoothHCICommandReadNumberOfBroadcastRetransmissions = 0x29,
	kBluetoothHCICommandRejectSynchronousConnectionRequest = 0x2A,
	kBluetoothHCICommandWriteNumberOfBroadcastRetransmissions = 0x2A,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kBluetoothHCICommandIOCapabilityRequestReply = 0x2B,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
	kBluetoothHCICommandIOCapabilityResponse = 0x2B,
#endif
	kBluetoothHCICommandReadHoldModeActivity = 0x2B,
	kBluetoothHCICommandUserConfirmationRequestReply = 0x2C,
	kBluetoothHCICommandWriteHoldModeActivity = 0x2C,
	kBluetoothHCICommandReadTransmitPowerLevel = 0x2D,
	kBluetoothHCICommandUserConfirmationRequestNegativeReply = 0x2D,
	kBluetoothHCICommandReadSCOFlowControlEnable = 0x2E,
	kBluetoothHCICommandUserPasskeyRequestReply = 0x2E,
	kBluetoothHCICommandUserPasskeyRequestNegativeReply = 0x2F,
	kBluetoothHCICommandWriteSCOFlowControlEnable = 0x2F,
	kBluetoothHCICommandRemoteOOBDataRequestReply = 0x30,
	kBluetoothHCICommandAcceptSniffRequest = 0x31,
	kBluetoothHCICommandSetHostControllerToHostFlowControl = 0x31,
	kBluetoothHCICommandRejectSniffRequest = 0x32,
	kBluetoothHCICommandHostBufferSize = 0x33,
	kBluetoothHCICommandRemoteOOBDataRequestNegativeReply = 0x33,
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
	kBluetoothHCICommandEnableRadio = 0x34,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandIOCapabilityRequestNegativeReply = 0x34,
#endif
	kBluetoothHCICommandHostNumberOfCompletedPackets = 0x35,
	kBluetoothHCICommandReadLinkSupervisionTimeout = 0x36,
	kBluetoothHCICommandWriteLinkSupervisionTimeout = 0x37,
	kBluetoothHCICommandReadNumberOfSupportedIAC = 0x38,
	kBluetoothHCICommandReadCurrentIACLAP = 0x39,
	kBluetoothHCICommandWriteCurrentIACLAP = 0x3A,
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
	kBluetoothHCICommandEnableHIDEmulation = 0x3B,
#endif
	kBluetoothHCICommandReadPageScanPeriodMode = 0x3B,
	kBluetoothHCICommandWritePageScanPeriodMode = 0x3C,
	kBluetoothHCICommandReadPageScanMode = 0x3D,
	kBluetoothHCICommandGroupLogoTesting = 0x3E,
	kBluetoothHCICommandWritePageScanMode = 0x3E,
	kBluetoothHCICommandGroupVendorSpecific = 0x3F,
	kBluetoothHCICommandSetAFHClassification = 0x3F,
	kBluetoothHCICommandGroupMax = 0x40,
	kBluetoothHCICommandReadInquiryScanType = 0x42,
	kBluetoothHCICommandWriteInquiryScanType = 0x43,
	kBluetoothHCICommandReadInquiryMode = 0x44,
	kBluetoothHCICommandWriteInquiryMode = 0x45,
	kBluetoothHCICommandReadPageScanType = 0x46,
	kBluetoothHCICommandWritePageScanType = 0x47,
	kBluetoothHCICommandReadAFHChannelAssessmentMode = 0x48,
	kBluetoothHCICommandWriteAFHChannelAssessmentMode = 0x49,
	kBluetoothHCICommandReadExtendedInquiryResponse = 0x51,
	kBluetoothHCICommandWriteExtendedInquiryResponse = 0x52,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandRefreshEncryptionKey = 0x53,
#endif
	kBluetoothHCICommandReadSimplePairingMode = 0x55,
	kBluetoothHCICommandWriteSimplePairingMode = 0x56,
	kBluetoothHCICommandReadLocalOOBData = 0x57,
	kBluetoothHCICommandReadInquiryResponseTransmitPower = 0x58,
	kBluetoothHCICommandWriteInquiryResponseTransmitPower = 0x59,
	kBluetoothHCICommandReadDefaultErroneousDataReporting = 0x5A,
	kBluetoothHCICommandWriteDefaultErroneousDataReporting = 0x5B,
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
	kBluetoothHCICommandReadPersistentSniffInterval = 0x5C,
	kBluetoothHCICommandWritePersistentSniffInterval = 0x5D,
	kBluetoothHCICommandDeletePersistentSniffInterval = 0x5E,
#endif
	kBluetoothHCICommandEnhancedFlush = 0x5F,
	kBluetoothHCICommandSendKeypressNotification = 0x60,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCICommandReadLogicalLinkAcceptTimeout = 0x61,
	kBluetoothHCICommandWriteLogicalLinkAcceptTimeout = 0x62,
	kBluetoothHCICommandSetEventMaskPageTwo = 0x63,
	kBluetoothHCICommandReadLocationData = 0x64,
	kBluetoothHCICommandWriteLocationData = 0x65,
	kBluetoothHCICommandReadFlowControlMode = 0x66,
	kBluetoothHCICommandWriteFlowControlMode = 0x67,
	kBluetoothHCICommandReadEnhancedTransmitPowerLevel = 0x68,
	kBluetoothHCICommandReadBestEffortFlushTimeout = 0x69,
	kBluetoothHCICommandWriteBestEffortFlushTimeout = 0x6A,
	kBluetoothHCICommandShortRangeMode = 0x6B,
	kBluetoothHCICommandReadLEHostSupported = 0x6C,
	kBluetoothHCICommandWriteLEHostSupported = 0x6D,
#endif
	kBluetoothHCICommandPacketMaxDataSize = 0xFF,
	kBluetoothHCICommandMax = 0x3FF,
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The HCI LE meta event subcodes. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCISubEventLEConnectionComplete = 1,
	kBluetoothHCISubEventLEAdvertisingReport = 2,
	kBluetoothHCISubEventLEConnectionUpdateComplete = 3,
	kBluetoothHCISubEventLEReadRemoteUsedFeaturesComplete = 4,
	kBluetoothHCISubEventLELongTermKeyRequest = 5,
#endif
};
#endif

/* The HCI event codes. */
enum {
	kBluetoothHCIEventMaskNone = 0,
	kBluetoothHCIEventInquiryComplete = 1,
	kBluetoothHCIEventMaskInquiryComplete = 1,
	kBluetoothHCIEventInquiryResult = 2,
	kBluetoothHCIEventMaskInquiryResult = 2,
	kBluetoothHCIEventPacketHeaderSize = 2,
	kBluetoothHCIEventConnectionComplete = 3,
	kBluetoothHCIEventConnectionRequest = 4,
	kBluetoothHCIEventMaskConnectionComplete = 4,
	kBluetoothHCIEventDisconnectionComplete = 5,
	kBluetoothHCIEventAuthenticationComplete = 6,
	kBluetoothHCIEventRemoteNameRequestComplete = 7,
	kBluetoothHCIEventEncryptionChange = 8,
	kBluetoothHCIEventMaskConnectionRequest = 8,
	kBluetoothHCIEventChangeConnectionLinkKeyComplete = 9,
	kBluetoothHCIEventMasterLinkKeyComplete = 0xA,
	kBluetoothHCIEventReadRemoteSupportedFeaturesComplete = 0xB,
	kBluetoothHCIEventReadRemoteVersionInformationComplete = 0xC,
	kBluetoothHCIEventQoSSetupComplete = 0xD,
	kBluetoothHCIEventCommandComplete = 0xE,
	kBluetoothHCIEventCommandStatus = 0xF,
	kBluetoothHCIEventHardwareError = 0x10,
	kBluetoothHCIEventMaskDisconnectionComplete = 0x10,
	kBluetoothHCIEventFlushOccurred = 0x11,
	kBluetoothHCIEventRoleChange = 0x12,
	kBluetoothHCIEventNumberOfCompletedPackets = 0x13,
	kBluetoothHCIEventModeChange = 0x14,
	kBluetoothHCIEventReturnLinkKeys = 0x15,
	kBluetoothHCIEventPINCodeRequest = 0x16,
	kBluetoothHCIEventLinkKeyRequest = 0x17,
	kBluetoothHCIEventLinkKeyNotification = 0x18,
	kBluetoothHCIEventLoopbackCommand = 0x19,
	kBluetoothHCIEventDataBufferOverflow = 0x1A,
	kBluetoothHCIEventMaxSlotsChange = 0x1B,
	kBluetoothHCIEventReadClockOffsetComplete = 0x1C,
	kBluetoothHCIEventConnectionPacketType = 0x1D,
	kBluetoothHCIEventQoSViolation = 0x1E,
	kBluetoothHCIEventPageScanModeChange = 0x1F,
	kBluetoothHCIEventMaskAuthenticationComplete = 0x20,
	kBluetoothHCIEventPageScanRepetitionModeChange = 0x20,
	kBluetoothHCIEventFlowSpecificationComplete = 0x21,
	kBluetoothHCIEventInquiryResultWithRSSI = 0x22,
	kBluetoothHCIEventReadRemoteExtendedFeaturesComplete = 0x23,
	kBluetoothHCIEventSynchronousConnectionComplete = 0x2C,
	kBluetoothHCIEventSynchronousConnectionChanged = 0x2D,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCIEventSniffSubrating = 0x2E,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
	kBluetoothHCIEventSniffSubstrate = 0x2E,
#endif
	kBluetoothHCIEventExtendedInquiryResult = 0x2F,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCIEventEncryptionKeyRefreshComplete = 0x30,
#endif
	kBluetoothHCIEventIOCapabilityRequest = 0x31,
	kBluetoothHCIEventIOCapabilityResponse = 0x32,
	kBluetoothHCIEventUserConfirmationRequest = 0x33,
	kBluetoothHCIEventUserPasskeyRequest = 0x34,
	kBluetoothHCIEventRemoteOOBDataRequest = 0x35,
	kBluetoothHCIEventSimplePairingComplete = 0x36,
	kBluetoothHCIEventLinkSupervisionTimeoutChanged = 0x38,
	kBluetoothHCIEventEnhancedFlushComplete = 0x39,
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
	kBluetoothHCIEventSniffRequest = 0x3A,
#endif
	kBluetoothHCIEventUserPasskeyNotification = 0x3B,
	kBluetoothHCIEventKeypressNotification = 0x3C,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCIEventRemoteHostSupportedFeaturesNotification = 0x3D,
	kBluetoothHCIEventLEMetaEvent = 0x3E,
#endif
	kBluetoothHCIEventMaskRemoteNameRequestComplete = 0x40,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCIEventPhysicalLinkComplete = 0x40,
	kBluetoothHCIEventChannelSelected = 0x41,
	kBluetoothHCIEventDisconnectionPhysicalLinkComplete = 0x42,
	kBluetoothHCIEventPhysicalLinkLossEarlyWarning = 0x43,
	kBluetoothHCIEventPhysicalLinkRecovery = 0x44,
	kBluetoothHCIEventLogicalLinkComplete = 0x45,
	kBluetoothHCIEventDisconnectionLogicalLinkComplete = 0x46,
	kBluetoothHCIEventFlowSpecModifyComplete = 0x47,
	kBluetoothHCIEventNumberOfCompletedDataBlocks = 0x48,
	kBluetoothHCIEventAMPStartTest = 0x49,
	kBluetoothHCIEventAMPTestEnd = 0x4A,
	kBluetoothHCIEventAMPReceiverReport = 0x4B,
	kBluetoothHCIEventShortRangeModeChangeComplete = 0x4C,
	kBluetoothHCIEventAMPStatusChange = 0x4D,
#endif
	kBluetoothHCIEventMaskEncryptionChange = 0x80,
	kBluetoothHCIEventLogoTesting = 0xFE,
	kBluetoothHCIEventPacketMaxDataSize = 0xFF,
	kBluetoothHCIEventVendorSpecific = 0xFF,
	kBluetoothHCIEventMaskChangeConnectionLinkKeyComplete = 0x100,
	kBluetoothHCIEventMaskMasterLinkKeyComplete = 0x200,
	kBluetoothHCIEventMaskReadRemoteSupportedFeaturesComplete = 0x400,
	kBluetoothHCIEventMaskReadRemoteVersionInformationComplete = 0x800,
	kBluetoothHCIEventMaskQoSSetupComplete = 0x1000,
	kBluetoothHCIEventMaskCommandComplete = 0x2000,
	kBluetoothHCIEventMaskCommandStatus = 0x4000,
	kBluetoothHCIEventMaskHardwareError = 0x8000,
	kBluetoothHCIEventMaskFlushOccurred = 0x10000,
	kBluetoothHCIEventMaskRoleChange = 0x20000,
	kBluetoothHCIEventMaskNumberOfCompletedPackets = 0x40000,
	kBluetoothHCIEventMaskModeChange = 0x80000,
	kBluetoothHCIEventMaskReturnLinkKeys = 0x100000,
	kBluetoothHCIEventMaskPINCodeRequest = 0x200000,
	kBluetoothHCIEventMaskLinkKeyRequest = 0x400000,
	kBluetoothHCIEventMaskLinkKeyNotification = 0x800000,
	kBluetoothHCIEventMaskLoopbackCommand = 0x1000000,
	kBluetoothHCIEventMaskDataBufferOverflow = 0x2000000,
	kBluetoothHCIEventMaskMaxSlotsChange = 0x4000000,
	kBluetoothHCIEventMaskReadClockOffsetComplete = 0x8000000,
	kBluetoothHCIEventMaskConnectionPacketTypeChanged = 0x10000000,
	kBluetoothHCIEventMaskQoSViolation = 0x20000000,
	kBluetoothHCIEventMaskPageScanModeChange = 0x40000000,
	kBluetoothHCIEventMaskPageScanRepetitionModeChange = 0x80000000,
	kBluetoothHCIEventMaskAll = 0xFFFFFFFF,
	kBluetoothHCIEventMaskDefault = 0xFFFFFFFF,
};

/* The HCI error codes. */
enum {
	kBluetoothHCIErrorSuccess = 0,
	kBluetoothHCIErrorUnknownHCICommand = 1,
	kBluetoothHCIErrorNoConnection = 2,
	kBluetoothHCIErrorHardwareFailure = 3,
	kBluetoothHCIErrorPageTimeout = 4,
	kBluetoothHCIErrorAuthenticationFailure = 5,
	kBluetoothHCIErrorKeyMissing = 6,
	kBluetoothHCIErrorMemoryFull = 7,
	kBluetoothHCIErrorConnectionTimeout = 8,
	kBluetoothHCIErrorMaxNumberOfConnections = 9,
	kBluetoothHCIErrorMaxNumberOfSCOConnectionsToADevice = 0xA,
	kBluetoothHCIErrorACLConnectionAlreadyExists = 0xB,
	kBluetoothHCIErrorCommandDisallowed = 0xC,
	kBluetoothHCIErrorHostRejectedLimitedResources = 0xD,
	kBluetoothHCIErrorHostRejectedSecurityReasons = 0xE,
	kBluetoothHCIErrorHostRejectedRemoteDeviceIsPersonal = 0xF,
	kBluetoothHCIErrorHostRejectedUnacceptableDeviceAddress = 0xF,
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
	kBluetoothHCIErrorDifferentTransactionCollision = 0x2A,
	kBluetoothHCIErrorQoSUnacceptableParameter = 0x2C,
	kBluetoothHCIErrorQoSRejected = 0x2D,
	kBluetoothHCIErrorChannelClassificationNotSupported = 0x2E,
	kBluetoothHCIErrorInsufficientSecurity = 0x2F,
	kBluetoothHCIErrorParameterOutOfMandatoryRange = 0x30,
	kBluetoothHCIErrorRoleSwitchPending = 0x31,
	kBluetoothHCIErrorReservedSlotViolation = 0x34,
	kBluetoothHCIErrorRoleSwitchFailed = 0x35,
	kBluetoothHCIErrorExtendedInquiryResponseTooLarge = 0x36,
	kBluetoothHCIErrorSecureSimplePairingNotSupportedByHost = 0x37,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCIErrorHostBusyPairing = 0x38,
	kBluetoothHCIErrorConnectionRejectedDueToNoSuitableChannelFound = 0x39,
	kBluetoothHCIErrorControllerBusy = 0x3A,
	kBluetoothHCIErrorUnacceptableConnectionInterval = 0x3B,
	kBluetoothHCIErrorDirectedAdvertisingTimeout = 0x3C,
	kBluetoothHCIErrorConnectionTerminatedDueToMICFailure = 0x3D,
	kBluetoothHCIErrorConnectionFailedToBeEstablished = 0x3E,
	kBluetoothHCIErrorMACConnectionFailed = 0x3F,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
	kBluetoothHCIErrorMax = 0x37,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCIErrorMax = 0x3F,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
	kBluetoothHCIErrorPowerIsOFF = 0x38,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCIErrorPowerIsOFF = 0x40,
#endif
};

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
/* The HID emulation commands. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
	kBluetoothHCIGetHIDDeviceList = 0x36,
	kBluetoothHCIAddHIDDevice = 0x37,
	kBluetoothHCIRemoveHIDDevice = 0x39,
#endif
};
#endif

/* The HCI packet sizes. */
enum {
	kBluetoothHCIOpCodeNoOp = 0,
	kBluetoothHCIDataPacketHeaderSize = 4,
	kBluetoothHCIMaxEventPacketSize = 0x101,
	kBluetoothHCIMaxCommandPacketSize = 0x102,
	kBluetoothHCIDataPacketMaxDataSize = 0xFFFF,
	kBluetoothHCIMaxDataPacketSize = 0x10003,
};

/* The USB class codes of a host controller. */
enum {
	kBluetoothHCITransportUSBProtocolCode = 1,
	kBluetoothHCITransportUSBSubClassCode = 1,
	kBluetoothHCITransportUSBClassCode = 0xE0,
};

/* The inquiry result formats. */
enum {
	kBluetoothHCIInquiryModeResultFormatStandard = 0,
	kBluetoothHCIInquiryModeResultFormatWithRSSI = 1,
	kBluetoothHCIInquiryModeResultFormatWithRSSIOrExtendedInquiryResultFormat = 2,
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The scan types. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCIInquiryScanTypeStandard = 0,
	kBluetoothHCIPageScanTypeStandard = 0,
	kBluetoothHCIInquiryScanTypeInterlaced = 1,
	kBluetoothHCIPageScanTypeInterlaced = 1,
	kBluetoothHCIInquiryScanTypeReservedStart = 2,
	kBluetoothHCIPageScanTypeReservedStart = 2,
	kBluetoothHCIInquiryScanTypeReservedEnd = 0xFF,
	kBluetoothHCIPageScanTypeReservedEnd = 0xFF,
#endif
};
#endif

/* The simple pairing modes. */
enum {
	kBluetoothHCISimplePairingDebugModeDisabled = 0,
	kBluetoothHCISimplePairingModeNotSet = 0,
	kBluetoothHCISimplePairingDebugModeEnabled = 1,
	kBluetoothHCISimplePairingModeEnabled = 1,
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The erroneous data reporting settings. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothHCIErroneousDataReportingDisabled = 0,
	kBluetoothHCIErroneousDataReportingEnabled = 1,
	kBluetoothHCIErroneousDataReportingReservedStart = 2,
	kBluetoothHCIErroneousDataReportingReservedEnd = 0xFF,
#endif
};
#endif

/* The FEC settings of an extended inquiry response. */
enum {
	kBluetoothHCIFECRequired = 0,
	kBluetoothHCIFECNotRequired = 1,
};

/* The HCI roles. */
enum {
	kBluetoothHCIMasterRole = 0,
	kBluetoothHCISlaveRole = 1,
};

/* The loopback modes. */
enum {
	kBluetoothHCILoopbackModeOff = 0,
	kBluetoothHCILoopbackModeLocal = 1,
	kBluetoothHCILoopbackModeRemote = 2,
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Other LE security manager values. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kBluetoothLESecurityManagerNoBonding = 0,
	kBluetoothLESecurityManagerOOBAuthenticationDataNotPresent = 0,
	kBluetoothLESecurityManagerBonding = 1,
	kBluetoothLESecurityManagerEncryptionKey = 1,
	kBluetoothLESecurityManagerOOBAuthenticationDataPresent = 1,
	kBluetoothLESecurityManagerIDKey = 2,
	kBluetoothLESecurityManagerReservedStart = 2,
	kBluetoothLESecurityManagerReservedEnd = 3,
	kBluetoothLESecurityManagerSignKey = 4,
#endif
};
#endif

/* The connection modes. */
enum {
	kConnectionActiveMode = 0,
	kConnectionHoldMode = 1,
	kConnectionSniffMode = 2,
	kConnectionParkMode = 3,
	kConnectionModeReservedForFutureUse = 4,
};

/* The authentication settings. */
enum {
	kAuthenticationDisabled = 0,
	kAuthenticationEnabled = 1,
};

/* The encryption modes. */
enum {
	kEncryptionDisabled = 0,
	kEncryptionOnlyForPointToPointPackets = 1,
	kEncryptionForBothPointToPointAndBroadcastPackets = 2,
};

/* The scan enable states. */
enum {
	kNoScansEnabled = 0,
	kInquiryScanEnabledPageScanDisabled = 1,
	kInquiryScanDisabledPageScanEnabled = 2,
	kInquiryScanEnabledPageScanEnabled = 3,
};

/* The stored link key flags. */
enum {
	kDeleteKeyForSpecifiedDeviceOnly = 0,
	kReturnLinkKeyForSpecifiedDeviceOnly = 0,
	kDeleteAllStoredLinkKeys = 1,
	kReadAllStoredLinkKeys = 1,
};

/* The link policy settings. */
enum {
	kDisableAllLMModes = 0,
	kEnableMasterSlaveSwitch = 1,
	kEnableHoldMode = 2,
	kEnableSniffMode = 4,
	kEnableParkMode = 8,
};

/* The transmit power level types. */
enum {
	kReadCurrentTransmitPowerLevel = 0,
	kReadMaximumTransmitPowerLevel = 1,
};

/* The flow control settings. */
enum {
	kHostControllerToHostFlowControlOff = 0,
	kSCOFlowControlDisabled = 0,
	kHCIACLDataPacketsOnHCISCODataPacketsOff = 1,
	kSCOFlowControlEnabled = 1,
	kHCIACLDataPacketsOffHCISCODataPacketsOn = 2,
	kHCIACLDataPacketsOnHCISCODataPacketsOn = 3,
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The retransmission effort types. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kHCIRetransmissionEffortTypeNone = 0,
	kHCIRetransmissionEffortTypeAtLeastOneAndOptimizeForPower = 1,
	kHCIRetransmissionEffortTypeAtLeastOneAndOptimizeLinkQuality = 2,
	kHCIRetransmissionEffortTypeDontCare = 0xFF,
#endif
};
#endif

/* The power states of the hold mode. */
enum {
	kMaintainCurrentPowerState = 0,
	kSuspendPageScan = 1,
	kSuspendInquiryScan = 2,
	kSuspendPeriodicInquiries = 3,
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The AFH channel assessment modes. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kAFHChannelAssessmentModeDisabled = 0,
	kAFHChannelAssessmentModeEnabled = 1,
#endif
};
#endif

/* The default page timeout. */
enum {
	kDefaultPageTimeout = 0x2000,
};

/* The reserved link policy bits. */
enum {
	kReservedForFutureUse = 0x10,
};
/* The structure types. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef struct BluetoothAFHHostChannelClassification BluetoothAFHHostChannelClassification;
#endif
typedef struct BluetoothAFHResults BluetoothAFHResults;
typedef struct BluetoothDeviceAddress BluetoothDeviceAddress;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef struct BluetoothEventFilterCondition BluetoothEventFilterCondition;
typedef struct BluetoothHCIAcceptSynchronousConnectionRequestParams BluetoothHCIAcceptSynchronousConnectionRequestParams;
#endif
typedef struct BluetoothHCIAutomaticFlushTimeoutInfo BluetoothHCIAutomaticFlushTimeoutInfo;
typedef struct BluetoothHCIBufferSize BluetoothHCIBufferSize;
typedef struct BluetoothHCICurrentInquiryAccessCodes BluetoothHCICurrentInquiryAccessCodes;
typedef struct BluetoothHCIEventAuthenticationCompleteResults BluetoothHCIEventAuthenticationCompleteResults;
typedef struct BluetoothHCIEventChangeConnectionLinkKeyCompleteResults BluetoothHCIEventChangeConnectionLinkKeyCompleteResults;
typedef struct BluetoothHCIEventConnectionCompleteResults BluetoothHCIEventConnectionCompleteResults;
typedef struct BluetoothHCIEventConnectionPacketTypeResults BluetoothHCIEventConnectionPacketTypeResults;
typedef struct BluetoothHCIEventConnectionRequestResults BluetoothHCIEventConnectionRequestResults;
typedef struct BluetoothHCIEventDataBufferOverflowResults BluetoothHCIEventDataBufferOverflowResults;
typedef struct BluetoothHCIEventDisconnectionCompleteResults BluetoothHCIEventDisconnectionCompleteResults;
typedef struct BluetoothHCIEventEncryptionChangeResults BluetoothHCIEventEncryptionChangeResults;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef struct BluetoothHCIEventEncryptionKeyRefreshCompleteResults BluetoothHCIEventEncryptionKeyRefreshCompleteResults;
typedef struct BluetoothHCIEventFlowSpecificationData BluetoothHCIEventFlowSpecificationData;
#endif
typedef struct BluetoothHCIEventFlushOccurredResults BluetoothHCIEventFlushOccurredResults;
typedef struct BluetoothHCIEventHardwareErrorResults BluetoothHCIEventHardwareErrorResults;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef struct BluetoothHCIEventLEConnectionCompleteResults BluetoothHCIEventLEConnectionCompleteResults;
typedef struct BluetoothHCIEventLELongTermKeyRequestResults BluetoothHCIEventLELongTermKeyRequestResults;
typedef struct BluetoothHCIEventLEMetaResults BluetoothHCIEventLEMetaResults;
#endif
typedef struct BluetoothHCIEventLinkKeyNotificationResults BluetoothHCIEventLinkKeyNotificationResults;
typedef struct BluetoothHCIEventMasterLinkKeyCompleteResults BluetoothHCIEventMasterLinkKeyCompleteResults;
typedef struct BluetoothHCIEventMaxSlotsChangeResults BluetoothHCIEventMaxSlotsChangeResults;
typedef struct BluetoothHCIEventModeChangeResults BluetoothHCIEventModeChangeResults;
typedef struct BluetoothHCIEventPageScanModeChangeResults BluetoothHCIEventPageScanModeChangeResults;
typedef struct BluetoothHCIEventPageScanRepetitionModeChangeResults BluetoothHCIEventPageScanRepetitionModeChangeResults;
typedef struct BluetoothHCIEventQoSSetupCompleteResults BluetoothHCIEventQoSSetupCompleteResults;
typedef struct BluetoothHCIEventQoSViolationResults BluetoothHCIEventQoSViolationResults;
typedef struct BluetoothHCIEventReadClockOffsetResults BluetoothHCIEventReadClockOffsetResults;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
typedef struct BluetoothHCIEventReadExtendedFeaturesResults BluetoothHCIEventReadExtendedFeaturesResults;
typedef struct BluetoothHCIEventReadRemoteExtendedFeaturesResults BluetoothHCIEventReadRemoteExtendedFeaturesResults;
#endif
typedef struct BluetoothHCIEventReadRemoteSupportedFeaturesResults BluetoothHCIEventReadRemoteSupportedFeaturesResults;
typedef struct BluetoothHCIEventReadRemoteVersionInfoResults BluetoothHCIEventReadRemoteVersionInfoResults;
typedef struct BluetoothHCIEventReadSupportedFeaturesResults BluetoothHCIEventReadSupportedFeaturesResults;
typedef struct BluetoothHCIEventRemoteNameRequestResults BluetoothHCIEventRemoteNameRequestResults;
typedef struct BluetoothHCIEventReturnLinkKeysResults BluetoothHCIEventReturnLinkKeysResults;
typedef struct BluetoothHCIEventRoleChangeResults BluetoothHCIEventRoleChangeResults;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
typedef struct BluetoothHCIEventSimplePairingCompleteResults BluetoothHCIEventSimplePairingCompleteResults;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef struct BluetoothHCIEventSniffSubratingResults BluetoothHCIEventSniffSubratingResults;
typedef struct BluetoothHCIEventSynchronousConnectionChangedResults BluetoothHCIEventSynchronousConnectionChangedResults;
typedef struct BluetoothHCIEventSynchronousConnectionCompleteResults BluetoothHCIEventSynchronousConnectionCompleteResults;
#endif
typedef struct BluetoothHCIEventVendorSpecificResults BluetoothHCIEventVendorSpecificResults;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
typedef struct BluetoothHCIExtendedFeaturesInfo BluetoothHCIExtendedFeaturesInfo;
#endif
typedef struct BluetoothHCIExtendedInquiryResponse BluetoothHCIExtendedInquiryResponse;
typedef struct BluetoothHCIExtendedInquiryResult BluetoothHCIExtendedInquiryResult;
typedef struct BluetoothHCIFailedContactInfo BluetoothHCIFailedContactInfo;
typedef struct BluetoothHCIInquiryAccessCode BluetoothHCIInquiryAccessCode;
typedef struct BluetoothHCIInquiryResult BluetoothHCIInquiryResult;
typedef struct BluetoothHCIInquiryResults BluetoothHCIInquiryResults;
typedef struct BluetoothHCIInquiryWithRSSIResult BluetoothHCIInquiryWithRSSIResult;
typedef struct BluetoothHCIInquiryWithRSSIResults BluetoothHCIInquiryWithRSSIResults;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef struct BluetoothHCILEBufferSize BluetoothHCILEBufferSize;
#endif
typedef struct BluetoothHCILinkPolicySettingsInfo BluetoothHCILinkPolicySettingsInfo;
typedef struct BluetoothHCILinkQualityInfo BluetoothHCILinkQualityInfo;
typedef struct BluetoothHCILinkSupervisionTimeout BluetoothHCILinkSupervisionTimeout;
typedef struct BluetoothHCIQualityOfServiceSetupParams BluetoothHCIQualityOfServiceSetupParams;
typedef struct BluetoothHCIRSSIInfo BluetoothHCIRSSIInfo;
typedef struct BluetoothHCIReadExtendedInquiryResponseResults BluetoothHCIReadExtendedInquiryResponseResults;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef struct BluetoothHCIReadLMPHandleResults BluetoothHCIReadLMPHandleResults;
#endif
typedef struct BluetoothHCIReadLocalOOBDataResults BluetoothHCIReadLocalOOBDataResults;
typedef struct BluetoothHCIRequestCallbackInfo BluetoothHCIRequestCallbackInfo;
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
typedef struct BluetoothHCIRequestNotificationInfo BluetoothHCIRequestNotificationInfo;
#endif
typedef struct BluetoothHCIRoleInfo BluetoothHCIRoleInfo;
typedef struct BluetoothHCIScanActivity BluetoothHCIScanActivity;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef struct BluetoothHCISetupSynchronousConnectionParams BluetoothHCISetupSynchronousConnectionParams;
#endif
typedef struct BluetoothHCISimplePairingOOBData BluetoothHCISimplePairingOOBData;
typedef struct BluetoothHCIStoredLinkKeysInfo BluetoothHCIStoredLinkKeysInfo;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef struct BluetoothHCISupportedCommands BluetoothHCISupportedCommands;
#endif
typedef struct BluetoothHCISupportedFeatures BluetoothHCISupportedFeatures;
typedef struct BluetoothHCITransmitPowerLevelInfo BluetoothHCITransmitPowerLevelInfo;
typedef struct BluetoothHCIVersionInfo BluetoothHCIVersionInfo;
typedef struct BluetoothIOCapabilityResponse BluetoothIOCapabilityResponse;
typedef struct BluetoothKey BluetoothKey;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
typedef struct BluetoothKeypressNotification BluetoothKeypressNotification;
#endif
typedef struct BluetoothL2CAPQualityOfServiceOptions BluetoothL2CAPQualityOfServiceOptions;
typedef struct BluetoothL2CAPRetransmissionAndFlowControlOptions BluetoothL2CAPRetransmissionAndFlowControlOptions;
typedef struct BluetoothPINCode BluetoothPINCode;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef struct BluetoothReadClockInfo BluetoothReadClockInfo;
typedef struct BluetoothRemoteHostSupportedFeaturesNotification BluetoothRemoteHostSupportedFeaturesNotification;
#endif
typedef struct BluetoothSetEventMask BluetoothSetEventMask;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef struct BluetoothSynchronousConnectionInfo BluetoothSynchronousConnectionInfo;
#endif
typedef struct BluetoothTransportInfo BluetoothTransportInfo;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
typedef struct BluetoothUserConfirmationRequest BluetoothUserConfirmationRequest;
#endif
typedef struct BluetoothUserPasskeyNotification BluetoothUserPasskeyNotification;
typedef BluetoothTransportInfo *BluetoothTransportInfoPtr;

/* AFH Host Channel Classification. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothAFHHostChannelClassification {
	uint8_t data[10];
};
#endif

/* AFH Results. */
struct BluetoothAFHResults {
	BluetoothConnectionHandle handle;
	BluetoothAFHMode mode;
	uint8_t afhMap[10];
};

/* Device Address. */
struct BluetoothDeviceAddress {
	uint8_t data[6];
};

/* Event Filter Condition. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothEventFilterCondition {
	uint8_t data[7];
};
#endif

/* HCI Accept Synchronous Connection Request Params. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothHCIAcceptSynchronousConnectionRequestParams {
	BluetoothHCITransmitBandwidth transmitBandwidth;
	BluetoothHCIReceiveBandwidth receiveBandwidth;
	BluetoothHCIMaxLatency maxLatency;
	BluetoothHCIContentFormat contentFormat;
	BluetoothHCIRetransmissionEffort retransmissionEffort;
	BluetoothPacketType packetType;
};
#endif

/* HCI Automatic Flush Timeout Info. */
struct BluetoothHCIAutomaticFlushTimeoutInfo {
	BluetoothConnectionHandle handle;
	uint16_t timeout;
};

/* HCI Buffer Size. */
struct BluetoothHCIBufferSize {
	BluetoothHCIACLDataByteCount ACLDataPacketLength;
	uint16_t SCODataPacketLength;
	uint16_t totalNumACLDataPackets;
	uint16_t totalNumSCODataPackets;
};

/* HCI Inquiry Access Code. */
struct BluetoothHCIInquiryAccessCode {
	uint8_t data[3];
};

/* HCI Current Inquiry Access Codes. */
struct BluetoothHCICurrentInquiryAccessCodes {
	BluetoothHCIInquiryAccessCodeCount count;
	BluetoothHCIInquiryAccessCode *codes;
};

/* HCI Event Authentication Complete Results. */
struct BluetoothHCIEventAuthenticationCompleteResults {
	BluetoothConnectionHandle connectionHandle;
};

/* HCI Event Change Connection Link Key Complete Results. */
struct BluetoothHCIEventChangeConnectionLinkKeyCompleteResults {
	BluetoothConnectionHandle connectionHandle;
};

/* HCI Event Connection Complete Results. */
struct BluetoothHCIEventConnectionCompleteResults {
	BluetoothConnectionHandle connectionHandle;
	BluetoothDeviceAddress deviceAddress;
	BluetoothLinkType linkType;
	BluetoothHCIEncryptionMode encryptionMode;
};

/* HCI Event Connection Packet Type Results. */
struct BluetoothHCIEventConnectionPacketTypeResults {
	BluetoothConnectionHandle connectionHandle;
	BluetoothPacketType packetType;
};

/* HCI Event Connection Request Results. */
struct BluetoothHCIEventConnectionRequestResults {
	BluetoothDeviceAddress deviceAddress;
	BluetoothClassOfDevice classOfDevice;
	BluetoothLinkType linkType;
};

/* HCI Event Data Buffer Overflow Results. */
struct BluetoothHCIEventDataBufferOverflowResults {
	BluetoothLinkType linkType;
};

/* HCI Event Disconnection Complete Results. */
struct BluetoothHCIEventDisconnectionCompleteResults {
	BluetoothConnectionHandle connectionHandle;
	BluetoothReasonCode reason;
};

/* HCI Event Encryption Change Results. */
struct BluetoothHCIEventEncryptionChangeResults {
	BluetoothConnectionHandle connectionHandle;
	BluetoothEncryptionEnable enable;
};

/* HCI Event Encryption Key Refresh Complete Results. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothHCIEventEncryptionKeyRefreshCompleteResults {
	BluetoothConnectionHandle connectionHandle;
};
#endif

/* HCI Event Flow Specification Data. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothHCIEventFlowSpecificationData {
	BluetoothConnectionHandle connectionHandle;
	uint8_t flags;
	uint8_t flowDirection;
	uint8_t serviceType;
	uint32_t tokenRate;
	uint32_t tokenBucketSize;
	uint32_t peakBandwidth;
	uint32_t accessLatency;
};
#endif

/* HCI Event Flush Occurred Results. */
struct BluetoothHCIEventFlushOccurredResults {
	BluetoothConnectionHandle connectionHandle;
};

/* HCI Event Hardware Error Results. */
struct BluetoothHCIEventHardwareErrorResults {
	BluetoothHCIStatus error;
};

/* HCI Event LE Connection Complete Results. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothHCIEventLEConnectionCompleteResults {
	BluetoothConnectionHandle connectionHandle;
	BluetoothRole role;
	uint8_t peerAddressType;
	BluetoothDeviceAddress peerAddress;
	uint16_t connInterval;
	uint16_t connLatency;
	uint16_t supervisionTimeout;
	uint8_t masterClockAccuracy;
} __attribute__((packed));
#endif

/* HCI Event LE Long Term Key Request Results. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothHCIEventLELongTermKeyRequestResults {
	BluetoothConnectionHandle connectionHandle;
	uint8_t randomNumber[8];
	uint16_t ediv;
};
#endif

/* HCI Event LE Meta Results. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothHCIEventLEMetaResults {
	uint8_t length;
	uint8_t data[255];
};
#endif

/* Key. */
struct BluetoothKey {
	uint8_t data[16];
};

/* HCI Event Link Key Notification Results. */
struct BluetoothHCIEventLinkKeyNotificationResults {
	BluetoothDeviceAddress deviceAddress;
	BluetoothKey linkKey;
	BluetoothKeyType keyType;
};

/* HCI Event Master Link Key Complete Results. */
struct BluetoothHCIEventMasterLinkKeyCompleteResults {
	BluetoothConnectionHandle connectionHandle;
	BluetoothKeyFlag keyFlag;
};

/* HCI Event Max Slots Change Results. */
struct BluetoothHCIEventMaxSlotsChangeResults {
	BluetoothConnectionHandle connectionHandle;
	BluetoothMaxSlots maxSlots;
};

/* HCI Event Mode Change Results. */
struct BluetoothHCIEventModeChangeResults {
	BluetoothConnectionHandle connectionHandle;
	BluetoothHCIConnectionMode mode;
	BluetoothHCIModeInterval modeInterval;
};

/* HCI Event Page Scan Mode Change Results. */
struct BluetoothHCIEventPageScanModeChangeResults {
	BluetoothDeviceAddress deviceAddress;
	BluetoothPageScanMode pageScanMode;
};

/* HCI Event Page Scan Repetition Mode Change Results. */
struct BluetoothHCIEventPageScanRepetitionModeChangeResults {
	BluetoothDeviceAddress deviceAddress;
	BluetoothPageScanRepetitionMode pageScanRepetitionMode;
};

/* HCI Quality Of Service Setup Params. */
struct BluetoothHCIQualityOfServiceSetupParams {
	uint8_t flags;
	uint8_t serviceType;
	uint32_t tokenRate;
	uint32_t peakBandwidth;
	uint32_t latency;
	uint32_t delayVariation;
};

/* HCI Event Qo S Setup Complete Results. */
struct BluetoothHCIEventQoSSetupCompleteResults {
	BluetoothConnectionHandle connectionHandle;
	BluetoothHCIQualityOfServiceSetupParams setupParams;
};

/* HCI Event Qo S Violation Results. */
struct BluetoothHCIEventQoSViolationResults {
	BluetoothConnectionHandle connectionHandle;
};

/* HCI Event Read Clock Offset Results. */
struct BluetoothHCIEventReadClockOffsetResults {
	BluetoothConnectionHandle connectionHandle;
	BluetoothClockOffset clockOffset;
};

/* HCI Extended Features Info. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
struct BluetoothHCIExtendedFeaturesInfo {
	BluetoothHCIPageNumber page;
	BluetoothHCIPageNumber maxPage;
	uint8_t data[8];
};
#endif

/* HCI Event Read Extended Features Results. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
struct BluetoothHCIEventReadExtendedFeaturesResults {
	BluetoothConnectionHandle connectionHandle;
	BluetoothHCIExtendedFeaturesInfo supportedFeaturesInfo;
};
#endif

/* HCI Supported Features. */
struct BluetoothHCISupportedFeatures {
	uint8_t data[8];
};

/* HCI Event Read Remote Extended Features Results. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
struct BluetoothHCIEventReadRemoteExtendedFeaturesResults {
	BluetoothHCIStatus error;
	BluetoothConnectionHandle connectionHandle;
	BluetoothHCIPageNumber page;
	BluetoothHCIPageNumber maxPage;
	BluetoothHCISupportedFeatures lmpFeatures;
};
#endif

/* HCI Event Read Remote Supported Features Results. */
struct BluetoothHCIEventReadRemoteSupportedFeaturesResults {
	BluetoothHCIStatus error;
	BluetoothConnectionHandle connectionHandle;
	BluetoothHCISupportedFeatures lmpFeatures;
};

/* HCI Event Read Remote Version Info Results. */
struct BluetoothHCIEventReadRemoteVersionInfoResults {
	BluetoothConnectionHandle connectionHandle;
	BluetoothLMPVersion lmpVersion;
	BluetoothManufacturerName manufacturerName;
	BluetoothLMPSubversion lmpSubversion;
};

/* HCI Event Read Supported Features Results. */
struct BluetoothHCIEventReadSupportedFeaturesResults {
	BluetoothConnectionHandle connectionHandle;
	BluetoothHCISupportedFeatures supportedFeatures;
};

/* HCI Event Remote Name Request Results. */
struct BluetoothHCIEventRemoteNameRequestResults {
	BluetoothDeviceAddress deviceAddress;
	BluetoothDeviceName deviceName;
};

/* HCI Event Return Link Keys Results. */
struct BluetoothHCIEventReturnLinkKeysResults {
	uint8_t numLinkKeys;
	struct {
		BluetoothDeviceAddress deviceAddress;
		BluetoothKey linkKey;
	} linkKeys[1];
};

/* HCI Event Role Change Results. */
struct BluetoothHCIEventRoleChangeResults {
	BluetoothConnectionHandle connectionHandle;
	BluetoothDeviceAddress deviceAddress;
	BluetoothRole role;
};

/* HCI Event Simple Pairing Complete Results. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
struct BluetoothHCIEventSimplePairingCompleteResults {
	BluetoothDeviceAddress deviceAddress;
};
#endif

/* HCI Event Sniff Subrating Results. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothHCIEventSniffSubratingResults {
	BluetoothConnectionHandle connectionHandle;
	uint16_t maxTransmitLatency;
	uint16_t maxReceiveLatency;
	uint16_t minRemoteTimeout;
	uint16_t minLocalTimeout;
};
#endif

/* HCI Event Synchronous Connection Changed Results. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothHCIEventSynchronousConnectionChangedResults {
	BluetoothConnectionHandle connectionHandle;
	uint8_t transmissionInterval;
	uint8_t retransmissionWindow;
	uint16_t receivePacketLength;
	uint16_t transmitPacketLength;
};
#endif

/* HCI Event Synchronous Connection Complete Results. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothHCIEventSynchronousConnectionCompleteResults {
	BluetoothConnectionHandle connectionHandle;
	BluetoothDeviceAddress deviceAddress;
	BluetoothLinkType linkType;
	uint8_t transmissionInterval;
	uint8_t retransmissionWindow;
	uint16_t receivePacketLength;
	uint16_t transmitPacketLength;
	BluetoothAirMode airMode;
};
#endif

/* HCI Event Vendor Specific Results. */
struct BluetoothHCIEventVendorSpecificResults {
	uint8_t length;
	uint8_t data[255];
};

/* HCI Extended Inquiry Response. */
struct BluetoothHCIExtendedInquiryResponse {
	uint8_t data[240];
};

/* HCI Extended Inquiry Result. */
struct BluetoothHCIExtendedInquiryResult {
	uint8_t numberOfReponses;
	BluetoothDeviceAddress deviceAddress;
	BluetoothPageScanRepetitionMode pageScanRepetitionMode;
	uint8_t reserved;
	BluetoothClassOfDevice classOfDevice;
	BluetoothClockOffset clockOffset;
	BluetoothHCIRSSIValue RSSIValue;
	BluetoothHCIExtendedInquiryResponse extendedInquiryResponse;
};

/* HCI Failed Contact Info. */
struct BluetoothHCIFailedContactInfo {
	BluetoothHCIFailedContactCount count;
	BluetoothConnectionHandle handle;
};

/* HCI Inquiry Result. */
struct BluetoothHCIInquiryResult {
	BluetoothDeviceAddress deviceAddress;
	BluetoothPageScanRepetitionMode pageScanRepetitionMode;
	BluetoothPageScanPeriodMode pageScanPeriodMode;
	BluetoothPageScanMode pageScanMode;
	BluetoothClassOfDevice classOfDevice;
	BluetoothClockOffset clockOffset;
};

/* HCI Inquiry Results. */
struct BluetoothHCIInquiryResults {
	BluetoothHCIInquiryResult results[50];
	uint32_t count;
};

/* HCI Inquiry With RSSI Result. */
struct BluetoothHCIInquiryWithRSSIResult {
	BluetoothDeviceAddress deviceAddress;
	BluetoothPageScanRepetitionMode pageScanRepetitionMode;
	uint8_t reserved;
	BluetoothClassOfDevice classOfDevice;
	BluetoothClockOffset clockOffset;
	BluetoothHCIRSSIValue RSSIValue;
};

/* HCI Inquiry With RSSI Results. */
struct BluetoothHCIInquiryWithRSSIResults {
	BluetoothHCIInquiryWithRSSIResult results[50];
	uint32_t count;
};

/* HCILE Buffer Size. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothHCILEBufferSize {
	BluetoothHCIACLDataByteCount ACLDataPacketLength;
	uint8_t totalNumACLDataPackets;
};
#endif

/* HCI Link Policy Settings Info. */
struct BluetoothHCILinkPolicySettingsInfo {
	BluetoothHCILinkPolicySettings settings;
	BluetoothConnectionHandle handle;
};

/* HCI Link Quality Info. */
struct BluetoothHCILinkQualityInfo {
	BluetoothConnectionHandle handle;
	BluetoothHCILinkQuality qualityValue;
};

/* HCI Link Supervision Timeout. */
struct BluetoothHCILinkSupervisionTimeout {
	BluetoothConnectionHandle handle;
	uint16_t timeout;
};

/* HCIRSSI Info. */
struct BluetoothHCIRSSIInfo {
	BluetoothConnectionHandle handle;
	BluetoothHCIRSSIValue RSSIValue;
};

/* HCI Read Extended Inquiry Response Results. */
struct BluetoothHCIReadExtendedInquiryResponseResults {
	BluetoothHCIFECRequired outFECRequired;
	BluetoothHCIExtendedInquiryResponse extendedInquiryResponse;
};

/* HCI Read LMP Handle Results. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothHCIReadLMPHandleResults {
	BluetoothConnectionHandle handle;
	BluetoothLMPHandle lmp_handle;
	uint32_t reserved;
};
#endif

/* HCI Simple Pairing OOB Data. */
struct BluetoothHCISimplePairingOOBData {
	uint8_t data[16];
};

/* HCI Read Local OOB Data Results. */
struct BluetoothHCIReadLocalOOBDataResults {
	BluetoothHCISimplePairingOOBData hash;
	BluetoothHCISimplePairingOOBData randomizer;
};

/* HCI Request Callback Info. */
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
struct BluetoothHCIRequestCallbackInfo {
	void *userCallback;
	void *userRefCon;
	void *internalRefCon;
	void *asyncIDRefCon;
	void *reserved;
};
#elif MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
struct BluetoothHCIRequestCallbackInfo {
	uint64_t userCallback;
	uint64_t userRefCon;
	uint64_t internalRefCon;
	uint64_t asyncIDRefCon;
	uint64_t reserved;
};
#endif

/* HCI Request Notification Info. */
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
struct BluetoothHCIRequestNotificationInfo {
	BluetoothHCIRequestID HCIRequestID;
	void *refCon;
	void *reserved1;
	BluetoothHCIEventCode eventCode;
	BluetoothHCIEventStatus eventStatus;
	BluetoothHCIStatus status;
	uint8_t reserved2;
	BluetoothHCICommandOpCode opCode;
	uint32_t dataSize;
	void *data;
};
#endif

/* HCI Role Info. */
struct BluetoothHCIRoleInfo {
	uint8_t role;
	BluetoothConnectionHandle handle;
};

/* HCI Scan Activity. */
struct BluetoothHCIScanActivity {
	uint16_t scanInterval;
	uint16_t scanWindow;
};

/* HCI Setup Synchronous Connection Params. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothHCISetupSynchronousConnectionParams {
	BluetoothHCITransmitBandwidth transmitBandwidth;
	BluetoothHCIReceiveBandwidth receiveBandwidth;
	BluetoothHCIMaxLatency maxLatency;
	BluetoothHCIVoiceSetting voiceSetting;
	BluetoothHCIRetransmissionEffort retransmissionEffort;
	BluetoothPacketType packetType;
};
#endif

/* HCI Stored Link Keys Info. */
struct BluetoothHCIStoredLinkKeysInfo {
	uint16_t numLinkKeysRead;
	uint16_t maxNumLinkKeysAllowedInDevice;
};

/* HCI Supported Commands. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothHCISupportedCommands {
	uint8_t data[64];
};
#endif

/* HCI Transmit Power Level Info. */
struct BluetoothHCITransmitPowerLevelInfo {
	BluetoothConnectionHandle handle;
	BluetoothHCITransmitPowerLevel level;
};

/* HCI Version Info. */
struct BluetoothHCIVersionInfo {
	BluetoothManufacturerName manufacturerName;
	BluetoothLMPVersion lmpVersion;
	BluetoothLMPSubversion lmpSubVersion;
	uint8_t hciVersion;
	uint16_t hciRevision;
};

/* IO Capability Response. */
struct BluetoothIOCapabilityResponse {
	BluetoothDeviceAddress deviceAddress;
	BluetoothIOCapability ioCapability;
	BluetoothOOBDataPresence OOBDataPresence;
	BluetoothAuthenticationRequirements authenticationRequirements;
};

/* Keypress Notification. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
struct BluetoothKeypressNotification {
	BluetoothDeviceAddress deviceAddress;
	BluetoothKeypressNotificationType notificationType;
};
#endif

/* L2CAP Quality Of Service Options. */
struct BluetoothL2CAPQualityOfServiceOptions {
	uint8_t flags;
	uint8_t serviceType;
	uint32_t tokenRate;
	uint32_t tokenBucketSize;
	uint32_t peakBandwidth;
	uint32_t latency;
	uint32_t delayVariation;
};

/* L2CAP Retransmission And Flow Control Options. */
struct BluetoothL2CAPRetransmissionAndFlowControlOptions {
	uint8_t flags;
	uint8_t txWindowSize;
	uint8_t maxTransmit;
	uint16_t retransmissionTimeout;
	uint16_t monitorTimeout;
	uint16_t maxPDUPayloadSize;
};

/* PIN Code. */
struct BluetoothPINCode {
	uint8_t data[16];
};

/* Read Clock Info. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothReadClockInfo {
	BluetoothConnectionHandle handle;
	uint32_t clock;
	uint16_t accuracy;
};
#endif

/* Remote Host Supported Features Notification. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothRemoteHostSupportedFeaturesNotification {
	BluetoothDeviceAddress deviceAddress;
	BluetoothHCISupportedFeatures hostSupportedFeatures;
};
#endif

/* Set Event Mask. */
struct BluetoothSetEventMask {
	uint8_t data[8];
};

/* Synchronous Connection Info. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothSynchronousConnectionInfo {
	BluetoothHCITransmitBandwidth transmitBandWidth;
	BluetoothHCIReceiveBandwidth receiveBandWidth;
	BluetoothHCIMaxLatency maxLatency;
	BluetoothHCIVoiceSetting voiceSetting;
	BluetoothHCIRetransmissionEffort retransmissionEffort;
	BluetoothPacketType packetType;
};
#endif

/* Transport Info. */
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
struct BluetoothTransportInfo {
	uint32_t productID;
	uint32_t vendorID;
	uint32_t type;
	char productName[25];
	char vendorName[25];
};
#elif MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
struct BluetoothTransportInfo {
	uint32_t productID;
	uint32_t vendorID;
	uint32_t type;
	char productName[25];
	char vendorName[25];
	uint64_t totalDataBytesSent;
	uint64_t totalSCOBytesSent;
	uint64_t totalDataBytesReceived;
	uint64_t totalSCOBytesReceived;
};
#endif

/* User Confirmation Request. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
struct BluetoothUserConfirmationRequest {
	BluetoothDeviceAddress deviceAddress;
	BluetoothNumericValue numericValue;
};
#endif

/* User Passkey Notification. */
struct BluetoothUserPasskeyNotification {
	BluetoothDeviceAddress deviceAddress;
	BluetoothPasskey passkey;
};
/* The bits of an HCI event mask. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#define kBluetoothHCIEventMaskLEDefault64Bit 0x000000000000001FLL
#define kBluetoothHCIInquiryResultsMaxResults 50
#define kBluetoothHCIEventMaskEncryptionChangeEvent 0x0000000000000080LL
#endif
#define kBluetoothHCIEventMaskFlowSpecificationCompleteEvent 0x0000000100000000LL
#define kBluetoothHCIEventMaskInquiryResultWithRSSIEvent 0x0000000200000000LL
#define kBluetoothHCIEventMaskReadRemoteExtendedFeaturesCompleteEvent 0x0000000400000000LL
#define kBluetoothHCIEventMaskSynchronousConnectionCompleteEvent 0x0000080000000000LL
#define kBluetoothHCIEventMaskSynchronousConnectionChangedEvent 0x0000100000000000LL
#define kBluetoothHCIEventMaskDefault64Bit 0x00001FFFFFFFFFFFLL
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#define kBluetoothHCIEventMaskSniffSubratingEvent 0x0000200000000000LL
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
#define kBluetoothHCIEventMaskSniffSubstrateEvent 0x0000200000000000LL
#endif
#define kBluetoothHCIEventMaskExtendedInquiryResultEvent 0x0000400000000000LL
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#define kBluetoothHCIEventMaskEncryptionKeyRefreshCompleteEvent 0x0000800000000000LL
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#define kBluetoothHCIEventMaskIOCapabilityRequestEvent 0x0001000000000000LL
#define kBluetoothHCIEventMaskIOCapabilityRequestReplyEvent 0x0002000000000000LL
#define kBluetoothHCIEventMaskUserConfirmationRequestEvent 0x0004000000000000LL
#define kBluetoothHCIEventMaskUserPasskeyRequestEvent 0x0008000000000000LL
#define kBluetoothHCIEventMaskRemoteOOBDataRequestEvent 0x0010000000000000LL
#define kBluetoothHCIEventMaskSimplePairingCompleteEvent 0x0020000000000000LL
#endif
#define kBluetoothHCIEventMaskLinkSupervisionTimeoutChangedEvent 0x0080000000000000LL
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#define kBluetoothHCIEvnetMaskLinkSupervisionTimeoutChangedEvent 0x0080000000000000LL
#endif
#define kBluetoothHCIEventMaskEnhancedFlushCompleteEvent 0x0100000000000000LL
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#define kBluetoothHCIEvnetMaskEnhancedFlushCompleteEvent 0x0100000000000000LL
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#define kBluetoothHCIEventMaskUserPasskeyNotificationEvent 0x0400000000000000LL
#define kBluetoothHCIEventMaskKeypressNotificationEvent 0x0800000000000000LL
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#define kBluetoothHCIEventMaskRemoteHostSupportedFeaturesNotificationEvent 0x1000000000000000LL
#define kBluetoothHCIEventMaskLEMetaEvent 0x2000000000000000LL
#endif
#define kBluetoothHCIEventMaskAll64Bit 0xFFFFFFFFFFFFFFFFLL

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The limits of the LE security manager protocol. */
#define kBluetoothLESMPTimeout 30
#define kBluetoothLESMPMinEncryptionKeySize 7
#define kBluetoothLESMPMaxEncryptionKeySize 16
#endif

/*
 * Get the major device class from the class of device value inCOD.
 */
#define BluetoothGetDeviceClassMajor(inCOD) ( (inCOD & 0x00001F00) >> 8 )

/*
 * Get the minor device class from the class of device value inCOD.
 */
#define BluetoothGetDeviceClassMinor(inCOD) ( (inCOD & 0x000000FC) >> 2 )

/*
 * Get the major service class from the class of device value inCOD.
 */
#define BluetoothGetServiceClassMajor(inCOD) ( (inCOD & 0x00FFE000) >> 13 )

/*
 * Make a class of device value from a major service class, a major
 * device class and a minor device class.
 */
#define BluetoothMakeClassOfDevice(inServiceClassMajor, inDeviceClassMajor, inDeviceClassMinor) \
	((((inServiceClassMajor) << 13) & 0x00FFE000) | (((inDeviceClassMajor) << 8) & 0x00001F00) | \
	 (((inDeviceClassMinor) << 2) & 0x000000FC))

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/*
 * Get the first minor class field (bits 4 and 5) of a peripheral.
 */
#define BluetoothCoDMinorPeripheral1(minorClass) ((minorClass) & 0x30)

/*
 * Get the second minor class field (bits 0 to 3) of a peripheral.
 */
#define BluetoothCoDMinorPeripheral2(minorClass) ((minorClass) & 0x0F)
#endif

/*
 * Convert a time in seconds to baseband slots (0.625 ms each).
 */
#define BluetoothGetSlotsFromSeconds(inSeconds) ((inSeconds) / .000625)

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/*
 * Convert a number of baseband slots (0.625 ms each) to seconds.
 */
#define BluetoothGetSecondsFromSlots(inSlots) ((inSlots) * .000625)
#endif

/*
 * Make an HCI command opcode from a command group (OGF) and a command
 * (OCF).
 */
#define BluetoothHCIMakeCommandOpCode(GROUP, CMD) ((((GROUP) & 0x003F) << 10) | ((CMD) & 0x03FF))

/*
 * Make an HCI command opcode in little-endian byte order.
 */
#define BluetoothHCIMakeCommandOpCodeEndianSwap(GROUP, CMD) \
	CFSwapInt16HostToLittle(BluetoothHCIMakeCommandOpCode(GROUP, CMD))

/*
 * Make an HCI command opcode in host byte order from a little-endian
 * value.
 */
#define BluetoothHCIMakeCommandOpCodeHostOrder(GROUP, CMD) \
	OSSwapLittleToHostConstInt16((((GROUP) & 0x003F) << 10) | ((CMD) & 0x03FF))

/*
 * Get the command group (OGF) of an HCI command opcode.
 */
#define BluetoothHCIExtractCommandOpCodeGroup(OPCODE) (((OPCODE) >> 10) & 0x003F)

/*
 * Get the command (OCF) of an HCI command opcode.
 */
#define BluetoothHCIExtractCommandOpCodeCommand(OPCODE) ((OPCODE) & 0x03FF)

#undef _RETRO_BT_U8
#undef _RETRO_BT_U16
#undef _RETRO_BT_U32
#undef _RETRO_BT_U64

#ifdef __cplusplus
}
#endif

#endif /* __IOBLUETOOTH_BLUETOOTH_H__ */
