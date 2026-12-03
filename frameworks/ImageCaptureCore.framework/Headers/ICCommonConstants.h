/*
 * ICCommonConstants.h: the error domain, the error codes and the
 * EXIF orientations of Image Capture Core.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Capture Core documentation.
 */
#ifndef _IMAGECAPTURECORE_ICCOMMONCONSTANTS_H
#define _IMAGECAPTURECORE_ICCOMMONCONSTANTS_H

#import <Foundation/Foundation.h>

/* The error codes of Image Capture Core. The spellings "Enabe" and
 * "Disabe" are those of the published interface. */
typedef enum ICReturnCode {
	ICReturnSuccess                               = 0,
	ICReturnInvalidParam                          = -9922,
	ICReturnCommunicationTimedOut                 = -9923,
	ICReturnScanOperationCanceled                 = -9924,
	ICReturnScannerInUseByLocalUser               = -9925,
	ICReturnScannerInUseByRemoteUser              = -9926,
	ICReturnDeviceFailedToOpenSession             = -9927,
	ICReturnDeviceFailedToCloseSession            = -9928,
	ICReturnScannerFailedToSelectFunctionalUnit   = -9929,
	ICReturnScannerFailedToCompleteOverviewScan   = -9930,
	ICReturnScannerFailedToCompleteScan           = -9931,
	ICReturnReceivedUnsolicitedScannerStatusInfo  = -9932,
	ICReturnReceivedUnsolicitedScannerErrorInfo   = -9933,
	ICReturnDownloadFailed                        = -9934,
	ICReturnUploadFailed                          = -9935,
	ICReturnFailedToCompletePassThroughCommand    = -9936,
	ICReturnDownloadCanceled                      = -9937
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	,
	ICReturnFailedToEnabeTethering                = -9938,
	ICReturnFailedToDisabeTethering               = -9939,
	ICReturnFailedToCompleteSendMessageRequest    = -9940,
	ICReturnDeleteFilesFailed                     = -9941,
	ICReturnDeleteFilesCanceled                   = -9942,
	ICReturnDeviceIsPasscodeLocked                = -9943
#endif
} ICReturnCode;

/* The EXIF orientations of an image. */
enum {
	ICEXIFOrientation1 = 1, /* Normal */
	ICEXIFOrientation2 = 2, /* Flipped horizontally */
	ICEXIFOrientation3 = 3, /* Turned 180 degrees */
	ICEXIFOrientation4 = 4, /* Flipped vertically */
	ICEXIFOrientation5 = 5, /* Turned 90 degrees clockwise, then flipped horizontally */
	ICEXIFOrientation6 = 6, /* Turned 90 degrees counterclockwise */
	ICEXIFOrientation7 = 7, /* Turned 90 degrees counterclockwise, then flipped horizontally */
	ICEXIFOrientation8 = 8  /* Turned 90 degrees clockwise */
};
typedef NSUInteger ICEXIFOrientationType;

#endif /* _IMAGECAPTURECORE_ICCOMMONCONSTANTS_H */
