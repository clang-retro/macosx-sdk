/*
 * DRCoreErrors.h: the error codes of Disc Recording and the functions
 * that give their localized text.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#ifndef _H_DRCoreErrors
#define _H_DRCoreErrors

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <CoreServices/CoreServices.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The error codes. */
enum {
	kDRFirstErr = (long)0x80020000,
	kDRInternalErr = kDRFirstErr,
	kDRDeviceAccessErr = (long)0x80020001,
	kDRDeviceBusyErr = (long)0x80020002,
	kDRDeviceCommunicationErr = (long)0x80020003,
	kDRDeviceInvalidErr = (long)0x80020004,
	kDRDeviceNotReadyErr = (long)0x80020005,
	kDRDeviceNotSupportedErr = (long)0x80020006,
	kDRMediaBusyErr = (long)0x80020007,
	kDRMediaNotPresentErr = (long)0x80020008,
	kDRMediaNotWritableErr = (long)0x80020009,
	kDRMediaNotSupportedErr = (long)0x8002000A,
	kDRMediaNotBlankErr = (long)0x8002000B,
	kDRMediaNotErasableErr = (long)0x8002000C,
	kDRMediaInvalidErr = (long)0x8002000D,
	kDRBurnUnderrunErr = (long)0x8002000E,
	kDRBurnNotAllowedErr = (long)0x8002000F,
	kDRDataProductionErr = (long)0x80020010,
	kDRVerificationFailedErr = (long)0x80020011,
	kDRTooManyTracksForDVDErr = (long)0x80020012,
	kDRBadLayoutErr = (long)0x80020013,
	kDRUserCanceledErr = (long)0x80020014,
	kDRFunctionNotSupportedErr = (long)0x80020015
};

/* The localized text of an error code and of SCSI sense data. */
extern CFStringRef DRCopyLocalizedStringForDiscRecordingError(OSStatus osError);
extern CFStringRef DRCopyLocalizedStringForSenseCode(UInt8 senseCode);
extern CFStringRef DRCopyLocalizedStringForAdditionalSense(UInt8 ASC, UInt8 ASCQ);

#ifdef __cplusplus
}
#endif

#endif
