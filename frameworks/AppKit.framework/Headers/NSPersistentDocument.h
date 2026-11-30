/*
 * NSPersistentDocument.h: a document that keeps its data in a Core
 * Data persistent store (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSDocument.h>

@class NSDictionary, NSError, NSManagedObjectContext, NSManagedObjectModel, NSString, NSURL;

/* A document with a managed object context. */
@interface NSPersistentDocument : NSDocument {
@private
	void *_retro_NSPersistentDocument_reserved[7];
}
- (NSManagedObjectContext *)managedObjectContext;
- (void)setManagedObjectContext:(NSManagedObjectContext *)managedObjectContext;
- (NSManagedObjectModel *)managedObjectModel;
- (BOOL)configurePersistentStoreCoordinatorForURL:(NSURL *)url ofType:(NSString *)fileType error:(NSError **)error;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (BOOL)configurePersistentStoreCoordinatorForURL:(NSURL *)url ofType:(NSString *)fileType modelConfiguration:(NSString *)configuration storeOptions:(NSDictionary *)storeOptions error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
- (NSString *)persistentStoreTypeForFileType:(NSString *)fileType;
- (BOOL)writeToURL:(NSURL *)absoluteURL ofType:(NSString *)typeName forSaveOperation:(NSSaveOperationType)saveOperation originalContentsURL:(NSURL *)absoluteOriginalContentsURL error:(NSError **)error;
- (BOOL)readFromURL:(NSURL *)absoluteURL ofType:(NSString *)typeName error:(NSError **)error;
- (BOOL)revertToContentsOfURL:(NSURL *)inAbsoluteURL ofType:(NSString *)inTypeName error:(NSError **)outError;
@end
