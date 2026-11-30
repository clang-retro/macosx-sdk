/*
 * NSPropertyMapping.h: how the value of one property is made in a
 * migration (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@interface NSPropertyMapping : NSObject
{
@private
	void *_retro_NSPropertyMapping_reserved[6];
}
- (NSString *)name;
- (void)setName:(NSString *)name;
- (NSExpression *)valueExpression;
- (void)setValueExpression:(NSExpression *)expression;
- (NSDictionary *)userInfo;
- (void)setUserInfo:(NSDictionary *)userInfo;
@end
#endif
