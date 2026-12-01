/*
 * NSPointerArray.h: ordered collections of pointers (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSPointerFunctions.h>
#import <Foundation/NSEnumerator.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

@class NSArray;

/* An ordered list of pointers, which can include NULL. */
@interface NSPointerArray : NSObject <NSCopying, NSCoding, NSFastEnumeration>
- (id)initWithOptions:(NSPointerFunctionsOptions)options;
- (id)initWithPointerFunctions:(NSPointerFunctions *)functions;
+ (id)pointerArrayWithOptions:(NSPointerFunctionsOptions)options;
+ (id)pointerArrayWithPointerFunctions:(NSPointerFunctions *)functions;
- (NSPointerFunctions *)pointerFunctions;
- (void *)pointerAtIndex:(NSUInteger)index;
- (void)addPointer:(void *)pointer;
- (void)removePointerAtIndex:(NSUInteger)index;
- (void)insertPointer:(void *)item atIndex:(NSUInteger)index;
- (void)replacePointerAtIndex:(NSUInteger)index withPointer:(void *)item;
- (void)compact;
- (NSUInteger)count;
- (void)setCount:(NSUInteger)count;
@end

@interface NSPointerArray (NSArrayConveniences)
+ (id)pointerArrayWithStrongObjects;
+ (id)pointerArrayWithWeakObjects;
- (NSArray *)allObjects;
@end

#endif
