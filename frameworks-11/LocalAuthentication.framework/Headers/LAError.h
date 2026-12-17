/*
 * LAError.h: the errors of LocalAuthentication.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published LocalAuthentication documentation.
 */
#import <Foundation/Foundation.h>
#import <LocalAuthentication/LAPublicDefines.h>

/* The error domain of LocalAuthentication. */
LA_EXTERN NSString * const LAErrorDomain;

/* The error codes. */
enum {
	LAErrorAuthenticationFailed = -1,
	LAErrorUserCancel = -2,
	LAErrorUserFallback = -3,
	LAErrorSystemCancel = -4,
	LAErrorPasscodeNotSet = -5,
	LAErrorTouchIDNotAvailable = -6,
	LAErrorTouchIDNotEnrolled = -7,
	LAErrorTouchIDLockout = -8,
	LAErrorAppCancel = -9,
	LAErrorInvalidContext = -10,
	LAErrorBiometryNotAvailable = -6,
	LAErrorBiometryNotEnrolled = -7,
	LAErrorBiometryLockout = -8,
	LAErrorNotInteractive = -1004
};
typedef NSInteger LAError;
