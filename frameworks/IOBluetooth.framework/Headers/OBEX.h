/*
 * OBEX.h: the types, constants and header functions of the Object
 * Exchange (OBEX) protocol, and the C interface of an OBEX session.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation and the IrDA
 * OBEX specification.
 */
#ifndef __IOBLUETOOTH_OBEX_H__
#define __IOBLUETOOTH_OBEX_H__

#include <AvailabilityMacros.h>
#include <stddef.h>
#include <stdint.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef int32_t OBEXError;
typedef UInt8 OBEXHeaderIdentifier;
typedef UInt8 OBEXVersion;
typedef UInt8 OBEXFlags;
typedef UInt8 OBEXOpCode;
typedef UInt8 OBEXConstants;
typedef UInt16 OBEXMaxPacketLength;

/* An OBEX session of the C interface. */
typedef struct OpaqueOBEXSessionRef *OBEXSessionRef;

/* The OBEX error codes. */
enum {
	kOBEXErrorRangeMin = -21850,
	kOBEXErrorRangeMax = -21899,
	kOBEXSuccess = 0,
	kOBEXGeneralError = -21850,
	kOBEXNoResourcesError = -21851,
	kOBEXUnsupportedError = -21852,
	kOBEXInternalError = -21853,
	kOBEXBadArgumentError = -21854,
	kOBEXTimeoutError = -21855,
	kOBEXBadRequestError = -21856,
	kOBEXCancelledError = -21857,
	kOBEXForbiddenError = -21858,
	kOBEXUnauthorizedError = -21859,
	kOBEXNotAcceptableError = -21860,
	kOBEXConflictError = -21861,
	kOBEXMethodNotAllowedError = -21862,
	kOBEXNotFoundError = -21863,
	kOBEXNotImplementedError = -21864,
	kOBEXPreconditionFailedError = -21865,
	kOBEXSessionBusyError = -21875,
	kOBEXSessionNotConnectedError = -21876,
	kOBEXSessionBadRequestError = -21877,
	kOBEXSessionBadResponseError = -21878,
	kOBEXSessionNoTransportError = -21879,
	kOBEXSessionTransportDiedError = -21880,
	kOBEXSessionTimeoutError = -21881,
	kOBEXSessionAlreadyConnectedError = -21882
};

/* The OBEX header identifiers. */
enum {
	kOBEXHeaderIDName = 0x01,
	kOBEXHeaderIDDescription = 0x05,
	kOBEXHeaderIDReservedRangeStart = 0x10,
	kOBEXHeaderIDReservedRangeEnd = 0x2F,
	kOBEXHeaderIDUserDefinedRangeStart = 0x30,
	kOBEXHeaderIDUserDefinedRangeEnd = 0x3F,
	kOBEXHeaderIDType = 0x42,
	kOBEXHeaderIDTimeISO = 0x44,
	kOBEXHeaderIDTarget = 0x46,
	kOBEXHeaderIDHTTP = 0x47,
	kOBEXHeaderIDBody = 0x48,
	kOBEXHeaderIDEndOfBody = 0x49,
	kOBEXHeaderIDWho = 0x4A,
	kOBEXHeaderIDAppParameters = 0x4C,
	kOBEXHeaderIDAuthorizationChallenge = 0x4D,
	kOBEXHeaderIDAuthorizationResponse = 0x4E,
	kOBEXHeaderIDObjectClass = 0x4F,
	kOBEXHeaderIDCount = 0xC0,
	kOBEXHeaderIDLength = 0xC3,
	kOBEXHeaderIDTime4Byte = 0xC4,
	kOBEXHeaderIDConnectionID = 0xCB
};

/* The OBEX operation codes. */
enum {
	kOBEXOpCodeReserved = 0x04,
	kOBEXOpCodeConnect = 0x80,
	kOBEXOpCodeDisconnect = 0x81,
	kOBEXOpCodePut = 0x02,
	kOBEXOpCodePutWithHighBitSet = 0x82,
	kOBEXOpCodeGet = 0x03,
	kOBEXOpCodeGetWithHighBitSet = 0x83,
	kOBEXOpCodeReservedWithHighBitSet = 0x84,
	kOBEXOpCodeSetPath = 0x85,
	kOBEXOpCodeAbort = 0xFF,
	kOBEXOpCodeReservedRangeStart = 0x06,
	kOBEXOpCodeReservedRangeEnd = 0x0F,
	kOBEXOpCodeUserDefinedStart = 0x10,
	kOBEXOpCodeUserDefinedEnd = 0x1F
};

