/*
 * PSEnclosure.h: a file that an entry refers to, such as a podcast
 * episode, and its download.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Publication Subscription documentation.
 */
#import <Foundation/Foundation.h>

/* The download state of an enclosure. */
typedef enum {
	PSEnclosureDownloadIsIdle,
	PSEnclosureDownloadIsQueued,
	PSEnclosureDownloadIsActive,
	PSEnclosureDownloadDidFinish,
	PSEnclosureDownloadDidFail,
	PSEnclosureDownloadWasDeleted
} PSEnclosureDownloadState;

/* Posted when the download state of an enclosure changes. */
extern NSString * const PSEnclosureDownloadStateDidChangeNotification;

@interface PSEnclosure : NSObject
{
@private
	id _internal;
}
- (NSURL *)URL;
- (NSString *)type;
- (long long)length;
- (PSEnclosureDownloadState)downloadState;
- (float)downloadProgress;
- (NSString *)downloadedPath;
- (NSError *)lastError;
- (BOOL)download:(NSError **)error;
- (void)cancelDownload;
@end
