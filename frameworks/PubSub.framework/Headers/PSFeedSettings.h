/*
 * PSFeedSettings.h: the refresh, expiration and download settings of a
 * client or of a feed.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Publication Subscription documentation.
 */
#import <Foundation/Foundation.h>

@interface PSFeedSettings : NSObject <NSCopying>
{
@private
	id _internal;
}
- (BOOL)refreshesInBackground;
- (void)setRefreshesInBackground:(BOOL)flag;
- (NSTimeInterval)refreshInterval;
- (void)setRefreshInterval:(NSTimeInterval)interval;
- (NSTimeInterval)expirationInterval;
- (void)setExpirationInterval:(NSTimeInterval)interval;
- (BOOL)downloadsEnclosures;
- (void)setDownloadsEnclosures:(BOOL)flag;
- (NSArray *)enclosureTypes;
- (void)setEnclosureTypes:(NSArray *)types;
- (long long)maxEnclosureSize;
- (void)setMaxEnclosureSize:(long long)size;
@end
