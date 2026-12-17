/*
 * MCError.h: the error domain and error codes of Multipeer
 * Connectivity.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Multipeer Connectivity documentation.
 */
#import <MultipeerConnectivity/MCDefines.h>

MC_EXTERN NSString * const MCErrorDomain;

/* The error codes in MCErrorDomain. */
enum {
	MCErrorUnknown = 0,
	MCErrorNotConnected = 1,
	MCErrorInvalidParameter = 2,
	MCErrorUnsupported = 3,
	MCErrorTimedOut = 4,
	MCErrorCancelled = 5,
	MCErrorUnavailable = 6
};
typedef NSInteger MCErrorCode;
