/*
 * NSMappingModel.h: the mapping from one managed object model to
 * another, for a migration (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSManagedObjectModel;

@interface NSMappingModel : NSObject
{
@private
	void *_retro_NSMappingModel_reserved[6];
}
+ (NSMappingModel *)mappingModelFromBundles:(NSArray *)bundles forSourceModel:(NSManagedObjectModel *)sourceModel destinationModel:(NSManagedObjectModel *)destinationModel;
- (id)initWithContentsOfURL:(NSURL *)url;
- (NSArray *)entityMappings;
- (void)setEntityMappings:(NSArray *)mappings;
- (NSDictionary *)entityMappingsByName;
@end
#endif
