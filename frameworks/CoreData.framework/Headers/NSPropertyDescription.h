/*
 * NSPropertyDescription.h: the base class of the descriptions of the
 * attributes and relationships of an entity (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>

@class NSEntityDescription;

@interface NSPropertyDescription : NSObject <NSCoding, NSCopying>
{
@private
	void *_retro_NSPropertyDescription_reserved[11];
}
- (NSEntityDescription *)entity;
- (NSString *)name;
- (void)setName:(NSString *)name;
- (BOOL)isOptional;
- (void)setOptional:(BOOL)flag;
- (BOOL)isTransient;
- (void)setTransient:(BOOL)flag;
- (NSArray *)validationPredicates;
- (NSArray *)validationWarnings;
- (void)setValidationPredicates:(NSArray *)validationPredicates withValidationWarnings:(NSArray *)validationWarnings;
- (NSDictionary *)userInfo;
- (void)setUserInfo:(NSDictionary *)dictionary;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (BOOL)isIndexed AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setIndexed:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSData *)versionHash AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)versionHashModifier AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setVersionHashModifier:(NSString *)modifierString AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
