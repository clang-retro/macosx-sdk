/*
 * NSMigrationManager.h: the object that migrates a persistent store to
 * a new model (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSEntityDescription;
@class NSEntityMapping;
@class NSManagedObjectContext;
@class NSManagedObjectModel;
@class NSMappingModel;

@interface NSMigrationManager : NSObject
{
@private
	void *_retro_NSMigrationManager_reserved[16];
}
- (id)initWithSourceModel:(NSManagedObjectModel *)sourceModel destinationModel:(NSManagedObjectModel *)destinationModel;
- (BOOL)migrateStoreFromURL:(NSURL *)sourceURL type:(NSString *)sStoreType options:(NSDictionary *)sOptions withMappingModel:(NSMappingModel *)mappings toDestinationURL:(NSURL *)dURL destinationType:(NSString *)dStoreType destinationOptions:(NSDictionary *)dOptions error:(NSError **)error;
- (void)reset;
- (NSMappingModel *)mappingModel;
- (NSManagedObjectModel *)sourceModel;
- (NSManagedObjectModel *)destinationModel;
- (NSManagedObjectContext *)sourceContext;
- (NSManagedObjectContext *)destinationContext;
- (NSEntityDescription *)sourceEntityForEntityMapping:(NSEntityMapping *)mEntity;
- (NSEntityDescription *)destinationEntityForEntityMapping:(NSEntityMapping *)mEntity;
- (void)associateSourceInstance:(id)sourceInstance withDestinationInstance:(id)destinationInstance forEntityMapping:(NSEntityMapping *)entityMapping;
- (NSArray *)destinationInstancesForEntityMappingNamed:(NSString *)mappingName sourceInstances:(NSArray *)sourceInstances;
- (NSArray *)sourceInstancesForEntityMappingNamed:(NSString *)mappingName destinationInstances:(NSArray *)destinationInstances;
- (NSEntityMapping *)currentEntityMapping;
- (float)migrationProgress;
- (NSDictionary *)userInfo;
- (void)setUserInfo:(NSDictionary *)dict;
- (void)cancelMigrationWithError:(NSError *)error;
@end
#endif
