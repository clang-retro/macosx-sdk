/*
 * WebDownload.h: a download that can show the authentication sheet of
 * a window.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <AppKit/AppKit.h>

@class WebDownloadInternal;

@interface WebDownload : NSURLDownload
{
@private
	WebDownloadInternal *_webInternal;
}
@end

/* The optional method of the delegate of a WebDownload. */
@interface NSObject (WebDownloadDelegate)
- (NSWindow *)downloadWindowForAuthenticationSheet:(WebDownload *)download;
@end
