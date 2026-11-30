/*
 * PSClient.h: a client of the feed subscription agent. Each application
 * has its own feeds and settings.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Publication Subscription documentation.
 */
#import <Foundation/Foundation.h>

#import <PubSub/PSEnclosure.h>
@class PSEntry;
@class PSFeed;
@class PSFeedSettings;

@interface PSClient : NSObject
{
@private
	id _internal;
}
+ (PSClient *)applicationClient;
+ (PSClient *)clientForBundleIdentifier:(NSString *)bundleIdentifier;
+ (NSArray *)allClients;
- (NSString *)bundleIdentifier;
- (BOOL)isPrivate;
- (void)setPrivate:(BOOL)flag;
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (PSFeedSettings *)settings;
- (void)setSettings:(PSFeedSettings *)settings;
- (NSArray *)feeds;
- (PSFeed *)feedWithURL:(NSURL *)url;
- (PSFeed *)feedWithIdentifier:(NSString *)identifier;
- (BOOL)addFeed:(PSFeed *)feed;
- (PSFeed *)addFeedWithURL:(NSURL *)url;
- (BOOL)removeFeed:(PSFeed *)feed;
- (PSEntry *)entryWithIdentifier:(NSString *)identifier;
@end

/* The methods that the delegate of a client can have. */
@interface NSObject (PSClientDelegate)
- (void)feedDidBeginRefresh:(PSFeed *)feed;
- (void)feedDidEndRefresh:(PSFeed *)feed;
- (void)feed:(PSFeed *)feed didAddEntries:(NSArray *)entries;
- (void)feed:(PSFeed *)feed didRemoveEntriesWithIdentifiers:(NSArray *)identifiers;
- (void)feed:(PSFeed *)feed didUpdateEntries:(NSArray *)entries;
- (void)feed:(PSFeed *)feed didChangeFlagsInEntries:(NSArray *)entries;
- (void)enclosure:(PSEnclosure *)enclosure downloadStateDidChange:(PSEnclosureDownloadState)state;
@end
