/*
 * NSAtomicStore.h: the base class of the stores that read and write all
 * their data at one time (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreData/NSPersistentStore.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSAtomicStoreCacheNode;
@class NSEntityDescription;
@class NSManagedObject;
@class NSManagedObjectID;
@class NSPersistentStoreCoordinator;

@interface NSAtomicStore : NSPersistentStore
{
@private
	NSMutableDictionary *_nodeCache;
	NSMutableDictionary *_entityCache;
	NSMutableDictionary *_storeMetadata;
	int _nextReference;
	void *_reserved4;
	void *_reserved5;
}
- (id)initWithPersistentStoreCoordinator:(NSPersistentStoreCoordinator *)coordinator configurationName:(NSString *)configurationName URL:(NSURL *)url options:(NSDictionary *)options;
- (BOOL)load:(NSError **)error;
- (BOOL)save:(NSError **)error;
- (NSAtomicStoreCacheNode *)newCacheNodeForManagedObject:(NSManagedObject *)managedObject;
- (void)updateCacheNode:(NSAtomicStoreCacheNode *)node fromManagedObject:(NSManagedObject *)managedObject;
- (NSSet *)cacheNodes;
- (void)addCacheNodes:(NSSet *)cacheNodes;
- (void)willRemoveCacheNodes:(NSSet *)cacheNodes;
- (NSAtomicStoreCacheNode *)cacheNodeForObjectID:(NSManagedObjectID *)objectID;
- (NSManagedObjectID *)objectIDForEntity:(NSEntityDescription *)entity referenceObject:(id)data;
- (id)newReferenceObjectForManagedObject:(NSManagedObject *)managedObject;
- (id)referenceObjectForObjectID:(NSManagedObjectID *)objectID;
@end
#endif
