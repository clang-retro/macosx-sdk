/*
 * NSException.h: exception objects, the NS_DURING handler macros and
 * the assertion macros.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 *
 * NS_DURING keeps a handler record on the stack. The record starts with
 * a jmp_buf; Foundation reads the exception object from the word that
 * follows it, and uses the reserved words for its own list of handlers.
 */
#import <Foundation/NSObject.h>
#include <setjmp.h>
#include <stdarg.h>

@class NSString, NSDictionary, NSArray;

FOUNDATION_EXPORT NSString * const NSGenericException;
FOUNDATION_EXPORT NSString * const NSRangeException;
FOUNDATION_EXPORT NSString * const NSInvalidArgumentException;
FOUNDATION_EXPORT NSString * const NSInternalInconsistencyException;
FOUNDATION_EXPORT NSString * const NSMallocException;
FOUNDATION_EXPORT NSString * const NSObjectInaccessibleException;
FOUNDATION_EXPORT NSString * const NSObjectNotAvailableException;
FOUNDATION_EXPORT NSString * const NSDestinationInvalidException;
FOUNDATION_EXPORT NSString * const NSPortTimeoutException;
FOUNDATION_EXPORT NSString * const NSInvalidSendPortException;
FOUNDATION_EXPORT NSString * const NSInvalidReceivePortException;
FOUNDATION_EXPORT NSString * const NSPortSendException;
FOUNDATION_EXPORT NSString * const NSPortReceiveException;
FOUNDATION_EXPORT NSString * const NSOldStyleException;

/* An object that tells about an error condition: a name, a reason and
 * an optional dictionary of more data. */
@interface NSException : NSObject <NSCopying, NSCoding> {
@private
	NSString *name;
	NSString *reason;
	NSDictionary *userInfo;
	id reserved;
}
+ (NSException *)exceptionWithName:(NSString *)name reason:(NSString *)reason userInfo:(NSDictionary *)userInfo;
- (id)initWithName:(NSString *)aName reason:(NSString *)aReason userInfo:(NSDictionary *)aUserInfo;
- (NSString *)name;
- (NSString *)reason;
- (NSDictionary *)userInfo;
- (void)raise;
@end

@interface NSException (NSExceptionRaisingConveniences)
+ (void)raise:(NSString *)name format:(NSString *)format, ...;
+ (void)raise:(NSString *)name format:(NSString *)format arguments:(va_list)argList;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSArray *)callStackReturnAddresses;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (NSArray *)callStackSymbols;
#endif
@end

/* The function that is called for an exception that no handler catches. */
typedef void NSUncaughtExceptionHandler(NSException *exception);

FOUNDATION_EXPORT NSUncaughtExceptionHandler *NSGetUncaughtExceptionHandler(void);
FOUNDATION_EXPORT void NSSetUncaughtExceptionHandler(NSUncaughtExceptionHandler *);

/* The handler record that NS_DURING puts on the stack. */
typedef struct _NSHandler2 {
	jmp_buf _state;
	NSException *_exception;
	void *_reserved[32];
} NSHandler2;

FOUNDATION_EXPORT void _NSAddHandler2(NSHandler2 *handler);
FOUNDATION_EXPORT void _NSRemoveHandler2(NSHandler2 *handler);
FOUNDATION_EXPORT NSException *_NSExceptionObjectFromHandler2(NSHandler2 *handler);

/* Start a block of code whose exceptions go to the NS_HANDLER block. */
#define NS_DURING \
	{ NSHandler2 _localHandler; \
	  _NSAddHandler2(&_localHandler); \
	  if (!_setjmp(_localHandler._state)) {

/* Start the block that runs when an exception is raised. The block can
 * read the exception as localException. */
#define NS_HANDLER \
	  _NSRemoveHandler2(&_localHandler); \
	  } else { \
	    NSException *localException = _NSExceptionObjectFromHandler2(&_localHandler);

/* End the handler block. */
#define NS_ENDHANDLER \
	    localException = nil; \
	  } \
	}

/* Return a value from inside an NS_DURING block. */
#define NS_VALUERETURN(val, type) \
	do { type temp = (val); _NSRemoveHandler2(&_localHandler); return temp; } while (0)

/* Return from inside an NS_DURING block. */
#define NS_VOIDRETURN \
	do { _NSRemoveHandler2(&_localHandler); return; } while (0)

/* An object that handles an assertion that fails. */
@interface NSAssertionHandler : NSObject {
@private
	void *_reserved;
}
+ (NSAssertionHandler *)currentHandler;
- (void)handleFailureInMethod:(SEL)selector object:(id)object file:(NSString *)fileName lineNumber:(int)line description:(NSString *)format, ...;
- (void)handleFailureInFunction:(NSString *)functionName file:(NSString *)fileName lineNumber:(int)line description:(NSString *)format, ...;
@end

/* The assertion macros. A failed assertion calls the assertion handler
 * of the current thread. When NS_BLOCK_ASSERTIONS is defined, the
 * assertions do nothing. */
#if !defined(NS_BLOCK_ASSERTIONS)
#define _NSAssertBody(condition, desc, arg1, arg2, arg3, arg4, arg5) \
	do { \
		if (!(condition)) { \
			[[NSAssertionHandler currentHandler] handleFailureInMethod:_cmd \
				object:self file:[NSString stringWithUTF8String:__FILE__] \
				lineNumber:__LINE__ description:(desc), (arg1), (arg2), (arg3), (arg4), (arg5)]; \
		} \
	} while(0)
