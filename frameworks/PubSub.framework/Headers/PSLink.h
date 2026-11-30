/*
 * PSLink.h: a link from a feed or an entry to another resource.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Publication Subscription documentation.
 */
#import <Foundation/Foundation.h>

@interface PSLink : NSObject
{
@private
	id _internal;
	void *_retro_PSLink_reserved[5];
}
- (NSURL *)URL;
- (NSString *)title;
- (NSString *)MIMEType;
- (NSString *)relation;
@end
