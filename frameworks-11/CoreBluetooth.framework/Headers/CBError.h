/*
 * CBError.h: the errors of Core Bluetooth and of the attribute protocol.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreBluetooth/CBDefines.h>

/* The error domain of Core Bluetooth. */
CB_EXTERN NSString * const CBErrorDomain;

enum {
	CBErrorUnknown = 0,
	CBErrorInvalidParameters = 1,
	CBErrorInvalidHandle = 2,
	CBErrorNotConnected = 3,
	CBErrorOutOfSpace = 4,
	CBErrorOperationCancelled = 5,
	CBErrorConnectionTimeout = 6,
	CBErrorPeripheralDisconnected = 7,
	CBErrorUUIDNotAllowed = 8,
	CBErrorAlreadyAdvertising = 9,
	CBErrorConnectionFailed = 10,
	CBErrorConnectionLimitReached = 11,
	CBErrorUnkownDevice = 12,
	CBErrorUnknownDevice = 12,
	CBErrorOperationNotSupported = 13
};
typedef NSInteger CBError;

/* The error domain of the attribute protocol (ATT). */
CB_EXTERN NSString * const CBATTErrorDomain;

enum {
	CBATTErrorSuccess = 0x00,
	CBATTErrorInvalidHandle = 0x01,
	CBATTErrorReadNotPermitted = 0x02,
	CBATTErrorWriteNotPermitted = 0x03,
	CBATTErrorInvalidPdu = 0x04,
	CBATTErrorInsufficientAuthentication = 0x05,
	CBATTErrorRequestNotSupported = 0x06,
	CBATTErrorInvalidOffset = 0x07,
	CBATTErrorInsufficientAuthorization = 0x08,
	CBATTErrorPrepareQueueFull = 0x09,
	CBATTErrorAttributeNotFound = 0x0A,
	CBATTErrorAttributeNotLong = 0x0B,
	CBATTErrorInsufficientEncryptionKeySize = 0x0C,
	CBATTErrorInvalidAttributeValueLength = 0x0D,
	CBATTErrorUnlikelyError = 0x0E,
	CBATTErrorInsufficientEncryption = 0x0F,
	CBATTErrorUnsupportedGroupType = 0x10,
	CBATTErrorInsufficientResources = 0x11
};
typedef NSInteger CBATTError;
