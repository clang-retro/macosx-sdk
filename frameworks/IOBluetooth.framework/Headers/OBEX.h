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
typedef uint8_t OBEXHeaderIdentifier;
typedef uint8_t OBEXVersion;
typedef uint8_t OBEXFlags;
typedef uint8_t OBEXOpCode;
typedef uint8_t OBEXConstants;
typedef uint16_t OBEXMaxPacketLength;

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
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kOBEXForbiddenError = -21858,
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	kOBEXUnauthorizedError = -21859,
	kOBEXNotAcceptableError = -21860,
	kOBEXConflictError = -21861,
	kOBEXMethodNotAllowedError = -21862,
	kOBEXNotFoundError = -21863,
	kOBEXNotImplementedError = -21864,
	kOBEXPreconditionFailedError = -21865,
#endif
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
	kOBEXHeaderIDConnectionID = 0xCB,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
	kOBEXHeaderIDOBEX13WANUUID = 0x50,
	kOBEXHeaderIDOBEX13ObjectClass = 0x51,
	kOBEXHeaderIDOBEX13SessionParameters = 0x52,
	kOBEXHeaderIDOBEX13SessionSequenceNumber = 0x93,
	kOBEXHeaderIDOBEX13CreatorID = 0xCF,
#endif
};

/* Test the encoding (bits 6 and 7) of an OBEX header identifier. */
#define GET_HEADER_ID_IS_NULL_TERMINATED_UNICODE_TEXT(HEADER_ID) ( (HEADER_ID & 0xC0) == 0x00 )
#define GET_HEADER_ID_IS_BYTE_SEQUENCE(HEADER_ID) ( (HEADER_ID & 0xC0) == 0x40 )
#define GET_HEADER_ID_IS_1_BYTE_QUANTITY(HEADER_ID) ( (HEADER_ID & 0xC0) == 0x80 )
#define GET_HEADER_ID_IS_4_BYTE_QUANTITY(HEADER_ID) ( (HEADER_ID & 0xC0) == 0xC0 )

/* Set the encoding (bits 6 and 7) of an OBEX header identifier. */
#define SET_HEADER_ID_IS_NULL_TERMINATED_UNICODE_TEXT(HEADER_ID) ( (HEADER_ID & 0x3F) )
#define SET_HEADER_ID_IS_BYTE_SEQUENCE(HEADER_ID) ( (HEADER_ID & 0x3F) | 0x40 )
#define SET_HEADER_ID_IS_1_BYTE_QUANTITY(HEADER_ID) ( (HEADER_ID & 0x3F) | 0x80 )
#define SET_HEADER_ID_IS_4_BYTE_QUANTITY(HEADER_ID) ( (HEADER_ID & 0x3F) | 0xC0 )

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

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The operations of the OBEX 1.3 session command. */
enum {
	kOBEXOpCodeCreateSession = 0x00,
	kOBEXOpCodeCloseSession = 0x01,
	kOBEXOpCodeSuspendSession = 0x02,
	kOBEXOpCodeResumeSession = 0x03,
	kOBEXOpCodeSetTimeout = 0x04
};

/* The tags of the OBEX 1.3 session parameters header. */
enum {
	kOBEXSessionParameterTagDeviceAddress = 0x00,
	kOBEXSessionParameterTagNonce = 0x01,
	kOBEXSessionParameterTagSessionID = 0x02,
	kOBEXSessionParameterTagNextSequenceNumber = 0x03,
	kOBEXSessionParameterTagTimeout = 0x04,
	kOBEXSessionParameterTagSessionOpcode = 0x05
};
#endif

/* The flags of the connect command. */
enum {
	kOBEXConnectFlagNone = 0,
	kOBEXConnectFlagSupportMultipleItLMPConnections = 1 << 0,
	kOBEXConnectFlag1Reserved = 1 << 1,
	kOBEXConnectFlag2Reserved = 1 << 2,
	kOBEXConnectFlag3Reserved = 1 << 3,
	kOBEXConnectFlag4Reserved = 1 << 4,
	kOBEXConnectFlag5Reserved = 1 << 5,
	kOBEXConnectFlag6Reserved = 1 << 6,
	kOBEXConnectFlag7Reserved = 1 << 7
};

