/*
 * MPError.h: the error domain and error codes of Media Player.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Media Player documentation.
 */
#import <MediaPlayer/MediaPlayerDefines.h>

MP_EXTERN NSString * const MPErrorDomain;

/* The error codes in MPErrorDomain. */
enum {
	MPErrorUnknown = 0,
	MPErrorPermissionDenied = 1,
	MPErrorCloudServiceCapabilityMissing = 2,
	MPErrorNetworkConnectionFailed = 3,
	MPErrorNotFound = 4,
	MPErrorNotSupported = 5,
	MPErrorCancelled = 6,
	MPErrorRequestTimedOut = 7
};
typedef NSInteger MPErrorCode;
