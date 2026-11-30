/*
 * NSManagedObjectContext.h: a scratch pad of managed objects, with undo
 * and the save to the persistent stores (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreData/CoreDataDefines.h>

@class NSFetchRequest;
@class NSManagedObject;
@class NSManagedObjectID;
@class NSPersistentStore;
@class NSPersistentStoreCoordinator;

/* The notifications of a context. */
COREDATA_EXTERN NSString * const NSManagedObjectContextObjectsDidChangeNotification;
COREDATA_EXTERN NSString * const NSManagedObjectContextDidSaveNotification;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
COREDATA_EXTERN NSString * const NSManagedObjectContextWillSaveNotification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The keys of the user information of the notifications. */
COREDATA_EXTERN NSString * const NSInsertedObjectsKey;
COREDATA_EXTERN NSString * const NSUpdatedObjectsKey;
COREDATA_EXTERN NSString * const NSDeletedObjectsKey;
COREDATA_EXTERN NSString * const NSRefreshedObjectsKey;
COREDATA_EXTERN NSString * const NSInvalidatedObjectsKey;
COREDATA_EXTERN NSString * const NSInvalidatedAllObjectsKey;

/* The merge policies. */
COREDATA_EXTERN id NSErrorMergePolicy;
COREDATA_EXTERN id NSMergeByPropertyStoreTrumpMergePolicy;
COREDATA_EXTERN id NSMergeByPropertyObjectTrumpMergePolicy;
COREDATA_EXTERN id NSOverwriteMergePolicy;
COREDATA_EXTERN id NSRollbackMergePolicy;

@interface NSManagedObjectContext : NSObject <NSCoding, NSLocking>
{
@private
	void *_retro_NSManagedObjectContext_reserved[32];
}
- (void)setPersistentStoreCoordinator:(NSPersistentStoreCoordinator *)coordinator;
- (NSPersistentStoreCoordinator *)persistentStoreCoordinator;
- (void)setUndoManager:(NSUndoManager *)undoManager;
- (NSUndoManager *)undoManager;
- (BOOL)hasChanges;
- (NSManagedObject *)objectRegisteredForID:(NSManagedObjectID *)objectID;
- (NSManagedObject *)objectWithID:(NSManagedObjectID *)objectID;
- (NSArray *)executeFetchRequest:(NSFetchRequest *)request error:(NSError **)error;
- (void)insertObject:(NSManagedObject *)object;
- (void)deleteObject:(NSManagedObject *)object;
- (void)refreshObject:(NSManagedObject *)object mergeChanges:(BOOL)flag;
- (void)detectConflictsForObject:(NSManagedObject *)object;
- (void)observeValueForKeyPath:(NSString *)keyPath ofObject:(id)object change:(NSDictionary *)change context:(void *)context;
- (void)processPendingChanges;
- (void)assignObject:(id)object toPersistentStore:(id)store;
- (NSSet *)insertedObjects;
- (NSSet *)updatedObjects;
- (NSSet *)deletedObjects;
- (NSSet *)registeredObjects;
- (void)undo;
- (void)redo;
- (void)reset;
- (void)rollback;
- (BOOL)save:(NSError **)error;
- (void)lock;
- (void)unlock;
- (BOOL)tryLock;
- (BOOL)propagatesDeletesAtEndOfEvent;
- (void)setPropagatesDeletesAtEndOfEvent:(BOOL)flag;
- (BOOL)retainsRegisteredObjects;
- (void)setRetainsRegisteredObjects:(BOOL)flag;
- (NSTimeInterval)stalenessInterval;
- (void)setStalenessInterval:(NSTimeInterval)expiration;
- (void)setMergePolicy:(id)mergePolicy;
- (id)mergePolicy;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (BOOL)obtainPermanentIDsForObjects:(NSArray *)objects error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)mergeChangesFromContextDidSaveNotification:(NSNotification *)notification AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSUInteger)countForFetchRequest:(NSFetchRequest *)request error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