/* The flags of the put command. */
enum {
	kOBEXPutFlagNone = 0,
	kOBEXPutFlagGoToParentDirFirst = 1 << 0,
	kOBEXPutFlagDontCreateDirectory = 1 << 1,
	kOBEXPutFlag2Reserved = 1 << 2,
	kOBEXPutFlag3Reserved = 1 << 3,
	kOBEXPutFlag4Reserved = 1 << 4,
	kOBEXPutFlag5Reserved = 1 << 5,
	kOBEXPutFlag6Reserved = 1 << 6,
	kOBEXPutFlag7Reserved = 1 << 7
};

/* The flags of the nonce of an authentication challenge. */
enum {
	kOBEXNonceFlagNone = 0,
	kOBEXNonceFlagSendUserIDInResponse = 1 << 0,
	kOBEXNonceFlagAccessModeReadOnly = 1 << 1,
	kOBEXNonceFlag2Reserved = 1 << 2,
	kOBEXNonceFlag3Reserved = 1 << 3,
	kOBEXNonceFlag4Reserved = 1 << 4,
	kOBEXNonceFlag5Reserved = 1 << 5,
	kOBEXNonceFlag6Reserved = 1 << 6,
	kOBEXNonceFlag7Reserved = 1 << 7
};

/* The character sets of an authentication realm. */
enum {
	kOBEXRealmASCII = 0x00,
	kOBEXRealmISO88591 = 0x01,
	kOBEXRealmISO88592 = 0x02,
	kOBEXRealmISO88593 = 0x03,
	kOBEXRealmISO88594 = 0x04,
	kOBEXRealmISO88595 = 0x05,
	kOBEXRealmISO88596 = 0x06,
	kOBEXRealmISO88597 = 0x07,
	kOBEXRealmISO88598 = 0x08,
	kOBEXRealmISO88599 = 0x09,
	kOBEXRealmUNICODE = 0xFF
};

