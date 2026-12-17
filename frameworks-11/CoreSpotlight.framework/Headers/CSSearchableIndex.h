/*
 * CSSearchableIndex.h: the index of the items of an app.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Spotlight documentation.
 */
#import <CoreSpotlight/CSBase.h>

@class CSSearchableIndex;

/* The error domain of the index. */
CORESPOTLIGHT_EXPORT NSString * const CSIndexErrorDomain;

enum {
	CSIndexErrorCodeUnknownError = -1,
	CSIndexErrorCodeIndexUnavailableError = -1000,
	CSIndexErrorCodeInvalidItemError = -1001,
	CSIndexErrorCodeInvalidClientStateError = -1002,
	CSIndexErrorCodeRemoteConnectionError = -1003,
	CSIndexErrorCodeQuotaExceeded = -1004,
	CSIndexErrorCodeIndexingUnsupported = -1005
};
typedef NSInteger CSIndexErrorCode;

/* The object that indexes the items again when the index asks. */
@protocol CSSearchableIndexDelegate <NSObject>
@required
- (void)searchableIndex:(CSSearchableIndex *)searchableIndex
		reindexAllSearchableItemsWithAcknowledgementHandler:(void (^)(void))acknowledgementHandler;
- (void)searchableIndex:(CSSearchableIndex *)searchableIndex
		reindexSearchableItemsWithIdentifiers:(NSArray *)identifiers
		acknowledgementHandler:(void (^)(void))acknowledgementHandler;
@end

@interface CSSearchableIndex : NSObject
@property (weak) id <CSSearchableIndexDelegate> indexDelegate;
+ (BOOL)isIndexingAvailable;
+ (instancetype)defaultSearchableIndex;
- (instancetype)initWithName:(NSString *)name;
- (instancetype)initWithName:(NSString *)name protectionClass:(NSString *)protectionClass;
- (void)indexSearchableItems:(NSArray *)items completionHandler:(void (^)(NSError *error))completionHandler;
- (void)deleteSearchableItemsWithIdentifiers:(NSArray *)identifiers
		completionHandler:(void (^)(NSError *error))completionHandler;
- (void)deleteSearchableItemsWithDomainIdentifiers:(NSArray *)domainIdentifiers
		completionHandler:(void (^)(NSError *error))completionHandler;
- (void)deleteAllSearchableItemsWithCompletionHandler:(void (^)(NSError *error))completionHandler;
- (void)beginIndexBatch;
- (void)endIndexBatchWithClientState:(NSData *)clientState
		completionHandler:(void (^)(NSError *error))completionHandler;
- (void)fetchLastClientStateWithCompletionHandler:(void (^)(NSData *clientState, NSError *error))completionHandler;
@end