/* The OBEX response codes, without and with the final bit. */
enum {
	kOBEXResponseCodeContinue = 0x10,
	kOBEXResponseCodeContinueWithFinalBit = 0x90,
	kOBEXResponseCodeSuccess = 0x20,
	kOBEXResponseCodeSuccessWithFinalBit = 0xA0,
	kOBEXResponseCodeCreated = 0x21,
	kOBEXResponseCodeCreatedWithFinalBit = 0xA1,
	kOBEXResponseCodeAccepted = 0x22,
	kOBEXResponseCodeAcceptedWithFinalBit = 0xA2,
	kOBEXResponseCodeNonAuthoritativeInfo = 0x23,
	kOBEXResponseCodeNonAuthoritativeInfoWithFinalBit = 0xA3,
	kOBEXResponseCodeNoContent = 0x24,
	kOBEXResponseCodeNoContentWithFinalBit = 0xA4,
	kOBEXResponseCodeResetContent = 0x25,
	kOBEXResponseCodeResetContentWithFinalBit = 0xA5,
	kOBEXResponseCodePartialContent = 0x26,
	kOBEXResponseCodePartialContentWithFinalBit = 0xA6,
	kOBEXResponseCodeMultipleChoices = 0x30,
	kOBEXResponseCodeMultipleChoicesWithFinalBit = 0xB0,
	kOBEXResponseCodeMovedPermanently = 0x31,
	kOBEXResponseCodeMovedPermanentlyWithFinalBit = 0xB1,
	kOBEXResponseCodeMovedTemporarily = 0x32,
	kOBEXResponseCodeMovedTemporarilyWithFinalBit = 0xB2,
	kOBEXResponseCodeSeeOther = 0x33,
	kOBEXResponseCodeSeeOtherWithFinalBit = 0xB3,
	kOBEXResponseCodeNotModified = 0x34,
	kOBEXResponseCodeNotModifiedWithFinalBit = 0xB4,
	kOBEXResponseCodeUseProxy = 0x35,
	kOBEXResponseCodeUseProxyWithFinalBit = 0xB5,
	kOBEXResponseCodeBadRequest = 0x40,
	kOBEXResponseCodeBadRequestWithFinalBit = 0xC0,
	kOBEXResponseCodeUnauthorized = 0x41,
	kOBEXResponseCodeUnauthorizedWithFinalBit = 0xC1,
	kOBEXResponseCodePaymentRequired = 0x42,
	kOBEXResponseCodePaymentRequiredWithFinalBit = 0xC2,
	kOBEXResponseCodeForbidden = 0x43,
	kOBEXResponseCodeForbiddenWithFinalBit = 0xC3,
	kOBEXResponseCodeNotFound = 0x44,
	kOBEXResponseCodeNotFoundWithFinalBit = 0xC4,
	kOBEXResponseCodeMethodNotAllowed = 0x45,
	kOBEXResponseCodeMethodNotAllowedWithFinalBit = 0xC5,
	kOBEXResponseCodeNotAcceptable = 0x46,
	kOBEXResponseCodeNotAcceptableWithFinalBit = 0xC6,
	kOBEXResponseCodeProxyAuthenticationRequired = 0x47,
	kOBEXResponseCodeProxyAuthenticationRequiredWithFinalBit = 0xC7,
	kOBEXResponseCodeRequestTimeOut = 0x48,
	kOBEXResponseCodeRequestTimeOutWithFinalBit = 0xC8,
	kOBEXResponseCodeConflict = 0x49,
	kOBEXResponseCodeConflictWithFinalBit = 0xC9,
	kOBEXResponseCodeGone = 0x4A,
	kOBEXResponseCodeGoneWithFinalBit = 0xCA,
	kOBEXResponseCodeLengthRequired = 0x4B,
	kOBEXResponseCodeLengthRequiredWithFinalBit = 0xCB,
	kOBEXResponseCodePreconditionFailed = 0x4C,
	kOBEXResponseCodePreconditionFailedWithFinalBit = 0xCC,
	kOBEXResponseCodeRequestedEntityTooLarge = 0x4D,
	kOBEXResponseCodeRequestedEntityTooLargeWithFinalBit = 0xCD,
	kOBEXResponseCodeRequestURLTooLarge = 0x4E,
	kOBEXResponseCodeRequestURLTooLargeWithFinalBit = 0xCE,
	kOBEXResponseCodeUnsupportedMediaType = 0x4F,
	kOBEXResponseCodeUnsupportedMediaTypeWithFinalBit = 0xCF,
	kOBEXResponseCodeInternalServerError = 0x50,
	kOBEXResponseCodeInternalServerErrorWithFinalBit = 0xD0,
	kOBEXResponseCodeNotImplemented = 0x51,
	kOBEXResponseCodeNotImplementedWithFinalBit = 0xD1,
	kOBEXResponseCodeBadGateway = 0x52,
	kOBEXResponseCodeBadGatewayWithFinalBit = 0xD2,
	kOBEXResponseCodeServiceUnavailable = 0x53,
	kOBEXResponseCodeServiceUnavailableWithFinalBit = 0xD3,
	kOBEXResponseCodeGatewayTimeout = 0x54,
	kOBEXResponseCodeGatewayTimeoutWithFinalBit = 0xD4,
	kOBEXResponseCodeHTTPVersionNotSupported = 0x55,
	kOBEXResponseCodeHTTPVersionNotSupportedWithFinalBit = 0xD5,
	kOBEXResponseCodeDatabaseFull = 0x60,
	kOBEXResponseCodeDatabaseFullWithFinalBit = 0xE0,
	kOBEXResponseCodeDatabaseLocked = 0x61,
	kOBEXResponseCodeDatabaseLockedWithFinalBit = 0xE1
};

