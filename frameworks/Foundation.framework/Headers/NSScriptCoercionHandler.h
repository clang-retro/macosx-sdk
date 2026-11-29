/*
 * NSScriptCoercionHandler.h: the conversions between the value classes
 * of scripting.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

/* The registry of the functions that convert a value to another class. */
@interface NSScriptCoercionHandler : NSObject {
@private
	id _retro_coercers;
}
+ (NSScriptCoercionHandler *)sharedCoercionHandler;
- (id)coerceValue:(id)value toClass:(Class)toClass;
- (void)registerCoercer:(id)coercer selector:(SEL)selector toConvertFromClass:(Class)fromClass toClass:(Class)toClass;
@end
