/*
 * PSContent.h: the text of an entry, as HTML or as plain text.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Publication Subscription documentation.
 */
#import <Foundation/Foundation.h>

@interface PSContent : NSObject
{
@private
	id _internal;
}
+ (PSContent *)contentWithHTMLString:(NSString *)html;
+ (PSContent *)contentWithPlainTextString:(NSString *)text;
- (NSString *)HTMLString;
- (NSString *)plainTextString;
@end
