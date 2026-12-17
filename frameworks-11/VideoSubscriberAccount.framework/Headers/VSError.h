/*
 * VSError.h: the error domain, the error codes and the error keys of
 * Video Subscriber Account.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Video Subscriber Account documentation.
 */
#import <VideoSubscriberAccount/VSFoundation.h>

VS_EXPORT NSString * const VSErrorDomain;
VS_EXPORT NSString * const VSErrorInfoKeySAMLResponse;
VS_EXPORT NSString * const VSErrorInfoKeySAMLResponseStatus;
VS_EXPORT NSString * const VSErrorInfoKeyAccountProviderResponse;
VS_EXPORT NSString * const VSErrorInfoKeyUnsupportedProviderIdentifier;

/* The error codes in VSErrorDomain. */
enum {
	VSErrorCodeAccessNotGranted = 0,
	VSErrorCodeUnsupportedProvider = 1,
	VSErrorCodeUserCancelled = 2,
	VSErrorCodeServiceTemporarilyUnavailable = 3,
	VSErrorCodeProviderRejected = 4,
	VSErrorCodeInvalidVerificationToken = 5,
	VSErrorCodeRejected = 6
};
typedef NSInteger VSErrorCode;