#define _NSCAssertBody(condition, desc, arg1, arg2, arg3, arg4, arg5) \
	do { \
		if (!(condition)) { \
			[[NSAssertionHandler currentHandler] handleFailureInFunction:[NSString stringWithUTF8String:__PRETTY_FUNCTION__] \
				file:[NSString stringWithUTF8String:__FILE__] \
				lineNumber:__LINE__ description:(desc), (arg1), (arg2), (arg3), (arg4), (arg5)]; \
		} \
	} while(0)
#else
#define _NSAssertBody(condition, desc, arg1, arg2, arg3, arg4, arg5)
#define _NSCAssertBody(condition, desc, arg1, arg2, arg3, arg4, arg5)
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* From 10.6, NSAssert and NSCAssert take a variable number of arguments. */
#if !defined(NS_BLOCK_ASSERTIONS)
#define NSAssert(condition, desc, ...) \
	do { \
		if (!(condition)) { \
			[[NSAssertionHandler currentHandler] handleFailureInMethod:_cmd \
				object:self file:[NSString stringWithUTF8String:__FILE__] \
				lineNumber:__LINE__ description:(desc), ##__VA_ARGS__]; \
		} \
	} while(0)
#define NSCAssert(condition, desc, ...) \
	do { \
		if (!(condition)) { \
			[[NSAssertionHandler currentHandler] handleFailureInFunction:[NSString stringWithUTF8String:__PRETTY_FUNCTION__] \
				file:[NSString stringWithUTF8String:__FILE__] \
				lineNumber:__LINE__ description:(desc), ##__VA_ARGS__]; \
		} \
	} while(0)
#else
#define NSAssert(condition, desc, ...)
#define NSCAssert(condition, desc, ...)
#endif
#define NSAssert5(condition, desc, arg1, arg2, arg3, arg4, arg5) NSAssert((condition), (desc), (arg1), (arg2), (arg3), (arg4), (arg5))
#define NSAssert4(condition, desc, arg1, arg2, arg3, arg4) NSAssert((condition), (desc), (arg1), (arg2), (arg3), (arg4))
#define NSAssert3(condition, desc, arg1, arg2, arg3) NSAssert((condition), (desc), (arg1), (arg2), (arg3))
#define NSAssert2(condition, desc, arg1, arg2) NSAssert((condition), (desc), (arg1), (arg2))
#define NSAssert1(condition, desc, arg1) NSAssert((condition), (desc), (arg1))
#define NSParameterAssert(condition) NSAssert((condition), @"Invalid parameter not satisfying: %s", #condition)
#define NSCAssert5(condition, desc, arg1, arg2, arg3, arg4, arg5) NSCAssert((condition), (desc), (arg1), (arg2), (arg3), (arg4), (arg5))
#define NSCAssert4(condition, desc, arg1, arg2, arg3, arg4) NSCAssert((condition), (desc), (arg1), (arg2), (arg3), (arg4))
#define NSCAssert3(condition, desc, arg1, arg2, arg3) NSCAssert((condition), (desc), (arg1), (arg2), (arg3))
#define NSCAssert2(condition, desc, arg1, arg2) NSCAssert((condition), (desc), (arg1), (arg2))
#define NSCAssert1(condition, desc, arg1) NSCAssert((condition), (desc), (arg1))
#define NSCParameterAssert(condition) NSCAssert((condition), @"Invalid parameter not satisfying: %s", #condition)
#else
#define NSAssert5(condition, desc, arg1, arg2, arg3, arg4, arg5) _NSAssertBody((condition), (desc), (arg1), (arg2), (arg3), (arg4), (arg5))
#define NSAssert4(condition, desc, arg1, arg2, arg3, arg4) _NSAssertBody((condition), (desc), (arg1), (arg2), (arg3), (arg4), 0)
#define NSAssert3(condition, desc, arg1, arg2, arg3) _NSAssertBody((condition), (desc), (arg1), (arg2), (arg3), 0, 0)
#define NSAssert2(condition, desc, arg1, arg2) _NSAssertBody((condition), (desc), (arg1), (arg2), 0, 0, 0)
#define NSAssert1(condition, desc, arg1) _NSAssertBody((condition), (desc), (arg1), 0, 0, 0, 0)
#define NSAssert(condition, desc) _NSAssertBody((condition), (desc), 0, 0, 0, 0, 0)
#define NSParameterAssert(condition) _NSAssertBody((condition), @"Invalid parameter not satisfying: %s", #condition, 0, 0, 0, 0)
#define NSCAssert5(condition, desc, arg1, arg2, arg3, arg4, arg5) _NSCAssertBody((condition), (desc), (arg1), (arg2), (arg3), (arg4), (arg5))
#define NSCAssert4(condition, desc, arg1, arg2, arg3, arg4) _NSCAssertBody((condition), (desc), (arg1), (arg2), (arg3), (arg4), 0)
#define NSCAssert3(condition, desc, arg1, arg2, arg3) _NSCAssertBody((condition), (desc), (arg1), (arg2), (arg3), 0, 0)
#define NSCAssert2(condition, desc, arg1, arg2) _NSCAssertBody((condition), (desc), (arg1), (arg2), 0, 0, 0)
#define NSCAssert1(condition, desc, arg1) _NSCAssertBody((condition), (desc), (arg1), 0, 0, 0, 0)
#define NSCAssert(condition, desc) _NSCAssertBody((condition), (desc), 0, 0, 0, 0, 0)
#define NSCParameterAssert(condition) _NSCAssertBody((condition), @"Invalid parameter not satisfying: %s", #condition, 0, 0, 0, 0)
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The key of the assertion handler in the dictionary of the thread. */
FOUNDATION_EXPORT NSString * const NSAssertionHandlerKey;
#endif
