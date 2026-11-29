/*
 * NSScriptWhoseTests.h: the tests of a whose specifier.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSArray, NSScriptObjectSpecifier, NSString;

/* The comparison operators of a specifier test. */
typedef enum {
	NSEqualToComparison = 0,
	NSLessThanOrEqualToComparison,
	NSLessThanComparison,
	NSGreaterThanOrEqualToComparison,
	NSGreaterThanComparison,
	NSBeginsWithComparison,
	NSEndsWithComparison,
	NSContainsComparison
} NSTestComparisonOperation;

/* An abstract test of an object. */
@interface NSScriptWhoseTest : NSObject <NSCoding>
- (BOOL)isTrue;
- (id)init AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

/* A test that joins other tests with AND, OR or NOT. */
@interface NSLogicalTest : NSScriptWhoseTest {
@private
	NSInteger _retro_operator;
	id _retro_subTests;
}
- (id)initAndTestWithTests:(NSArray *)subTests;
- (id)initOrTestWithTests:(NSArray *)subTests;
- (id)initNotTestWithTest:(NSScriptWhoseTest *)subTest;
@end

/* A test that compares an object with a value. */
@interface NSSpecifierTest : NSScriptWhoseTest {
@private
	NSTestComparisonOperation _retro_comparisonOperator;
	NSScriptObjectSpecifier *_retro_object1;
	id _retro_object2;
}
- (id)initWithObjectSpecifier:(NSScriptObjectSpecifier *)obj1 comparisonOperator:(NSTestComparisonOperation)compOp testObject:(id)obj2;
@end

/* The comparison methods of each object. */
@interface NSObject (NSComparisonMethods)
- (BOOL)isEqualTo:(id)object;
- (BOOL)isLessThanOrEqualTo:(id)object;
- (BOOL)isLessThan:(id)object;
- (BOOL)isGreaterThanOrEqualTo:(id)object;
- (BOOL)isGreaterThan:(id)object;
- (BOOL)isNotEqualTo:(id)object;
- (BOOL)doesContain:(id)object;
- (BOOL)isLike:(NSString *)object;
- (BOOL)isCaseInsensitiveLike:(NSString *)object;
@end

/* The comparison methods of scripting. */
@interface NSObject (NSScriptingComparisonMethods)
- (BOOL)scriptingIsEqualTo:(id)object;
- (BOOL)scriptingIsLessThanOrEqualTo:(id)object;
- (BOOL)scriptingIsLessThan:(id)object;
- (BOOL)scriptingIsGreaterThanOrEqualTo:(id)object;
- (BOOL)scriptingIsGreaterThan:(id)object;
- (BOOL)scriptingBeginsWith:(id)object;
- (BOOL)scriptingEndsWith:(id)object;
- (BOOL)scriptingContains:(id)object;
@end
