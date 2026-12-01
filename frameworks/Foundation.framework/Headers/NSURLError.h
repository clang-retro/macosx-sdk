/*
 * NSURLError.h: the error codes of the URL loading system (10.3 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObjCRuntime.h>

@class NSString;

FOUNDATION_EXPORT NSString * const NSURLErrorDomain;
FOUNDATION_EXPORT NSString * const NSErrorFailingURLStringKey;

/* The error codes of NSURLErrorDomain. */
enum {
	NSURLErrorUnknown = -1,
	NSURLErrorCancelled = -999,
	NSURLErrorBadURL = -1000,
	NSURLErrorTimedOut = -1001,
	NSURLErrorUnsupportedURL = -1002,
	NSURLErrorCannotFindHost = -1003,
	NSURLErrorCannotConnectToHost = -1004,
	NSURLErrorNetworkConnectionLost = -1005,
	NSURLErrorDNSLookupFailed = -1006,
	NSURLErrorHTTPTooManyRedirects = -1007,
	NSURLErrorResourceUnavailable = -1008,
	NSURLErrorNotConnectedToInternet = -1009,
	NSURLErrorRedirectToNonExistentLocation = -1010,
	NSURLErrorBadServerResponse = -1011,
	NSURLErrorUserCancelledAuthentication = -1012,
	NSURLErrorUserAuthenticationRequired = -1013,
	NSURLErrorZeroByteResource = -1014,
	NSURLErrorCannotDecodeRawData = -1015,
	NSURLErrorCannotDecodeContentData = -1016,
	NSURLErrorCannotParseResponse = -1017,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	NSURLErrorInternationalRoamingOff = -1018,
	NSURLErrorCallIsActive = -1019,
	NSURLErrorDataNotAllowed = -1020,
	NSURLErrorRequestBodyStreamExhausted = -1021,
#endif
	NSURLErrorFileDoesNotExist = -1100,
	NSURLErrorFileIsDirectory = -1101,
	NSURLErrorNoPermissionsToReadFile = -1102,
	NSURLErrorDataLengthExceedsMaximum = -1103,
	NSURLErrorSecureConnectionFailed = -1200,
	NSURLErrorServerCertificateHasBadDate = -1201,
	NSURLErrorServerCertificateUntrusted = -1202,
	NSURLErrorServerCertificateHasUnknownRoot = -1203,
	NSURLErrorServerCertificateNotYetValid = -1204,
	NSURLErrorClientCertificateRejected = -1205,
	NSURLErrorCannotLoadFromNetwork = -2000,
	NSURLErrorCannotCreateFile = -3000,
	NSURLErrorCannotOpenFile = -3001,
	NSURLErrorCannotCloseFile = -3002,
	NSURLErrorCannotWriteToFile = -3003,
	NSURLErrorCannotRemoveFile = -3004,
	NSURLErrorCannotMoveFile = -3005,
	NSURLErrorDownloadDecodingFailedMidStream = -3006,
	NSURLErrorDownloadDecodingFailedToComplete = -3007
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The keys of the user information of an NSURLErrorDomain error. */
FOUNDATION_EXPORT NSString * const NSURLErrorFailingURLErrorKey;
FOUNDATION_EXPORT NSString * const NSURLErrorFailingURLStringErrorKey;
FOUNDATION_EXPORT NSString * const NSURLErrorFailingURLPeerTrustErrorKey;

/* The server asks for a client certificate. */
enum {
	NSURLErrorClientCertificateRequired = -1206
};
#endif
