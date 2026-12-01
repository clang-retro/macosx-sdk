/*
 * NSMetadata.h: Spotlight metadata queries (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSDate.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

@class NSArray, NSDictionary, NSPredicate, NSString, NSMetadataItem;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@protocol NSMetadataQueryDelegate;
#endif

/* A live query of the Spotlight index. */
@interface NSMetadataQuery : NSObject {
@private
	NSUInteger _retro_flags;
	NSTimeInterval _retro_interval;
	id _retro_private[11];
	void *_retro_reserved;
}
- (id)init;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (id <NSMetadataQueryDelegate>)delegate;
- (void)setDelegate:(id <NSMetadataQueryDelegate>)delegate;
#else
- (id)delegate;
- (void)setDelegate:(id)delegate;
#endif
- (NSPredicate *)predicate;
- (void)setPredicate:(NSPredicate *)predicate;
- (NSArray *)sortDescriptors;
- (void)setSortDescriptors:(NSArray *)descriptors;
- (NSArray *)valueListAttributes;
- (void)setValueListAttributes:(NSArray *)attrs;
- (NSArray *)groupingAttributes;
- (void)setGroupingAttributes:(NSArray *)attrs;
- (NSTimeInterval)notificationBatchingInterval;
- (void)setNotificationBatchingInterval:(NSTimeInterval)ti;
- (NSArray *)searchScopes;
- (void)setSearchScopes:(NSArray *)scopes;
- (BOOL)startQuery;
- (void)stopQuery;
- (BOOL)isStarted;
- (BOOL)isGathering;
- (BOOL)isStopped;
- (void)disableUpdates;
- (void)enableUpdates;
- (NSUInteger)resultCount;
- (id)resultAtIndex:(NSUInteger)idx;
- (NSArray *)results;
- (NSUInteger)indexOfResult:(id)result;
- (NSDictionary *)valueLists;
- (NSArray *)groupedResults;
- (id)valueOfAttribute:(NSString *)attrName forResultAtIndex:(NSUInteger)idx;
@end

/* The methods that the delegate of a query can have. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@protocol NSMetadataQueryDelegate <NSObject>
@optional
#else
@interface NSObject (NSMetadataQueryDelegate)
#endif
- (id)metadataQuery:(NSMetadataQuery *)query replacementObjectForResultObject:(NSMetadataItem *)result;
- (id)metadataQuery:(NSMetadataQuery *)query replacementValueForAttribute:(NSString *)attrName value:(id)attrValue;
@end

FOUNDATION_EXPORT NSString * const NSMetadataQueryDidStartGatheringNotification;
FOUNDATION_EXPORT NSString * const NSMetadataQueryGatheringProgressNotification;
FOUNDATION_EXPORT NSString * const NSMetadataQueryDidFinishGatheringNotification;
FOUNDATION_EXPORT NSString * const NSMetadataQueryDidUpdateNotification;
FOUNDATION_EXPORT NSString * const NSMetadataQueryResultContentRelevanceAttribute;
FOUNDATION_EXPORT NSString * const NSMetadataQueryUserHomeScope;
FOUNDATION_EXPORT NSString * const NSMetadataQueryLocalComputerScope;
FOUNDATION_EXPORT NSString * const NSMetadataQueryNetworkScope AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The scopes of the items in iCloud storage. */
FOUNDATION_EXPORT NSString * const NSMetadataQueryUbiquitousDocumentsScope;
FOUNDATION_EXPORT NSString * const NSMetadataQueryUbiquitousDataScope;

/* The attributes of a metadata item. */
FOUNDATION_EXPORT NSString * const NSMetadataItemFSNameKey;
FOUNDATION_EXPORT NSString * const NSMetadataItemDisplayNameKey;
FOUNDATION_EXPORT NSString * const NSMetadataItemURLKey;
FOUNDATION_EXPORT NSString * const NSMetadataItemPathKey;
FOUNDATION_EXPORT NSString * const NSMetadataItemFSSizeKey;
FOUNDATION_EXPORT NSString * const NSMetadataItemFSCreationDateKey;
FOUNDATION_EXPORT NSString * const NSMetadataItemFSContentChangeDateKey;

/* The attributes of an item in iCloud storage. */
FOUNDATION_EXPORT NSString * const NSMetadataItemIsUbiquitousKey;
FOUNDATION_EXPORT NSString * const NSMetadataUbiquitousItemHasUnresolvedConflictsKey;
FOUNDATION_EXPORT NSString * const NSMetadataUbiquitousItemIsDownloadedKey;
FOUNDATION_EXPORT NSString * const NSMetadataUbiquitousItemIsDownloadingKey;
FOUNDATION_EXPORT NSString * const NSMetadataUbiquitousItemIsUploadedKey;
FOUNDATION_EXPORT NSString * const NSMetadataUbiquitousItemIsUploadingKey;
FOUNDATION_EXPORT NSString * const NSMetadataUbiquitousItemPercentDownloadedKey;
FOUNDATION_EXPORT NSString * const NSMetadataUbiquitousItemPercentUploadedKey;
#endif

/* One result of a query. */
@interface NSMetadataItem : NSObject {
@private
	id _retro_item;
	void *_retro_reserved;
}
- (id)valueForAttribute:(NSString *)key;
- (NSDictionary *)valuesForAttributes:(NSArray *)keys;
- (NSArray *)attributes;
@end

/* A value of a value list attribute and its count. */
@interface NSMetadataQueryAttributeValueTuple : NSObject {
@private
	id _retro_attr;
	id _retro_value;
	NSUInteger _retro_count;
	void *_retro_reserved;
}
- (NSString *)attribute;
- (id)value;
- (NSUInteger)count;
@end

/* A group of the results of a query. */
@interface NSMetadataQueryResultGroup : NSObject {
@private
	id _retro_private[9];
	NSUInteger _retro_private2[1];
	void *_retro_reserved;
}
- (NSString *)attribute;
- (id)value;
- (NSArray *)subgroups;
- (NSUInteger)resultCount;
- (id)resultAtIndex:(NSUInteger)idx;
- (NSArray *)results;
@end

#endif
