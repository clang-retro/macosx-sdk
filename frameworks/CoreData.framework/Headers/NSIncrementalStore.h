/*
 * NSIncrementalStore.h: the abstract class of a persistent store that
 * loads its data on request (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreData/NSPersistentStore.h>
#import <CoreData/NSPersistentStoreRequest.h>
#import <CoreData/NSIncrementalStoreNode.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class NSEntityDescription, NSManagedObjectContext, NSManagedObjectID, NSRelationshipDescription;

/* An incremental store. Subclasses override the methods. */
@interface NSIncrementalStore : NSPersistentStore {
@private
	void *_retro_NSIncrementalStore_reserved[2];
}
/* Load the metadata of the store. */
- (BOOL)loadMetadata:(NSError **)error;
/* Run REQUEST for CONTEXT and return its result. */
- (id)executeRequest:(NSPersistentStoreRequest *)request withContext:(NSManagedObjectContext *)context error:(NSError **)error;
/* Return the values of the object OBJECTID. */
- (NSIncrementalStoreNode *)newValuesForObjectWithID:(NSManagedObjectID *)objectID withContext:(NSManagedObjectContext *)context error:(NSError **)error;
/* Return the destination of RELATIONSHIP of the object OBJECTID. */
- (id)newValueForRelationship:(NSRelationshipDescription *)relationship forObjectWithID:(NSManagedObjectID *)objectID withContext:(NSManagedObjectContext *)context error:(NSError **)error;
/* Return the identifier of a new store at STOREURL. */
+ (id)identifierForNewStoreAtURL:(NSURL *)storeURL;
/* Return the permanent IDs of ARRAY, new objects. */
- (NSArray *)obtainPermanentIDsForObjects:(NSArray *)array error:(NSError **)error;
/* Tell the store about the objects that contexts register. */
- (void)managedObjectContextDidRegisterObjectsWithIDs:(NSArray *)objectIDs;
- (void)managedObjectContextDidUnregisterObjectsWithIDs:(NSArray *)objectIDs;
/* Make the object ID of ENTITY with the reference DATA, and return the
   reference of OBJECTID. */
- (NSManagedObjectID *)newObjectIDForEntity:(NSEntityDescription *)entity referenceObject:(id)data;
- (id)referenceObjectForObjectID:(NSManagedObjectID *)objectID;
@end

#endif
