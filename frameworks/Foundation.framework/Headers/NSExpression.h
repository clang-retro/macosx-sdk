/*
 * NSExpression.h: the expressions of a predicate (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

@class NSArray, NSMutableDictionary, NSPredicate, NSString;

/* The kinds of expression. */
typedef enum {
	NSConstantValueExpressionType = 0,
	NSEvaluatedObjectExpressionType,
	NSVariableExpressionType,
	NSKeyPathExpressionType,
	NSFunctionExpressionType,
	NSUnionSetExpressionType,
	NSIntersectSetExpressionType,
	NSMinusSetExpressionType,
	NSSubqueryExpressionType = 13,
	NSAggregateExpressionType
} NSExpressionType;

/* An expression that gives a value for an object. */
@interface NSExpression : NSObject <NSCoding, NSCopying> {
@private
	void *_retro_reserved;
	NSExpressionType _retro_expressionType;
	uint32_t _retro_flags;
	uint32_t _retro_reserved2;
}
+ (NSExpression *)expressionForConstantValue:(id)obj;
+ (NSExpression *)expressionForEvaluatedObject;
+ (NSExpression *)expressionForVariable:(NSString *)string;
+ (NSExpression *)expressionForKeyPath:(NSString *)keyPath;
+ (NSExpression *)expressionForFunction:(NSString *)name arguments:(NSArray *)parameters;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
+ (NSExpression *)expressionForAggregate:(NSArray *)subexpressions AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (NSExpression *)expressionForUnionSet:(NSExpression *)left with:(NSExpression *)right AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (NSExpression *)expressionForIntersectSet:(NSExpression *)left with:(NSExpression *)right AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (NSExpression *)expressionForMinusSet:(NSExpression *)left with:(NSExpression *)right AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (NSExpression *)expressionForSubquery:(NSExpression *)expression usingIteratorVariable:(NSString *)variable predicate:(id)predicate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
+ (NSExpression *)expressionForFunction:(NSExpression *)target selectorName:(NSString *)name arguments:(NSArray *)parameters AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
- (id)initWithExpressionType:(NSExpressionType)type;
- (NSExpressionType)expressionType;
- (id)constantValue;
- (NSString *)keyPath;
- (NSString *)function;
- (NSString *)variable;
- (NSExpression *)operand;
- (NSArray *)arguments;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (id)collection AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSPredicate *)predicate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSExpression *)leftExpression AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSExpression *)rightExpression AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
- (id)expressionValueWithObject:(id)object context:(NSMutableDictionary *)context;
@end

#endif
