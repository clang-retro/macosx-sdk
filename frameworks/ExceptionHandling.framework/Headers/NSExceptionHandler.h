/*
 * NSExceptionHandler.h: the object that logs and handles the exceptions
 * of a program, also uncaught exceptions, signals and runtime errors.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Exception Handling documentation.
 */
#import <Foundation/Foundation.h>

/* The names of the exceptions for system exceptions (signals) and for
   runtime errors. */
extern NSString *NSUncaughtSystemExceptionException;
extern NSString *NSUncaughtRuntimeErrorException;

/* The key of the stack trace in the user information of an exception. */
extern NSString *NSStackTraceKey;

/* Continue after a system exception or a runtime error that the handler
   caught. */
extern void NSExceptionHandlerResume(void);

/* The bits of the exception handling mask. */
enum {
	NSLogUncaughtExceptionMask = 1 << 0,
	NSHandleUncaughtExceptionMask = 1 << 1,
	NSLogUncaughtSystemExceptionMask = 1 << 2,
	NSHandleUncaughtSystemExceptionMask = 1 << 3,
	NSLogUncaughtRuntimeErrorMask = 1 << 4,
	NSHandleUncaughtRuntimeErrorMask = 1 << 5,
	NSLogTopLevelExceptionMask = 1 << 6,
	NSHandleTopLevelExceptionMask = 1 << 7,
	NSLogOtherExceptionMask = 1 << 8,
	NSHandleOtherExceptionMask = 1 << 9
};
#define NSLogAndHandleEveryExceptionMask (NSLogUncaughtExceptionMask | NSLogUncaughtSystemExceptionMask | NSLogUncaughtRuntimeErrorMask | NSHandleUncaughtExceptionMask | NSHandleUncaughtSystemExceptionMask | NSHandleUncaughtRuntimeErrorMask | NSLogTopLevelExceptionMask | NSHandleTopLevelExceptionMask | NSLogOtherExceptionMask | NSHandleOtherExceptionMask)

/* The bits of the exception hanging mask. */
enum {
	NSHangOnUncaughtExceptionMask = 1 << 0,
	NSHangOnUncaughtSystemExceptionMask = 1 << 1,
	NSHangOnUncaughtRuntimeErrorMask = 1 << 2,
	NSHangOnTopLevelExceptionMask = 1 << 3,
	NSHangOnOtherExceptionMask = 1 << 4
};
#define NSHangOnEveryExceptionMask (NSHangOnUncaughtExceptionMask | NSHangOnUncaughtSystemExceptionMask | NSHangOnUncaughtRuntimeErrorMask | NSHangOnTopLevelExceptionMask | NSHangOnOtherExceptionMask)

@interface NSExceptionHandler : NSObject
{
@private
	id _delegate;
	unsigned int _exceptionHandlingMask;
	unsigned int _exceptionHangingMask;
	void *_reserved;
}
+ (NSExceptionHandler *)defaultExceptionHandler;
- (void)setExceptionHandlingMask:(unsigned int)aMask;
- (unsigned int)exceptionHandlingMask;
- (void)setExceptionHangingMask:(unsigned int)aMask;
- (unsigned int)exceptionHangingMask;
- (void)setDelegate:(id)anObject;
- (id)delegate;
@end

/* The methods of the delegate of an NSExceptionHandler. */
@interface NSObject (NSExceptionHandlerDelegate)
- (BOOL)exceptionHandler:(NSExceptionHandler *)sender shouldLogException:(NSException *)exception mask:(unsigned int)aMask;
- (BOOL)exceptionHandler:(NSExceptionHandler *)sender shouldHandleException:(NSException *)exception mask:(unsigned int)aMask;
@end
