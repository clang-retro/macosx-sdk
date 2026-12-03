/*
 * CoreDataErrors.h: the error codes and the user information keys of
 * Core Data errors (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreData/CoreDataDefines.h>

/* The keys of the user information of a Core Data error. */
COREDATA_EXTERN NSString * const NSDetailedErrorsKey;
COREDATA_EXTERN NSString * const NSValidationObjectErrorKey;
COREDATA_EXTERN NSString * const NSValidationKeyErrorKey;
COREDATA_EXTERN NSString * const NSValidationPredicateErrorKey;
COREDATA_EXTERN NSString * const NSValidationValueErrorKey;
COREDATA_EXTERN NSString * const NSAffectedStoresErrorKey;
COREDATA_EXTERN NSString * const NSAffectedObjectsErrorKey;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The domain of the SQLite errors (Mac OS X 10.5 and later). */
COREDATA_EXTERN NSString * const NSSQLiteErrorDomain AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The error codes of NSCocoaErrorDomain that Core Data uses. */
enum {
	NSManagedObjectValidationError = 1550,
	NSValidationMultipleErrorsError = 1560,
	NSValidationMissingMandatoryPropertyError = 1570,
	NSValidationRelationshipLacksMinimumCountError = 1580,
	NSValidationRelationshipExceedsMaximumCountError = 1590,
	NSValidationRelationshipDeniedDeleteError = 1600,
	NSValidationNumberTooLargeError = 1610,
	NSValidationNumberTooSmallError = 1620,
	NSValidationDateTooLateError = 1630,
	NSValidationDateTooSoonError = 1640,
	NSValidationInvalidDateError = 1650,
	NSValidationStringTooLongError = 1660,
	NSValidationStringTooShortError = 1670,
	NSValidationStringPatternMatchingError = 1680,

	NSManagedObjectContextLockingError = 132000,
	NSPersistentStoreCoordinatorLockingError = 132010,

	NSManagedObjectReferentialIntegrityError = 133000,
	NSManagedObjectExternalRelationshipError = 133010,
	NSManagedObjectMergeError = 133020,

	NSPersistentStoreInvalidTypeError = 134000,
	NSPersistentStoreTypeMismatchError = 134010,
	NSPersistentStoreIncompatibleSchemaError = 134020,
	NSPersistentStoreSaveError = 134030,
	NSPersistentStoreIncompleteSaveError = 134040,

	/* Mac OS X 10.5 and later. */
	NSCoreDataError = 134060,
	NSPersistentStoreOperationError = 134070,
	NSPersistentStoreOpenError = 134080,
	NSPersistentStoreTimeoutError = 134090,
	NSPersistentStoreIncompatibleVersionHashError = 134100,
	NSMigrationError = 134110,
	NSMigrationCancelledError = 134120,
	NSMigrationMissingSourceModelError = 134130,
	NSMigrationMissingMappingModelError = 134140,
	NSMigrationManagerSourceStoreError = 134150,
	NSMigrationManagerDestinationStoreError = 134160,
	NSEntityMigrationPolicyError = 134170,
	NSSQLiteError = 134180
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The key of the user info of an error: the save conflicts, an array of
   NSMergeConflict (10.7). */
COREDATA_EXTERN NSString * const NSPersistentStoreSaveConflictsErrorKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
