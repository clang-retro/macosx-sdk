/*
 * NSPersistentStore.h: the base class of the persistent stores (Mac OS
 * X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSPersistentStoreCoordinator;

@interface NSPersistentStore : NSObject
{
@private
	NSPersistentStoreCoordinator *_coordinator;
	NSString *_configurationName;
	NSURL *_url;
	NSDictionary *_options;
	id _oidFactories[16];
	void *_defaultFaultHandler;
	unsigned int _flags;
	void *_temporaryIDClass;
	void *_reserved2;
	void *_reserved3;
}
+ (NSDictionary *)metadataForPersistentStoreWithURL:(NSURL *)url error:(NSError **)error;
+ (BOOL)setMetadata:(NSDictionary *)metadata forPersistentStoreWithURL:(NSURL *)url error:(NSError **)error;
- (id)initWithPersistentStoreCoordinator:(NSPersistentStoreCoordinator *)root configurationName:(NSString *)name URL:(NSURL *)url options:(NSDictionary *)options;
- (NSPersistentStoreCoordinator *)persistentStoreCoordinator;
- (NSString *)configurationName;
- (NSDictionary *)options;
- (NSURL *)URL;
- (void)setURL:(NSURL *)url;
- (NSString *)identifier;
- (void)setIdentifier:(NSString *)identifier;
- (NSString *)type;
- (BOOL)isReadOnly;
- (void)setReadOnly:(BOOL)flag;
- (NSDictionary *)metadata;
- (void)setMetadata:(NSDictionary *)storeMetadata;
- (void)willRemoveFromPersistentStoreCoordinator:(NSPersistentStoreCoordinator *)coordinator;
- (void)didAddToPersistentStoreCoordinator:(NSPersistentStoreCoordinator *)coordinator;
@end
#endif
