/*
 * NSEntityMapping.h: how the objects of one entity become objects of
 * another entity in a migration (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The kinds of entity mappings. */
enum {
	NSUndefinedEntityMappingType = 0x00,
	NSCustomEntityMappingType = 0x01,
	NSAddEntityMappingType = 0x02,
	NSRemoveEntityMappingType = 0x03,
	NSCopyEntityMappingType = 0x04,
	NSTransformEntityMappingType = 0x05
};
typedef NSUInteger NSEntityMappingType;

@interface NSEntityMapping : NSObject
{
@private
	void *_retro_NSEntityMapping_reserved[15];
}
- (NSString *)name;
- (void)setName:(NSString *)name;
- (NSEntityMappingType)mappingType;
- (void)setMappingType:(NSEntityMappingType)type;
- (NSString *)sourceEntityName;
- (void)setSourceEntityName:(NSString *)name;
- (NSData *)sourceEntityVersionHash;
- (void)setSourceEntityVersionHash:(NSData *)vhash;
- (NSString *)destinationEntityName;
- (void)setDestinationEntityName:(NSString *)name;
- (NSData *)destinationEntityVersionHash;
- (void)setDestinationEntityVersionHash:(NSData *)vhash;
- (NSArray *)attributeMappings;
- (void)setAttributeMappings:(NSArray *)mappings;
- (NSArray *)relationshipMappings;
- (void)setRelationshipMappings:(NSArray *)mappings;
- (NSExpression *)sourceExpression;
- (void)setSourceExpression:(NSExpression *)source;
- (NSDictionary *)userInfo;
- (void)setUserInfo:(NSDictionary *)dict;
- (NSString *)entityMigrationPolicyClassName;
- (void)setEntityMigrationPolicyClassName:(NSString *)name;
@end
#endif
