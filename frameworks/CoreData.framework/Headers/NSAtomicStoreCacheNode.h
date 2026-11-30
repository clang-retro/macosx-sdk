/*
 * NSAtomicStoreCacheNode.h: one object of an atomic store (Mac OS X
 * 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSManagedObjectID;

@interface NSAtomicStoreCacheNode : NSObject
{
@private
	NSManagedObjectID *_objectID;
	unsigned int _versionNumber;
	NSMutableDictionary *_propertyCache;
	void *_reserved1;
}
- (id)initWithObjectID:(NSManagedObjectID *)moid;
- (NSManagedObjectID *)objectID;
- (NSMutableDictionary *)propertyCache;
- (void)setPropertyCache:(NSMutableDictionary *)propertyCache;
- (id)valueForKey:(NSString *)key;
- (void)setValue:(id)value forKey:(NSString *)key;
@end
#endif
