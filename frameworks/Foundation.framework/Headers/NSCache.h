/*
 * NSCache.h: a collection that keeps objects while memory is available
 * (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

@class NSString;
@protocol NSCacheDelegate;

/* A collection of keys and values. The cache removes objects when
 * memory is low, or when it gets to its limits. It does not copy its
 * keys. */
@interface NSCache : NSObject {
@private
	id _retro_delegate;
	void *_retro_private[5];
	void *_retro_reserved;
}
- (void)setName:(NSString *)n;
- (NSString *)name;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (void)setDelegate:(id <NSCacheDelegate>)d;
- (id <NSCacheDelegate>)delegate;
#else
- (void)setDelegate:(id)d;
- (id)delegate;
#endif
- (id)objectForKey:(id)key;
- (void)setObject:(id)obj forKey:(id)key;
- (void)setObject:(id)obj forKey:(id)key cost:(NSUInteger)g;
- (void)removeObjectForKey:(id)key;
- (void)removeAllObjects;
- (void)setTotalCostLimit:(NSUInteger)lim;
- (NSUInteger)totalCostLimit;
- (void)setCountLimit:(NSUInteger)lim;
- (NSUInteger)countLimit;
- (BOOL)evictsObjectsWithDiscardedContent;
- (void)setEvictsObjectsWithDiscardedContent:(BOOL)b;
@end

/* The method that the delegate of a cache can implement. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@protocol NSCacheDelegate <NSObject>
#else
@protocol NSCacheDelegate
#endif
@optional
- (void)cache:(NSCache *)cache willEvictObject:(id)obj;
@end

#endif
