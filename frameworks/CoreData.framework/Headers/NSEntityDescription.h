/*
 * NSEntityDescription.h: the description of an entity of a managed
 * object model (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>

@class NSManagedObjectContext;
@class NSManagedObjectModel;
@class NSManagedObject;

@interface NSEntityDescription : NSObject <NSCoding, NSCopying>
{
@private
	void *_retro_NSEntityDescription_reserved[20];
}
+ (NSEntityDescription *)entityForName:(NSString *)entityName inManagedObjectContext:(NSManagedObjectContext *)context;
+ (id)insertNewObjectForEntityForName:(NSString *)entityName inManagedObjectContext:(NSManagedObjectContext *)context;
- (NSManagedObjectModel *)managedObjectModel;
- (NSString *)managedObjectClassName;
- (void)setManagedObjectClassName:(NSString *)name;
- (NSString *)name;
- (void)setName:(NSString *)name;
- (BOOL)isAbstract;
- (void)setAbstract:(BOOL)flag;
- (NSDictionary *)subentitiesByName;
- (NSArray *)subentities;
- (void)setSubentities:(NSArray *)array;
- (NSEntityDescription *)superentity;
- (NSDictionary *)propertiesByName;
- (NSArray *)properties;
- (void)setProperties:(NSArray *)properties;
- (NSDictionary *)userInfo;
- (void)setUserInfo:(NSDictionary *)dictionary;
- (NSDictionary *)attributesByName;
- (NSDictionary *)relationshipsByName;
- (NSArray *)relationshipsWithDestinationEntity:(NSEntityDescription *)entity;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (BOOL)isKindOfEntity:(NSEntityDescription *)entity AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSData *)versionHash AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)versionHashModifier AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setVersionHashModifier:(NSString *)modifierString AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
