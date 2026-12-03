/*
 * NSPersistentStoreRequest.h: a request that a context sends to its
 * persistent stores (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreData/CoreDataDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* The types of a request. */
enum {
	NSFetchRequestType = 1,
	NSSaveRequestType
};
typedef NSUInteger NSPersistentStoreRequestType;

/* A request to the stores. */
@interface NSPersistentStoreRequest : NSObject <NSCopying> {
@private
	void *_retro_NSPersistentStoreRequest_reserved[2];
}
/* Get and set the stores that the request uses. */
- (NSArray *)affectedStores;
- (void)setAffectedStores:(NSArray *)stores;
/* Return the type of the request. */
- (NSPersistentStoreRequestType)requestType;
@end

#endif
