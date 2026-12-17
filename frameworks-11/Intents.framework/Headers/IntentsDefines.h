/*
 * IntentsDefines.h: the linkage macro, the error domain and the error
 * codes of Intents.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Intents documentation.
 */
#ifndef IntentsDefines_h
#define IntentsDefines_h

#import <Foundation/Foundation.h>

#ifdef __cplusplus
#define INTENTS_EXTERN extern "C"
#else
#define INTENTS_EXTERN extern
#endif

INTENTS_EXTERN NSString * const INIntentErrorDomain;

/* Some error codes in INIntentErrorDomain. */
enum {
	INIntentErrorInteractionOperationNotSupported = 1900,
	INIntentErrorDonatingInteraction = 1901,
	INIntentErrorDeletingAllInteractions = 1902,
	INIntentErrorDeletingInteractionWithIdentifiers = 1903,
	INIntentErrorDeletingInteractionWithGroupIdentifier = 1904,
	INIntentErrorIntentSupportedByMultipleExtension = 2001,
	INIntentErrorRestrictedIntentsNotSupportedByExtension = 2002,
	INIntentErrorNoHandlerProvidedForIntent = 2003,
	INIntentErrorInvalidIntentName = 2004,
	INIntentErrorRequestTimedOut = 3001,
	INIntentErrorInvalidUserVocabularyFileLocation = 4000,
	INIntentErrorExtensionLaunchingTimeout = 5000,
	INIntentErrorExtensionBringUpFailed = 5001,
	INIntentErrorImageGeneric = 6000
};
typedef NSInteger INIntentErrorCode;

#endif