/* The OBEX version of this implementation. */
enum {
	kOBEXVersion10 = 0x10
};

/* The keys of the header dictionaries of OBEXGetHeaders and OBEXHeadersToBytes. */
extern const CFStringRef kOBEXHeaderIDKeyName;
extern const CFStringRef kOBEXHeaderIDKeyType;
extern const CFStringRef kOBEXHeaderIDKeyDescription;
extern const CFStringRef kOBEXHeaderIDKeyTimeISO;
extern const CFStringRef kOBEXHeaderIDKeyTime4Byte;
extern const CFStringRef kOBEXHeaderIDKeyTarget;
extern const CFStringRef kOBEXHeaderIDKeyHTTP;
extern const CFStringRef kOBEXHeaderIDKeyBody;
extern const CFStringRef kOBEXHeaderIDKeyEndOfBody;
extern const CFStringRef kOBEXHeaderIDKeyWho;
extern const CFStringRef kOBEXHeaderIDKeyAppParameters;
extern const CFStringRef kOBEXHeaderIDKeyAuthorizationChallenge;
extern const CFStringRef kOBEXHeaderIDKeyAuthorizationResponse;
extern const CFStringRef kOBEXHeaderIDKeyObjectClass;
extern const CFStringRef kOBEXHeaderIDKeyCount;
extern const CFStringRef kOBEXHeaderIDKeyLength;
extern const CFStringRef kOBEXHeaderIDKeyConnectionID;
extern const CFStringRef kOBEXHeaderIDKeyUnknownUnicodeText;
extern const CFStringRef kOBEXHeaderIDKeyUnknownByteSequence;
extern const CFStringRef kOBEXHeaderIDKeyUnknown1ByteQuantity;
extern const CFStringRef kOBEXHeaderIDKeyUnknown4ByteQuantity;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern const CFStringRef kOBEXHeaderIDKeyByteSequence;
extern const CFStringRef kOBEXHeaderIDKeyUserDefined;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern const CFStringRef kOBEXHeaderIDKeyImgHandle;
extern const CFStringRef kOBEXHeaderIDKeyImgDescriptor;
#endif

/* Make a dictionary from the headers of a packet, and a packet from a dictionary. */
extern CFDictionaryRef OBEXGetHeaders(const void *inData, size_t inDataSize);
extern CFMutableDataRef OBEXHeadersToBytes(CFDictionaryRef dictionaryOfHeaders);

