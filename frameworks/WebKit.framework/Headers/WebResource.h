/*
 * WebResource.h: one resource of a web page (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>

@class WebResourcePrivate;

@interface WebResource : NSObject <NSCoding, NSCopying>
{
@private
	WebResourcePrivate *_private;
}
- (id)initWithData:(NSData *)data URL:(NSURL *)URL MIMEType:(NSString *)MIMEType textEncodingName:(NSString *)textEncodingName frameName:(NSString *)frameName;
- (NSData *)data;
- (NSURL *)URL;
- (NSString *)MIMEType;
- (NSString *)textEncodingName;
- (NSString *)frameName;
@end
