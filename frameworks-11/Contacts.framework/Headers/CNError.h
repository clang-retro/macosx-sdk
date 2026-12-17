/*
 * CNError.h: the errors of Contacts.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Contacts documentation.
 */
#import <Contacts/ContactsDefines.h>

CONTACTS_EXTERN NSString * const CNErrorDomain;

enum {
	CNErrorCodeCommunicationError = 1,
	CNErrorCodeDataAccessError = 2,
	CNErrorCodeAuthorizationDenied = 100,
	CNErrorCodeNoAccessableWritableContainers = 101,
	CNErrorCodeRecordDoesNotExist = 200,
	CNErrorCodeInsertedRecordAlreadyExists = 201,
	CNErrorCodeContainmentCycle = 202,
	CNErrorCodeContainmentScope = 203,
	CNErrorCodeParentRecordDoesNotExist = 204,
	CNErrorCodeRecordIdentifierInvalid = 205,
	CNErrorCodeValidationMultipleErrors = 300,
	CNErrorCodeValidationTypeMismatch = 301,
	CNErrorCodeValidationConfigurationError = 302,
	CNErrorCodePredicateInvalid = 400,
	CNErrorCodePolicyViolation = 500,
	CNErrorCodeClientIdentifierInvalid = 600,
	CNErrorCodeClientIdentifierDoesNotExist = 601,
	CNErrorCodeVCardMalformed = 700,
	CNErrorCodeVCardSummarizationError = 701
};
typedef NSInteger CNErrorCode;

CONTACTS_EXTERN NSString * const CNErrorUserInfoAffectedRecordIdentifiersKey;
CONTACTS_EXTERN NSString * const CNErrorUserInfoAffectedRecordsKey;
CONTACTS_EXTERN NSString * const CNErrorUserInfoKeyPathsKey;
CONTACTS_EXTERN NSString * const CNErrorUserInfoValidationErrorsKey;
