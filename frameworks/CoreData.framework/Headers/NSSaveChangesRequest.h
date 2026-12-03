/*
 * NSSaveChangesRequest.h: the request that saves the changes of a
 * context (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <CoreData/NSPersistentStoreRequest.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* A save request: the objects that the save inserts, updates, deletes
   and locks. */
@interface NSSaveChangesRequest : NSPersistentStoreRequest {
@private
	void *_retro_NSSaveChangesRequest_reserved[4];
}
/* Make a request with the sets of objects. */
- (id)initWithInsertedObjects:(NSSet *)insertedObjects updatedObjects:(NSSet *)updatedObjects deletedObjects:(NSSet *)deletedObjects lockedObjects:(NSSet *)lockedObjects;
/* Return the sets of objects. */
- (NSSet *)insertedObjects;
- (NSSet *)updatedObjects;
- (NSSet *)deletedObjects;
- (NSSet *)lockedObjects;
@end

#endif
