/*
 * NSUserScriptTask.h: run the scripts of the user from an application
 * in a sandbox (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080

@class NSAppleEventDescriptor, NSArray, NSDictionary, NSError, NSFileHandle, NSString, NSURL;

/* The block that a script task calls when the script stops. */
typedef void (^NSUserScriptTaskCompletionHandler)(NSError *error);

/* A script in the folder of the application scripts of the user. */
@interface NSUserScriptTask : NSObject {
@protected
	NSURL *_retro_NSUserScriptTask_reserved1;
	id _retro_NSUserScriptTask_reserved2;
	BOOL _retro_NSUserScriptTask_reserved3;
}

/* Initialize with the script at URL. */
- (id)initWithURL:(NSURL *)url error:(NSError **)error;

@property(readonly) NSURL *scriptURL;

/* Run the script, then call HANDLER. */
- (void)executeWithCompletionHandler:(NSUserScriptTaskCompletionHandler)handler;

@end

/* The block that a Unix task calls when the script stops. */
typedef void (^NSUserUnixTaskCompletionHandler)(NSError *error);

/* A Unix script or program. */
@interface NSUserUnixTask : NSUserScriptTask {
@private
	NSFileHandle *_retro_NSUserUnixTask_reserved1;
	NSFileHandle *_retro_NSUserUnixTask_reserved2;
	NSFileHandle *_retro_NSUserUnixTask_reserved3;
}

@property(retain) NSFileHandle *standardInput;
@property(retain) NSFileHandle *standardOutput;
@property(retain) NSFileHandle *standardError;

/* Run the script with ARGUMENTS, then call HANDLER. */
- (void)executeWithArguments:(NSArray *)arguments completionHandler:(NSUserUnixTaskCompletionHandler)handler;

@end

/* The block that an AppleScript task calls when the script stops. */
typedef void (^NSUserAppleScriptTaskCompletionHandler)(NSAppleEventDescriptor *result, NSError *error);

/* An AppleScript script. */
@interface NSUserAppleScriptTask : NSUserScriptTask {
@private
	BOOL _retro_NSUserAppleScriptTask_reserved;
}

/* Send EVENT to the script, then call HANDLER. */
- (void)executeWithAppleEvent:(NSAppleEventDescriptor *)event completionHandler:(NSUserAppleScriptTaskCompletionHandler)handler;

@end

/* The block that an Automator task calls when the workflow stops. */
typedef void (^NSUserAutomatorTaskCompletionHandler)(id result, NSError *error);

/* An Automator workflow. */
@interface NSUserAutomatorTask : NSUserScriptTask {
@private
	NSDictionary *_retro_NSUserAutomatorTask_reserved;
}

@property(copy) NSDictionary *variables;

/* Run the workflow with INPUT, then call HANDLER. */
- (void)executeWithInput:(id <NSSecureCoding>)input completionHandler:(NSUserAutomatorTaskCompletionHandler)handler;

@end

#endif
