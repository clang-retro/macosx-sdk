/*
 * NSFetchRequestExpression.h: an expression whose value is the result
 * of a fetch request (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The expression type of an NSFetchRequestExpression. */
enum {
	NSFetchRequestExpressionType = 50
};

@interface NSFetchRequestExpression : NSExpression
{
@private
	void *_retro_NSFetchRequestExpression_reserved[7];
}
+ (NSExpression *)expressionForFetch:(NSExpression *)fetch context:(NSExpression *)context countOnly:(BOOL)countFlag;
- (NSExpression *)requestExpression;
- (NSExpression *)contextExpression;
- (BOOL)isCountOnlyRequest;
@end
#endif
