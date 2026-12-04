/*
 * SyncServicesErrors.h: the error codes of the ISyncErrorDomain error
 * domain (Mac OS X 10.5 and later), and the exception names of 10.6.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Sync Services documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The exceptions for a schema that is not valid and for arguments that are not valid (10.6 and later). */
extern NSString * const ISyncInvalidSchemaException;
extern NSString * const ISyncInvalidArgumentsException;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

enum {
	/* The client is in a sync session already. */
	ISyncSessionClientAlreadySyncingError = 100,
	/* The user cancelled the session. */
	ISyncSessionUserCanceledSessionError,
	/* The session driver cannot register the client or the schemas. */
	ISyncSessionDriverRegistrationError,
	/* The session driver cannot pull the changes. */
	ISyncSessionDriverPullFailureError,
	/* The session driver has a fatal error. */
	ISyncSessionDriverFatalError
};

#endif
