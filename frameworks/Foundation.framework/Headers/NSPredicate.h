/*
 * NSPredicate.h: logical conditions that filter objects (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSArray.h>
#import <Foundation/NSSet.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040

@class NSDictionary, NSString;

/* A condition that an object can satisfy. */
@interface NSPredicate : NSObject <NSCoding, NSCopying> {
@private
	void *_retro_reserved;
}
+ (NSPredicate *)predicateWithFormat:(NSString *)predicateFormat argumentArray:(NSArray *)arguments;
+ (NSPredicate *)predicateWithFormat:(NSString *)predicateFormat, ...;
+ (NSPredicate *)predicateWithFormat:(NSString *)predicateFormat arguments:(va_list)argList;
+ (NSPredicate *)predicateWithValue:(BOOL)value;
- (NSString *)predicateFormat;
- (NSPredicate *)predicateWithSubstitutionVariables:(NSDictionary *)variables;
- (BOOL)evaluateWithObject:(id)object;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (BOOL)evaluateWithObject:(id)object substitutionVariables:(NSDictionary *)bindings;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#if NS_BLOCKS_AVAILABLE
+ (NSPredicate *)predicateWithBlock:(BOOL (^)(id, NSDictionary *))block;
#endif
#endif
@end

/* Filter an array with a predicate. */
@interface NSArray (NSPredicateSupport)
- (NSArray *)filteredArrayUsingPredicate:(NSPredicate *)predicate;
@end

/* Filter a mutable array with a predicate. */
@interface NSMutableArray (NSPredicateSupport)
- (void)filterUsingPredicate:(NSPredicate *)predicate;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Filter a set with a predicate (10.5 and later). */
@interface NSSet (NSPredicateSupport)
- (NSSet *)filteredSetUsingPredicate:(NSPredicate *)predicate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

/* Filter a mutable set with a predicate (10.5 and later). */
@interface NSMutableSet (NSPredicateSupport)
- (void)filterUsingPredicate:(NSPredicate *)predicate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end
#endif

#endif
