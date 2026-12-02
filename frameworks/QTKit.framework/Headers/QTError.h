/*
 * QTError.h: the errors of QTKit (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <Foundation/Foundation.h>
#import <QTKit/QTKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The error domain of the errors with the codes below. */
QTKIT_EXTERN NSString *const QTKitErrorDomain AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of the user info dictionaries of the errors. */
QTKIT_EXTERN NSString *const QTErrorCaptureInputKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTErrorCaptureOutputKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTErrorDeviceKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTErrorExcludingDeviceKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTErrorTimeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTErrorFileSizeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
QTKIT_EXTERN NSString *const QTErrorRecordingSuccesfullyFinishedKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The key of 10.7 with the correct spelling. */
QTKIT_EXTERN NSString *const QTErrorRecordingSuccessfullyFinishedKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

/* The error codes of QTKitErrorDomain. */
enum {
	QTErrorUnknown = -1,
	QTErrorIncompatibleInput = 1002,
	QTErrorIncompatibleOutput = 1003,
	QTErrorInvalidInputsOrOutputs = 1100,
	QTErrorDeviceAlreadyUsedbyAnotherSession = 1101,
	QTErrorNoDataCaptured = 1200,
	QTErrorSessionConfigurationChanged = 1201,
	QTErrorDiskFull = 1202,
	QTErrorDeviceWasDisconnected = 1203,
	QTErrorMediaChanged = 1204,
	QTErrorMaximumDurationReached = 1205,
	QTErrorMaximumFileSizeReached = 1206,
	QTErrorMediaDiscontinuity = 1207,
	QTErrorMaximumNumberOfSamplesForFileFormatReached = 1208,
	QTErrorDeviceNotConnected = 1300,
	QTErrorDeviceInUseByAnotherApplication = 1301,
	QTErrorDeviceExcludedByAnotherDevice = 1302
};

#endif
