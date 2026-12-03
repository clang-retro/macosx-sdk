/*
 * NSSortDescriptor.h: describe how to sort objects (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSArray.h>
#import <Foundation/NSSet.h>

/* A key, an order and a selector that compare two objects. */
@interface NSSortDescriptor : NSObject <NSCoding, NSCopying> {
@private
	NSUInteger _retro_flags;
	void *_retro_key;
	SEL _retro_selector;
	void *_retro_selectorOrBlock;
}
- (id)initWithKey:(NSString *)key ascending:(BOOL)ascending;
- (id)initWithKey:(NSString *)key ascending:(BOOL)ascending selector:(SEL)selector;
- (NSString *)key;
- (BOOL)ascending;
- (SEL)selector;
- (NSComparisonResult)compareObject:(id)object1 toObject:(id)object2;
- (id)reversedSortDescriptor;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
+ (id)sortDescriptorWithKey:(NSString *)key ascending:(BOOL)flag selector:(SEL)aSelector;
+ (id)sortDescriptorWithKey:(NSString *)key ascending:(BOOL)flag;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#if NS_BLOCKS_AVAILABLE
+ (id)sortDescriptorWithKey:(NSString *)key ascending:(BOOL)flag comparator:(NSComparator)cmptr;
- (NSComparator)comparator;
- (id)initWithKey:(NSString *)key ascending:(BOOL)flag comparator:(NSComparator)cmptr;
#endif
#endif
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@interface NSSet (NSSortDescriptorSorting)
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (NSArray *)sortedArrayUsingDescriptors:(NSArray *)descriptors;
#endif
@end
#endif

@interface NSArray (NSSortDescriptorSorting)
- (NSArray *)sortedArrayUsingDescriptors:(NSArray *)sortDescriptors;
@end

@interface NSMutableArray (NSSortDescriptorSorting)
- (void)sortUsingDescriptors:(NSArray *)sortDescriptors;
@end
