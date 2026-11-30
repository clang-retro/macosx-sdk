/*
 * PSFeed.h: an RSS or Atom feed, its entries and its notifications.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Publication Subscription documentation.
 */
#import <Foundation/Foundation.h>

@class PSFeedSettings;

/* The format of a feed. */
typedef enum {
	PSUnknownFormat,
	PSRSSFormat,
	PSAtomFormat
} PSFeedFormat;

/* Posted when a feed starts or stops a refresh. */
extern NSString * const PSFeedRefreshingNotification;
/* Posted when the entries of a feed change. The user info has the
   entries in the keys that follow. */
extern NSString * const PSFeedEntriesChangedNotification;
extern NSString * const PSFeedAddedEntriesKey;
extern NSString * const PSFeedRemovedEntriesKey;
extern NSString * const PSFeedUpdatedEntriesKey;
extern NSString * const PSFeedDidChangeEntryFlagsKey;

@interface PSFeed : NSObject
{
@private
	id _internal;
}
- (id)initWithURL:(NSURL *)url;
- (id)initWithData:(NSData *)data URL:(NSURL *)url;
- (NSString *)identifier;
- (NSURL *)URL;
- (NSURL *)alternateURL;
- (PSFeedFormat)feedFormat;
- (NSString *)title;
- (NSString *)subtitle;
- (NSString *)rights;
- (NSURL *)iconURL;
- (NSURL *)logoURL;
- (NSArray *)authors;
- (NSDate *)dateUpdated;
- (NSDate *)lastUpdatedDate;
- (NSError *)lastError;
- (BOOL)isRefreshing;
- (BOOL)refresh:(NSError **)error;
- (NSArray *)entries;
- (NSEnumerator *)entryEnumeratorSortedBy:(NSArray *)sortDescriptors;
- (NSUInteger)unreadCount;
- (PSFeedSettings *)settings;
- (void)setSettings:(PSFeedSettings *)settings;
- (NSXMLDocument *)XMLRepresentation;
@end
