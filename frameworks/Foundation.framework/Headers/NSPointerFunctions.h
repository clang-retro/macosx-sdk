/*
 * NSPointerFunctions.h: the functions that a collection calls for its
 * pointers (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The memory and the personality options of a collection of pointers. */
enum {
	NSPointerFunctionsStrongMemory = (0 << 0),
	NSPointerFunctionsZeroingWeakMemory = (1 << 0),
	NSPointerFunctionsOpaqueMemory = (2 << 0),
	NSPointerFunctionsMallocMemory = (3 << 0),
	NSPointerFunctionsMachVirtualMemory = (4 << 0),
	NSPointerFunctionsObjectPersonality = (0 << 8),
	NSPointerFunctionsOpaquePersonality = (1 << 8),
	NSPointerFunctionsObjectPointerPersonality = (2 << 8),
	NSPointerFunctionsCStringPersonality = (3 << 8),
	NSPointerFunctionsStructPersonality = (4 << 8),
	NSPointerFunctionsIntegerPersonality = (5 << 8),
	NSPointerFunctionsCopyIn = (1 << 16)
};
typedef NSUInteger NSPointerFunctionsOptions;

/* The functions that hash, compare, copy and release the pointers. */
@interface NSPointerFunctions : NSObject <NSCopying>
- (id)initWithOptions:(NSPointerFunctionsOptions)options;
+ (id)pointerFunctionsWithOptions:(NSPointerFunctionsOptions)options;
- (NSUInteger (*)(const void *item, NSUInteger (*size)(const void *item)))hashFunction;
- (void)setHashFunction:(NSUInteger (*)(const void *item, NSUInteger (*size)(const void *item)))function;
- (BOOL (*)(const void *item1, const void *item2, NSUInteger (*size)(const void *item)))isEqualFunction;
- (void)setIsEqualFunction:(BOOL (*)(const void *item1, const void *item2, NSUInteger (*size)(const void *item)))function;
- (NSUInteger (*)(const void *item))sizeFunction;
- (void)setSizeFunction:(NSUInteger (*)(const void *item))function;
- (NSString *(*)(const void *item))descriptionFunction;
- (void)setDescriptionFunction:(NSString *(*)(const void *item))function;
- (void (*)(const void *item, NSUInteger (*size)(const void *item)))relinquishFunction;
- (void)setRelinquishFunction:(void (*)(const void *item, NSUInteger (*size)(const void *item)))function;
- (void *(*)(const void *src, NSUInteger (*size)(const void *item), BOOL shouldCopy))acquireFunction;
- (void)setAcquireFunction:(void *(*)(const void *src, NSUInteger (*size)(const void *item), BOOL shouldCopy))function;
- (BOOL)usesStrongWriteBarrier;
- (void)setUsesStrongWriteBarrier:(BOOL)flag;
- (BOOL)usesWeakReadAndWriteBarriers;
- (void)setUsesWeakReadAndWriteBarriers:(BOOL)flag;
@end

#endif
