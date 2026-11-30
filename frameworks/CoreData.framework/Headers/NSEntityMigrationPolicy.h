/*
 * NSEntityMigrationPolicy.h: the class that a migration calls for each
 * entity mapping (Mac OS X 10.5 and later). Make a subclass to change
 * how objects are migrated.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreData/CoreDataDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSEntityMapping;
@class NSManagedObject;
@class NSMigrationManager;

/* The keys of the context of the value expressions of a migration. */
COREDATA_EXTERN NSString * const NSMigrationManagerKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
COREDATA_EXTERN NSString * const NSMigrationSourceObjectKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
COREDATA_EXTERN NSString * const NSMigrationDestinationObjectKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
COREDATA_EXTERN NSString * const NSMigrationEntityMappingKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
COREDATA_EXTERN NSString * const NSMigrationPropertyMappingKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
COREDATA_EXTERN NSString * const NSMigrationEntityPolicyKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

@interface NSEntityMigrationPolicy : NSObject
- (BOOL)beginEntityMapping:(NSEntityMapping *)mapping manager:(NSMigrationManager *)manager error:(NSError **)error;
- (BOOL)createDestinationInstancesForSourceInstance:(NSManagedObject *)sInstance entityMapping:(NSEntityMapping *)mapping manager:(NSMigrationManager *)manager error:(NSError **)error;
- (BOOL)endInstanceCreationForEntityMapping:(NSEntityMapping *)mapping manager:(NSMigrationManager *)manager error:(NSError **)error;
- (BOOL)createRelationshipsForDestinationInstance:(NSManagedObject *)dInstance entityMapping:(NSEntityMapping *)mapping manager:(NSMigrationManager *)manager error:(NSError **)error;
- (BOOL)endRelationshipCreationForEntityMapping:(NSEntityMapping *)mapping manager:(NSMigrationManager *)manager error:(NSError **)error;
- (BOOL)performCustomValidationForEntityMapping:(NSEntityMapping *)mapping manager:(NSMigrationManager *)manager error:(NSError **)error;
- (BOOL)endEntityMapping:(NSEntityMapping *)mapping manager:(NSMigrationManager *)manager error:(NSError **)error;
@end
#endif
