/*
 * NSExpressionDescription.h: a property of a fetch result that an
 * expression gives, for example a sum (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreData/NSPropertyDescription.h>
#import <CoreData/NSAttributeDescription.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

/* The description of a computed property of a fetch. */
@interface NSExpressionDescription : NSPropertyDescription {
@private
	void *_retro_NSExpressionDescription_reserved[4];
}
/* Get and set the expression. */
- (NSExpression *)expression;
- (void)setExpression:(NSExpression *)expression;
/* Get and set the type of the result. */
- (NSAttributeType)expressionResultType;
- (void)setExpressionResultType:(NSAttributeType)type;
@end

#endif
