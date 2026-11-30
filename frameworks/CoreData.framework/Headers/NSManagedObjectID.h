/*
 * NSManagedObjectID.h: the identifier of a managed object (Mac OS X
 * 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>

@class NSEntityDescription;
@class NSPersistentStore;

@interface NSManagedObjectID : NSObject <NSCopying>
- (NSEntityDescription *)entity;
- (id)persistentStore;
- (BOOL)isTemporaryID;
- (NSURL *)URIRepresentation;
@end
