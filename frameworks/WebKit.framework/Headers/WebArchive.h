/*
 * WebArchive.h: a web page and its resources as one object (Mac OS X
 * 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <AppKit/AppKit.h>

@class WebArchivePrivate;
@class WebResource;

/* The pasteboard type of a web archive. */
extern NSString *WebArchivePboardType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

@interface WebArchive : NSObject <NSCoding, NSCopying>
{
@private
	WebArchivePrivate *_private;
}
- (id)initWithMainResource:(WebResource *)mainResource subresources:(NSArray *)subresources subframeArchives:(NSArray *)subframeArchives;
- (id)initWithData:(NSData *)data;
- (WebResource *)mainResource;
- (NSArray *)subresources;
- (NSArray *)subframeArchives;
- (NSData *)data;
@end
