/*
 * CSSearchQuery.h: a search of the items of the app in the index.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Spotlight documentation.
 */
#import <CoreSpotlight/CSBase.h>

@class CSSearchableItem;

/* The error domain of a query. */
CORESPOTLIGHT_EXPORT NSString * const CSSearchQueryErrorDomain;

enum {
	CSSearchQueryErrorCodeUnknown = -2000,
	CSSearchQueryErrorCodeIndexUnreachable = -2001,
	CSSearchQueryErrorCodeInvalidQuery = -2002,
	CSSearchQueryErrorCodeCancelled = -2003
};
typedef NSInteger CSSearchQueryErrorCode;

@interface CSSearchQuery : NSObject
- (instancetype)initWithQueryString:(NSString *)queryString attributes:(NSArray *)attributes;
@property (getter=isCancelled, readonly) BOOL cancelled;
@property (readonly) NSUInteger foundItemCount;
@property (copy) void (^foundItemsHandler)(NSArray *items);
@property (copy) void (^completionHandler)(NSError *error);
@property (copy) NSArray *protectionClasses;
- (void)start;
- (void)cancel;
@end
