/*
 * WebScriptObject.h: JavaScript objects in Objective-C, and the methods
 * that show Objective-C objects to JavaScript (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>

@class WebScriptObjectPrivate;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* A JavaScript object of JavaScriptCore. */
typedef struct OpaqueJSValue *JSObjectRef;
#endif

/* The methods that an object can give to control what JavaScript sees. */
@interface NSObject (WebScripting)
+ (NSString *)webScriptNameForSelector:(SEL)selector;
+ (BOOL)isSelectorExcludedFromWebScript:(SEL)selector;
+ (NSString *)webScriptNameForKey:(const char *)name;
+ (BOOL)isKeyExcludedFromWebScript:(const char *)name;
- (id)invokeUndefinedMethodFromWebScript:(NSString *)name withArguments:(NSArray *)arguments;
- (id)invokeDefaultMethodWithArguments:(NSArray *)arguments;
- (void)finalizeForWebScript;
@end

/* A JavaScript object. */
@interface WebScriptObject : NSObject
{
@private
	WebScriptObjectPrivate *_private;
}
+ (BOOL)throwException:(NSString *)exceptionMessage;
- (id)callWebScriptMethod:(NSString *)name withArguments:(NSArray *)arguments;
- (id)evaluateWebScript:(NSString *)script;
- (void)removeWebScriptKey:(NSString *)name;
- (NSString *)stringRepresentation;
- (id)webScriptValueAtIndex:(unsigned int)index;
- (void)setWebScriptValueAtIndex:(unsigned int)index value:(id)value;
- (void)setException:(NSString *)description;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (JSObjectRef)JSObject AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

/* The JavaScript value undefined. */
@interface WebUndefined : NSObject <NSCoding, NSCopying>
+ (WebUndefined *)undefined;
@end
