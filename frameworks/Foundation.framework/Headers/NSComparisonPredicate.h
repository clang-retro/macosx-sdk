/*
 * NSComparisonPredicate.h: predicates that compare two expressions (10.4
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSPredicate.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

@class NSExpression;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSPredicateOperator;
#endif

/* The options of a string comparison. */
enum {
	NSCaseInsensitivePredicateOption = 0x01,
	NSDiacriticInsensitivePredicateOption = 0x02
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	,
	NSNormalizedPredicateOption = 0x04
#endif
};
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
typedef NSUInteger NSComparisonPredicateOptions;
#endif

/* How a comparison uses a collection on the left side. */
typedef enum {
	NSDirectPredicateModifier = 0,
	NSAllPredicateModifier,
	NSAnyPredicateModifier
} NSComparisonPredicateModifier;

/* The comparison operators. */
typedef enum {
	NSLessThanPredicateOperatorType = 0,
	NSLessThanOrEqualToPredicateOperatorType,
	NSGreaterThanPredicateOperatorType,
	NSGreaterThanOrEqualToPredicateOperatorType,
	NSEqualToPredicateOperatorType,
	NSNotEqualToPredicateOperatorType,
	NSMatchesPredicateOperatorType,
	NSLikePredicateOperatorType,
	NSBeginsWithPredicateOperatorType,
	NSEndsWithPredicateOperatorType,
	NSInPredicateOperatorType,
	NSCustomSelectorPredicateOperatorType,
	NSContainsPredicateOperatorType = 99,
	NSBetweenPredicateOperatorType
} NSPredicateOperatorType;

/* A predicate that compares the values of two expressions. */
@interface NSComparisonPredicate : NSPredicate {
@private
	void *_retro_reserved2;
	id _retro_predicateOperator;
	NSExpression *_retro_lhs;
	NSExpression *_retro_rhs;
}
+ (NSPredicate *)predicateWithLeftExpression:(NSExpression *)lhs rightExpression:(NSExpression *)rhs modifier:(NSComparisonPredicateModifier)modifier type:(NSPredicateOperatorType)type options:(NSUInteger)options;
+ (NSPredicate *)predicateWithLeftExpression:(NSExpression *)lhs rightExpression:(NSExpression *)rhs customSelector:(SEL)selector;
- (id)initWithLeftExpression:(NSExpression *)lhs rightExpression:(NSExpression *)rhs modifier:(NSComparisonPredicateModifier)modifier type:(NSPredicateOperatorType)type options:(NSUInteger)options;
- (id)initWithLeftExpression:(NSExpression *)lhs rightExpression:(NSExpression *)rhs customSelector:(SEL)selector;
- (NSPredicateOperatorType)predicateOperatorType;
- (NSComparisonPredicateModifier)comparisonPredicateModifier;
- (NSExpression *)leftExpression;
- (NSExpression *)rightExpression;
- (SEL)customSelector;
- (NSUInteger)options;
@end

#endif
