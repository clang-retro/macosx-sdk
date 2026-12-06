/*
 * GKError.h: the errors of the GameKit framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <GameKit/GKDefines.h>

/* The domain of the errors of GameKit. */
GK_EXTERN NSString *GKErrorDomain;

/* The error codes. */
enum {
	GKErrorUnknown = 1,
	GKErrorCancelled = 2,
	GKErrorCommunicationsFailure = 3,
	GKErrorUserDenied = 4,
	GKErrorInvalidCredentials = 5,
	GKErrorNotAuthenticated = 6,
	GKErrorAuthenticationInProgress = 7,
	GKErrorInvalidPlayer = 8,
	GKErrorScoreNotSet = 9,
	GKErrorParentalControlsBlocked = 10,
	GKErrorPlayerStatusExceedsMaximumLength = 11,
	GKErrorPlayerStatusInvalid = 12,
	GKErrorMatchRequestInvalid = 13,
	GKErrorUnderage = 14,
	GKErrorGameUnrecognized = 15,
	GKErrorNotSupported = 16,
	GKErrorInvalidParameter = 17,
	GKErrorUnexpectedConnection = 18,
	GKErrorChallengeInvalid = 19,
	GKErrorTurnBasedMatchDataTooLarge = 20,
	GKErrorTurnBasedTooManySessions = 21,
	GKErrorTurnBasedInvalidParticipant = 22,
	GKErrorTurnBasedInvalidTurn = 23,
	GKErrorTurnBasedInvalidState = 24,
	GKErrorInvitationsDisabled = 25
};
typedef NSInteger GKErrorCode;
