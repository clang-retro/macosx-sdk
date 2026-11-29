/*
 * NSAppleScript.h: compile and run AppleScript scripts (10.2 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSAppleEventDescriptor, NSDictionary, NSString, NSURL;

/* The keys of the error dictionary. */
FOUNDATION_EXPORT NSString * const NSAppleScriptErrorMessage;
FOUNDATION_EXPORT NSString * const NSAppleScriptErrorNumber;
FOUNDATION_EXPORT NSString * const NSAppleScriptErrorAppName;
FOUNDATION_EXPORT NSString * const NSAppleScriptErrorBriefMessage;
FOUNDATION_EXPORT NSString * const NSAppleScriptErrorRange;

/* A script: its source and its compiled form. */
@interface NSAppleScript : NSObject <NSCopying> {
@private
	NSString *_retro_source;
	unsigned long _retro_compiledScriptID;
	void *_retro_reserved1;
	void *_retro_reserved2;
}
- (id)initWithContentsOfURL:(NSURL *)url error:(NSDictionary **)errorInfo;
- (id)initWithSource:(NSString *)source;
- (NSString *)source;
- (BOOL)isCompiled;
- (BOOL)compileAndReturnError:(NSDictionary **)errorInfo;
- (NSAppleEventDescriptor *)executeAndReturnError:(NSDictionary **)errorInfo;
- (NSAppleEventDescriptor *)executeAppleEvent:(NSAppleEventDescriptor *)event error:(NSDictionary **)errorInfo;
@end
