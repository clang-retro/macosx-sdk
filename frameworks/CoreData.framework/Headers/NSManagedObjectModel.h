/*
 * NSManagedObjectModel.h: a model: the entities and configurations of
 * an object graph (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>

@class NSFetchRequest;

@interface NSManagedObjectModel : NSObject <NSCoding, NSCopying>
{
@private
	void *_retro_NSManagedObjectModel_reserved[10];
}
+ (NSManagedObjectModel *)mergedModelFromBundles:(NSArray *)bundles;
+ (NSManagedObjectModel *)modelByMergingModels:(NSArray *)models;
- (id)init;
- (id)initWithContentsOfURL:(NSURL *)url;
- (NSDictionary *)entitiesByName;
- (NSArray *)entities;
- (void)setEntities:(NSArray *)entities;
- (NSArray *)configurations;
- (NSArray *)entitiesForConfiguration:(NSString *)configuration;
- (void)setEntities:(NSArray *)entities forConfiguration:(NSString *)configuration;
- (void)setFetchRequestTemplate:(NSFetchRequest *)fetchRequestTemplate forName:(NSString *)name;
- (NSFetchRequest *)fetchRequestTemplateForName:(NSString *)name;
- (NSFetchRequest *)fetchRequestFromTemplateWithName:(NSString *)name substitutionVariables:(NSDictionary *)variables;
- (NSDictionary *)localizationDictionary;
- (void)setLocalizationDictionary:(NSDictionary *)localizationDictionary;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
+ (NSManagedObjectModel *)mergedModelFromBundles:(NSArray *)bundles forStoreMetadata:(NSDictionary *)metadata AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (NSManagedObjectModel *)modelByMergingModels:(NSArray *)models forStoreMetadata:(NSDictionary *)metadata AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSDictionary *)fetchRequestTemplatesByName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSSet *)versionIdentifiers AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setVersionIdentifiers:(NSSet *)identifiers AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isConfiguration:(NSString *)configuration compatibleWithStoreMetadata:(NSDictionary *)metadata AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSDictionary *)entityVersionHashesByName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
