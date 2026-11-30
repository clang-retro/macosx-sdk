/*
 * PSAuthor.h: the author of a feed or of an entry.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Publication Subscription documentation.
 */
#import <Foundation/Foundation.h>

@class ABPerson;

@interface PSAuthor : NSObject
{
@private
	id _internal;
}
+ (PSAuthor *)authorForPerson:(ABPerson *)person;
- (NSString *)name;
- (NSString *)firstName;
- (NSString *)lastName;
- (NSString *)email;
- (NSURL *)URL;
- (ABPerson *)person;
@end
