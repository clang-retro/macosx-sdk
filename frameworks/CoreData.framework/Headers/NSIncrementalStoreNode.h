/*
 * NSIncrementalStoreNode.h: the values of one object in an incremental
 * store (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreData/CoreDataDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class NSManagedObjectID, NSPropertyDescription;

/* The cached values of one object. */
@interface NSIncrementalStoreNode : NSObject {
@private
	void *_retro_NSIncrementalStoreNode_reserved[3];
}
/* Make a node for OBJECTID with VALUES (property name to value) and
   the version VERSION. */
- (id)initWithObjectID:(NSManagedObjectID *)objectID withValues:(NSDictionary *)values version:(uint64_t)version;
/* Change the values and the version. */
- (void)updateWithValues:(NSDictionary *)values version:(uint64_t)version;
/* Return the object ID, the version and the value of PROP. */
- (NSManagedObjectID *)objectID;
- (uint64_t)version;
- (id)valueForPropertyDescription:(NSPropertyDescription *)prop;
@end

#endif