/* Add a header to a header dictionary. */
extern OBEXError OBEXAddNameHeader(CFStringRef name, CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddDescriptionHeader(CFStringRef description, CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddCountHeader(uint32_t count, CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddTime4ByteHeader(uint32_t time4Byte, CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddLengthHeader(uint32_t length, CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddTypeHeader(CFStringRef type, CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddTimeISOHeader(const void *inHeaderData, uint32_t inHeaderDataLength,
                                      CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddTargetHeader(const void *inHeaderData, uint32_t inHeaderDataLength,
                                     CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddHTTPHeader(const void *inHeaderData, uint32_t inHeaderDataLength,
                                   CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddBodyHeader(const void *inHeaderData, uint32_t inHeaderDataLength, Boolean isEndOfBody,
                                   CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddWhoHeader(const void *inHeaderData, uint32_t inHeaderDataLength,
                                  CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddConnectionIDHeader(const void *inHeaderData, uint32_t inHeaderDataLength,
                                           CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddAuthorizationChallengeHeader(const void *inHeaderData, uint32_t inHeaderDataLength,
                                                     CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddObjectClassHeader(const void *inHeaderData, uint32_t inHeaderDataLength,
                                          CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddByteSequenceHeader(const void *inHeaderData, uint32_t inHeaderDataLength,
                                           CFMutableDictionaryRef dictRef);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern OBEXError OBEXAddApplicationParameterHeader(const void *inHeaderData, uint32_t inHeaderDataLength,
                                                   CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddAuthorizationResponseHeader(const void *inHeaderData, uint32_t inHeaderDataLength,
                                                    CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddUserDefinedHeader(const void *inHeaderData, uint32_t inHeaderDataLength,
                                          CFMutableDictionaryRef dictRef);
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
extern OBEXError OBEXAddImageHandleHeader(CFStringRef type, CFMutableDictionaryRef dictRef);
extern OBEXError OBEXAddImageDescriptorHeader(const void *inHeaderData, uint32_t inHeaderDataLength,
                                              CFMutableDictionaryRef dictRef);
#endif

/* Make a vCard (text/x-vcard) from the given fields. Each field is a
   byte string and its length; give NULL and 0 for a field that is not
   used. The caller releases the result. */
extern CFDataRef OBEXCreateVCard(const void *inNameCharset, uint32_t inNameCharsetLength,
	const void *inFirstName, uint32_t inFirstNameLength, const void *inLastName, uint32_t inLastNameLength,
	const void *inFriendlyName, uint32_t inFriendlyNameLength, const void *inNameCharsetEncoded,
	uint32_t inNameCharsetEncodedLength, const void *inHomePhone, uint32_t inHomePhoneLength,
	const void *inWorkPhone, uint32_t inWorkPhoneLength, const void *inCellPhone, uint32_t inCellPhoneLength,
	const void *inFaxPhone, uint32_t inFaxPhoneLength, const void *inEMailAddress, uint32_t inEMailAddressLength,
	const void *inEMailAddressCharset, uint32_t inEMailAddressCharsetLength, const void *inOrganization,
	uint32_t inOrganizationLength, const void *inOrganizationCharset, uint32_t inOrganizationCharsetLength,
	const void *inTitle, uint32_t inTitleLength);

/* Make a vEvent (text/x-vcalendar) from the given fields. Each field is
   a string and its length; give NULL and 0 for a field that is not
   used. The caller releases the result. */
extern CFDataRef OBEXCreateVEvent(const char *inCharset, uint32_t inCharsetLength, const char *inEncoding,
	uint32_t inEncodingLength, const char *inEventStartDate, uint32_t inEventStartDateLength,
	const char *inEventEndDate, uint32_t inEventEndDateLength, const char *inAlarmDate, uint32_t inAlarmDateLength,
	const char *inCategory, uint32_t inCategoryLength, const char *inSummary, uint32_t inSummaryLength,
	const char *inLocation, uint32_t inLocationLength, const char *inXIRMCLUID, uint32_t inXIRMCLUIDLength);

/* The events of an OBEX session. */
typedef UInt32 OBEXSessionEventType;
enum {
	kOBEXSessionEventTypeConnectCommandResponseReceived = 0x4F434543,    /* 'OCEC' */
	kOBEXSessionEventTypeDisconnectCommandResponseReceived = 0x4F434544, /* 'OCED' */
	kOBEXSessionEventTypePutCommandResponseReceived = 0x4F434550,        /* 'OCEP' */
	kOBEXSessionEventTypeGetCommandResponseReceived = 0x4F434547,        /* 'OCEG' */
	kOBEXSessionEventTypeSetPathCommandResponseReceived = 0x4F434553,    /* 'OCES' */
	kOBEXSessionEventTypeAbortCommandResponseReceived = 0x4F434541,      /* 'OCEA' */
	kOBEXSessionEventTypeConnectCommandReceived = 0x4F534543,            /* 'OSEC' */
	kOBEXSessionEventTypeDisconnectCommandReceived = 0x4F534544,         /* 'OSED' */
	kOBEXSessionEventTypePutCommandReceived = 0x4F534550,                /* 'OSEP' */
	kOBEXSessionEventTypeGetCommandReceived = 0x4F534547,                /* 'OSEG' */
	kOBEXSessionEventTypeSetPathCommandReceived = 0x4F534553,            /* 'OSES' */
	kOBEXSessionEventTypeAbortCommandReceived = 0x4F534541,              /* 'OSEA' */
	kOBEXSessionEventTypeError = 0x4F474545                              /* 'OGEE' */
};

/* The data of the events: responses that a client gets. */
typedef struct OBEXConnectCommandResponseData {
	OBEXOpCode serverResponseOpCode;
	void *headerDataPtr;
	size_t headerDataLength;
	OBEXMaxPacketLength maxPacketSize;
	OBEXVersion version;
	OBEXFlags flags;
} OBEXConnectCommandResponseData;

typedef struct OBEXDisconnectCommandResponseData {
	OBEXOpCode serverResponseOpCode;
	void *headerDataPtr;
	size_t headerDataLength;
} OBEXDisconnectCommandResponseData;

typedef struct OBEXPutCommandResponseData {
	OBEXOpCode serverResponseOpCode;
	void *headerDataPtr;
	size_t headerDataLength;
} OBEXPutCommandResponseData;

typedef struct OBEXGetCommandResponseData {
	OBEXOpCode serverResponseOpCode;
	void *headerDataPtr;
	size_t headerDataLength;
} OBEXGetCommandResponseData;

typedef struct OBEXSetPathCommandResponseData {
	OBEXOpCode serverResponseOpCode;
	void *headerDataPtr;
	size_t headerDataLength;
	OBEXFlags flags;
	OBEXConstants constants;
} OBEXSetPathCommandResponseData;

typedef struct OBEXAbortCommandResponseData {
	OBEXOpCode serverResponseOpCode;
	void *headerDataPtr;
	size_t headerDataLength;
} OBEXAbortCommandResponseData;

/* The data of the events: commands that a server gets. */
typedef struct OBEXConnectCommandData {
	void *headerDataPtr;
	size_t headerDataLength;
	OBEXMaxPacketLength maxPacketSize;
	OBEXVersion version;
	OBEXFlags flags;
} OBEXConnectCommandData;

typedef struct OBEXDisconnectCommandData {
	void *headerDataPtr;
	size_t headerDataLength;
} OBEXDisconnectCommandData;

typedef struct OBEXPutCommandData {
	void *headerDataPtr;
	size_t headerDataLength;
	size_t bodyDataLeftToSend;
} OBEXPutCommandData;

typedef struct OBEXGetCommandData {
	void *headerDataPtr;
	size_t headerDataLength;
} OBEXGetCommandData;

typedef struct OBEXSetPathCommandData {
	void *headerDataPtr;
	size_t headerDataLength;
	OBEXFlags flags;
	OBEXConstants constants;
} OBEXSetPathCommandData;

typedef struct OBEXAbortCommandData {
	void *headerDataPtr;
	size_t headerDataLength;
} OBEXAbortCommandData;

typedef struct OBEXErrorData {
	OBEXError error;
	void *dataPtr;
	size_t dataLength;
} OBEXErrorData;

/* An event of an OBEX session. */
typedef struct OBEXSessionEvent {
	OBEXSessionEventType type;
	OBEXSessionRef session;
	void *refCon;
	Boolean isEndOfEventData;
	void *reserved1;
	void *reserved2;
	union {
		OBEXConnectCommandResponseData connectCommandResponseData;
		OBEXDisconnectCommandResponseData disconnectCommandResponseData;
		OBEXPutCommandResponseData putCommandResponseData;
		OBEXGetCommandResponseData getCommandResponseData;
		OBEXSetPathCommandResponseData setPathCommandResponseData;
		OBEXAbortCommandResponseData abortCommandResponseData;
		OBEXConnectCommandData connectCommandData;
		OBEXDisconnectCommandData disconnectCommandData;
		OBEXPutCommandData putCommandData;
		OBEXGetCommandData getCommandData;
		OBEXSetPathCommandData setPathCommandData;
		OBEXAbortCommandData abortCommandData;
		OBEXErrorData errorData;
	} u;
} OBEXSessionEvent;

typedef void (*OBEXSessionEventCallback)(const OBEXSessionEvent *event);

/* OBEX sessions. */
extern OBEXError OBEXSessionDelete(OBEXSessionRef inSessionRef);
extern OBEXError OBEXSessionHasOpenOBEXConnection(OBEXSessionRef inSessionRef, Boolean *outIsConnected);
extern OBEXError OBEXSessionGetMaxPacketLength(OBEXSessionRef inSessionRef, OBEXMaxPacketLength *outLength);
extern OBEXError OBEXSessionGetAvailableCommandPayloadLength(OBEXSessionRef inSessionRef, OBEXOpCode inOpCode,
                                                             OBEXMaxPacketLength *outLength);
extern OBEXError OBEXSessionGetAvailableCommandResponsePayloadLength(OBEXSessionRef inSessionRef,
                                                                     OBEXOpCode inOpCode,
                                                                     OBEXMaxPacketLength *outLength);

/* Client commands. */
extern OBEXError OBEXSessionConnect(OBEXSessionRef inSessionRef, OBEXFlags inFlags,
                                    OBEXMaxPacketLength inMaxPacketLength, void *inOptionalHeaders,
                                    size_t inOptionalHeadersLength, OBEXSessionEventCallback inCallback,
                                    void *inUserRefCon);
extern OBEXError OBEXSessionDisconnect(OBEXSessionRef inSessionRef, void *inOptionalHeaders,
                                       size_t inOptionalHeadersLength, OBEXSessionEventCallback inCallback,
                                       void *inUserRefCon);
extern OBEXError OBEXSessionPut(OBEXSessionRef inSessionRef, Boolean inIsFinalChunk, void *inHeadersData,
                                size_t inHeadersDataLength, void *inBodyData, size_t inBodyDataLength,
                                OBEXSessionEventCallback inCallback, void *inUserRefCon);
extern OBEXError OBEXSessionGet(OBEXSessionRef inSessionRef, Boolean inIsFinalChunk, void *inHeaders,
                                size_t inHeadersLength, OBEXSessionEventCallback inCallback, void *inUserRefCon);
extern OBEXError OBEXSessionAbort(OBEXSessionRef inSessionRef, void *inOptionalHeaders,
                                  size_t inOptionalHeadersLength, OBEXSessionEventCallback inCallback,
                                  void *inUserRefCon);
extern OBEXError OBEXSessionSetPath(OBEXSessionRef inSessionRef, OBEXFlags inFlags, OBEXConstants inConstants,
                                    void *inOptionalHeaders, size_t inOptionalHeadersLength,
                                    OBEXSessionEventCallback inCallback, void *inUserRefCon);

/* Server responses. */
extern OBEXError OBEXSessionConnectResponse(OBEXSessionRef inSessionRef, OBEXOpCode inResponseOpCode,
                                            OBEXFlags inFlags, OBEXMaxPacketLength inMaxPacketLength,
                                            void *inOptionalHeaders, size_t inOptionalHeadersLength,
                                            OBEXSessionEventCallback inCallback, void *inUserRefCon);
extern OBEXError OBEXSessionDisconnectResponse(OBEXSessionRef inSessionRef, OBEXOpCode inResponseOpCode,
                                               void *inOptionalHeaders, size_t inOptionalHeadersLength,
                                               OBEXSessionEventCallback inCallback, void *inUserRefCon);
extern OBEXError OBEXSessionGetResponse(OBEXSessionRef inSessionRef, OBEXOpCode inResponseOpCode,
                                        void *inOptionalHeaders, size_t inOptionalHeadersLength,
                                        OBEXSessionEventCallback inCallback, void *inUserRefCon);
extern OBEXError OBEXSessionPutResponse(OBEXSessionRef inSessionRef, OBEXOpCode inResponseOpCode,
                                        void *inOptionalHeaders, size_t inOptionalHeadersLength,
                                        OBEXSessionEventCallback inCallback, void *inUserRefCon);
extern OBEXError OBEXSessionAbortResponse(OBEXSessionRef inSessionRef, OBEXOpCode inResponseOpCode,
                                          void *inOptionalHeaders, size_t inOptionalHeadersLength,
                                          OBEXSessionEventCallback inCallback, void *inUserRefCon);
extern OBEXError OBEXSessionSetPathResponse(OBEXSessionRef inSessionRef, OBEXOpCode inResponseOpCode,
                                            void *inOptionalHeaders, size_t inOptionalHeadersLength,
                                            OBEXSessionEventCallback inCallback, void *inUserRefCon);
extern OBEXError OBEXSessionSetServerCallback(OBEXSessionRef inSessionRef, OBEXSessionEventCallback inCallback,
                                              void *inUserRefCon);

#ifdef __cplusplus
}
#endif

#endif