/* The OBEX response codes, without and with the final bit. */
enum {
	kOBEXResponseCodeReservedRangeStart = 0x00,
	kOBEXResponseCodeReservedRangeEnd = 0x0F,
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
	kOBEXResponseCodeLengthRequiredFinalBit = 0xCB,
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

/* Test and remove the final bit (bit 7) of an OBEX response code. */
#define IS_RESPONSE_CODE_FINAL_BIT_SET(RESPONSE_CODE) ( RESPONSE_CODE >> 7 )
#define STRIP_RESPONSE_CODE_FINAL_BIT(RESPONSE_CODE) ( RESPONSE_CODE & 0x7F )

/* The character set and encoding strings of the vCard and vEvent functions. */
#define kCharsetStringISO88591 "CHARSET=ISO-8859-1"
#define kCharsetStringUTF8 "UTF-8"
#define kEncodingStringQuotedPrintable "QUOTED-PRINTABLE"
#define kEncodingStringBase64 "BASE-64"
#define kEncodingString8Bit "8BIT"

/* The OBEX version of this implementation. */
enum {
	kOBEXVersion10 = 0x10
};

/* The keys of the header dictionaries of OBEXGetHeaders and OBEXHeadersToBytes. */
extern CFStringRef kOBEXHeaderIDKeyName;
extern CFStringRef kOBEXHeaderIDKeyType;
extern CFStringRef kOBEXHeaderIDKeyDescription;
extern CFStringRef kOBEXHeaderIDKeyTimeISO;
extern CFStringRef kOBEXHeaderIDKeyTime4Byte;
extern CFStringRef kOBEXHeaderIDKeyTarget;
extern CFStringRef kOBEXHeaderIDKeyHTTP;
extern CFStringRef kOBEXHeaderIDKeyBody;
extern CFStringRef kOBEXHeaderIDKeyEndOfBody;
extern CFStringRef kOBEXHeaderIDKeyWho;
extern CFStringRef kOBEXHeaderIDKeyAppParameters;
extern CFStringRef kOBEXHeaderIDKeyAuthorizationChallenge;
extern CFStringRef kOBEXHeaderIDKeyAuthorizationResponse;
extern CFStringRef kOBEXHeaderIDKeyObjectClass;
extern CFStringRef kOBEXHeaderIDKeyCount;
extern CFStringRef kOBEXHeaderIDKeyLength;
extern CFStringRef kOBEXHeaderIDKeyConnectionID;
extern CFStringRef kOBEXHeaderIDKeyUnknownUnicodeText;
extern CFStringRef kOBEXHeaderIDKeyUnknownByteSequence;
extern CFStringRef kOBEXHeaderIDKeyUnknown1ByteQuantity;
extern CFStringRef kOBEXHeaderIDKeyUnknown4ByteQuantity;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern CFStringRef kOBEXHeaderIDKeyByteSequence;
extern CFStringRef kOBEXHeaderIDKeyUserDefined;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040 && MAC_OS_X_VERSION_MAX_ALLOWED < 1050
extern CFStringRef kOBEXHeaderIDKeyImgHandle;
extern CFStringRef kOBEXHeaderIDKeyImgDescriptor;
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
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040 && MAC_OS_X_VERSION_MAX_ALLOWED < 1050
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
typedef uint32_t OBEXSessionEventType;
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
typedef struct OBEXConnectCommandResponseData OBEXConnectCommandResponseData;
struct OBEXConnectCommandResponseData {
	OBEXOpCode serverResponseOpCode;
	void *headerDataPtr;
	size_t headerDataLength;
	OBEXMaxPacketLength maxPacketSize;
	OBEXVersion version;
	OBEXFlags flags;
};

typedef struct OBEXDisconnectCommandResponseData OBEXDisconnectCommandResponseData;
struct OBEXDisconnectCommandResponseData {
	OBEXOpCode serverResponseOpCode;
	void *headerDataPtr;
	size_t headerDataLength;
};

typedef struct OBEXPutCommandResponseData OBEXPutCommandResponseData;
struct OBEXPutCommandResponseData {
	OBEXOpCode serverResponseOpCode;
	void *headerDataPtr;
	size_t headerDataLength;
};

typedef struct OBEXGetCommandResponseData OBEXGetCommandResponseData;
struct OBEXGetCommandResponseData {
	OBEXOpCode serverResponseOpCode;
	void *headerDataPtr;
	size_t headerDataLength;
};

typedef struct OBEXSetPathCommandResponseData OBEXSetPathCommandResponseData;
struct OBEXSetPathCommandResponseData {
	OBEXOpCode serverResponseOpCode;
	void *headerDataPtr;
	size_t headerDataLength;
	OBEXFlags flags;
	OBEXConstants constants;
};

typedef struct OBEXAbortCommandResponseData OBEXAbortCommandResponseData;
struct OBEXAbortCommandResponseData {
	OBEXOpCode serverResponseOpCode;
	void *headerDataPtr;
	size_t headerDataLength;
};

/* The data of the events: commands that a server gets. */
typedef struct OBEXConnectCommandData OBEXConnectCommandData;
struct OBEXConnectCommandData {
	void *headerDataPtr;
	size_t headerDataLength;
	OBEXMaxPacketLength maxPacketSize;
	OBEXVersion version;
	OBEXFlags flags;
};

typedef struct OBEXDisconnectCommandData OBEXDisconnectCommandData;
struct OBEXDisconnectCommandData {
	void *headerDataPtr;
	size_t headerDataLength;
};

typedef struct OBEXPutCommandData OBEXPutCommandData;
struct OBEXPutCommandData {
	void *headerDataPtr;
	size_t headerDataLength;
	size_t bodyDataLeftToSend;
};

typedef struct OBEXGetCommandData OBEXGetCommandData;
struct OBEXGetCommandData {
	void *headerDataPtr;
	size_t headerDataLength;
};

typedef struct OBEXSetPathCommandData OBEXSetPathCommandData;
struct OBEXSetPathCommandData {
	void *headerDataPtr;
	size_t headerDataLength;
	OBEXFlags flags;
	OBEXConstants constants;
};

typedef struct OBEXAbortCommandData OBEXAbortCommandData;
struct OBEXAbortCommandData {
	void *headerDataPtr;
	size_t headerDataLength;
};

typedef struct OBEXErrorData OBEXErrorData;
struct OBEXErrorData {
	OBEXError error;
	void *dataPtr;
	size_t dataLength;
};

/* An event of an OBEX session. */
typedef struct OBEXSessionEvent OBEXSessionEvent;
struct OBEXSessionEvent {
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
};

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
