/*
 * GKSessionError.h: the errors of a peer-to-peer session.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKDefines.h>

/* The domain of the session errors. */
GK_EXTERN NSString *GKSessionErrorDomain;

/* The session error codes. */
enum {
	GKSessionInvalidParameterError = 30500,
	GKSessionPeerNotFoundError = 30501,
	GKSessionDeclinedError = 30502,
	GKSessionTimedOutError = 30503,
	GKSessionCancelledError = 30504,
	GKSessionConnectionFailedError = 30505,
	GKSessionConnectionClosedError = 30506,
	GKSessionDataTooBigError = 30507,
	GKSessionNotConnectedError = 30508,
	GKSessionCannotEnableError = 30509,
	GKSessionInProgressError = 30510,
	GKSessionConnectivityError = 30201,
	GKSessionTransportError = 30202,
	GKSessionInternalError = 30203,
	GKSessionUnknownError = 30204,
	GKSessionSystemError = 30205
};
typedef int GKSessionError;
