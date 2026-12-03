/*
 * CBError.h: the error domains and error codes of Core Bluetooth
 * (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/objc/CBDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* The domain of the Core Bluetooth errors. */
CB_EXTERN NSString * const CBErrorDomain;

/* The Core Bluetooth error codes. */
enum {
	CBErrorUnknown = 0
};
typedef NSInteger CBError;

/* The domain of the attribute protocol (ATT) errors. */
CB_EXTERN NSString * const CBATTErrorDomain;

/* The attribute protocol error codes. They are the error codes of the
   Bluetooth 4.0 ATT specification. */
enum {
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

#endif
