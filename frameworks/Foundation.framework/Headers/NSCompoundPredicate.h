/*
 * NSCompoundPredicate.h: predicates made of other predicates (10.4 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSPredicate.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

@class NSArray;

/* The logical operators of a compound predicate. */
typedef enum {
	NSNotPredicateType = 0,
	NSAndPredicateType,
	NSOrPredicateType
} NSCompoundPredicateType;

/* A predicate that joins other predicates with AND, OR or NOT. */
@interface NSCompoundPredicate : NSPredicate {
@private
	void *_retro_reserved2;
	NSUInteger _retro_type;
	NSArray *_retro_subpredicates;
}
- (id)initWithType:(NSCompoundPredicateType)type subpredicates:(NSArray *)subpredicates;
- (NSCompoundPredicateType)compoundPredicateType;
- (NSArray *)subpredicates;
+ (NSPredicate *)andPredicateWithSubpredicates:(NSArray *)subpredicates;
+ (NSPredicate *)orPredicateWithSubpredicates:(NSArray *)subpredicates;
+ (NSPredicate *)notPredicateWithSubpredicate:(NSPredicate *)predicate;
@end

#endif
