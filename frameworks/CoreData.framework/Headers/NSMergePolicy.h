/*
 * NSMergePolicy.h: the merge policies of a context and the conflicts
 * that they solve (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreData/CoreDataDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class NSManagedObject;

/* The types of the standard merge policies. */
enum {
	NSErrorMergePolicyType = 0x00,
	NSMergeByPropertyStoreTrumpMergePolicyType = 0x01,
	NSMergeByPropertyObjectTrumpMergePolicyType = 0x02,
	NSOverwriteMergePolicyType = 0x03,
	NSRollbackMergePolicyType = 0x04
};
typedef NSUInteger NSMergePolicyType;

/* One conflict: an object whose values differ from the values of the
   store or of the cache. */
@interface NSMergeConflict : NSObject {
@private
	void *_retro_NSMergeConflict_reserved[6];
}
/* Return the object, the versions and the snapshots of the conflict. */
- (NSManagedObject *)sourceObject;
- (NSDictionary *)objectSnapshot;
- (NSDictionary *)cachedSnapshot;
- (NSDictionary *)persistedSnapshot;
- (NSUInteger)newVersionNumber;
- (NSUInteger)oldVersionNumber;
/* Make a conflict. */
- (id)initWithSource:(NSManagedObject *)srcObject newVersion:(NSUInteger)newvers oldVersion:(NSUInteger)oldvers cachedSnapshot:(NSDictionary *)cachesnap persistedSnapshot:(NSDictionary *)persnap;
@end

/* A merge policy. Subclasses can change how it solves conflicts. */
@interface NSMergePolicy : NSObject {
@private
	void *_retro_NSMergePolicy_reserved[3];
}
/* Return the type of the policy. */
- (NSMergePolicyType)mergeType;
/* Make a policy of TYPE. */
- (id)initWithMergeType:(NSMergePolicyType)ty;
/* Solve the conflicts of LIST, an array of NSMergeConflict. */
- (BOOL)resolveConflicts:(NSArray *)list error:(NSError **)error;
@end

#endif
