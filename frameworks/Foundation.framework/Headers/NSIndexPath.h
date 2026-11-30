/*
 * NSIndexPath.h: paths of indexes into nested trees (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

/* A list of indexes that gives the path to a node in a tree. */
@interface NSIndexPath : NSObject <NSCopying, NSCoding> {
@private
	NSUInteger *_retro_indexes;
	NSUInteger _retro_length;
	void *_retro_reserved;
	void *_retro_NSIndexPath_reserved[1];
}
+ (id)indexPathWithIndex:(NSUInteger)index;
+ (id)indexPathWithIndexes:(NSUInteger *)indexes length:(NSUInteger)length;
- (id)initWithIndex:(NSUInteger)index;
- (id)initWithIndexes:(NSUInteger *)indexes length:(NSUInteger)length;
- (NSIndexPath *)indexPathByAddingIndex:(NSUInteger)index;
- (NSIndexPath *)indexPathByRemovingLastIndex;
- (NSUInteger)indexAtPosition:(NSUInteger)position;
- (NSUInteger)length;
- (void)getIndexes:(NSUInteger *)indexes;
- (NSComparisonResult)compare:(NSIndexPath *)otherObject;
@end
