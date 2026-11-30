/*
 * PSEntry.h: an entry (an item or an article) of a feed.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Publication Subscription documentation.
 */
#import <Foundation/Foundation.h>

@class PSContent;
@class PSFeed;

@interface PSEntry : NSObject
{
@private
	id _internal;
}
- (NSString *)identifier;
- (PSFeed *)feed;
- (NSURL *)baseURL;
- (NSURL *)alternateURL;
- (NSString *)title;
- (NSString *)titleForDisplay;
- (PSContent *)summary;
- (PSContent *)content;
- (NSString *)rights;
- (NSArray *)authors;
- (NSString *)authorsForDisplay;
- (NSArray *)enclosures;
- (NSDate *)datePublished;
- (NSDate *)dateUpdated;
- (NSDate *)dateCreated;
- (NSDate *)dateForDisplay;
- (NSDate *)localDateCreated;
- (NSDate *)localDateUpdated;
- (BOOL)isCurrent;
- (BOOL)isRead;
- (void)setRead:(BOOL)flag;
- (BOOL)isFlagged;
- (void)setFlagged:(BOOL)flag;
- (NSXMLElement *)XMLRepresentation;
@end
