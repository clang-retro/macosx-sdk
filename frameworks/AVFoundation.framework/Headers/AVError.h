/*
 * AVError.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>

enum {
	AVErrorUnknown = -11800,
	AVErrorOutOfMemory = -11801,
	AVErrorSessionNotRunning = -11803,
	AVErrorDeviceAlreadyUsedByAnotherSession = -11804,
	AVErrorNoDataCaptured = -11805,
	AVErrorSessionConfigurationChanged = -11806,
	AVErrorDiskFull = -11807,
	AVErrorDeviceWasDisconnected = -11808,
	AVErrorMediaChanged = -11809,
	AVErrorMaximumDurationReached = -11810,
	AVErrorMaximumFileSizeReached = -11811,
	AVErrorMediaDiscontinuity = -11812,
	AVErrorMaximumNumberOfSamplesForFileFormatReached = -11813,
	AVErrorDeviceNotConnected = -11814,
	AVErrorDeviceInUseByAnotherApplication = -11815,
	AVErrorDeviceLockedForConfigurationByAnotherProcess = -11817,
	AVErrorExportFailed = -11820,
	AVErrorDecodeFailed = -11821,
	AVErrorInvalidSourceMedia = -11822,
	AVErrorFileAlreadyExists = -11823,
	AVErrorCompositionTrackSegmentsNotContiguous = -11824,
	AVErrorInvalidCompositionTrackSegmentDuration = -11825,
	AVErrorInvalidCompositionTrackSegmentSourceStartTime = -11826,
	AVErrorInvalidCompositionTrackSegmentSourceDuration = -11827,
	AVErrorFileFormatNotRecognized = -11828,
	AVErrorFileFailedToParse = -11829,
	AVErrorMaximumStillImageCaptureRequestsExceeded = -11830,
	AVErrorContentIsProtected = -11831,
	AVErrorNoImageAtTime = -11832,
	AVErrorDecoderNotFound = -11833,
	AVErrorEncoderNotFound = -11834,
	AVErrorContentIsNotAuthorized = -11835,
	AVErrorApplicationIsNotAuthorized = -11836,
	AVErrorOperationNotSupportedForAsset = -11838,
	AVErrorDecoderTemporarilyUnavailable = -11839
};

AVF_EXPORT NSString *const AVErrorDeviceKey;
AVF_EXPORT NSString *const AVErrorDiscontinuityFlagsKey;
AVF_EXPORT NSString *const AVErrorFileSizeKey;
AVF_EXPORT NSString *const AVErrorMediaSubTypeKey;
AVF_EXPORT NSString *const AVErrorMediaTypeKey;
AVF_EXPORT NSString *const AVErrorPIDKey;
AVF_EXPORT NSString *const AVErrorRecordingSuccessfullyFinishedKey;
AVF_EXPORT NSString *const AVErrorTimeKey;
AVF_EXPORT NSString *const AVFoundationErrorDomain;
