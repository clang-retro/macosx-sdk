/*
 * WebKitErrors.h: the error domain and the error codes of WebKit.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>

extern NSString *WebKitErrorDomain;

/* The keys of the user information of a WebKit error. */
extern NSString * const WebKitErrorMIMETypeKey;
extern NSString * const WebKitErrorPlugInNameKey;
extern NSString * const WebKitErrorPlugInPageURLStringKey;

/* Policy errors. */
enum {
	WebKitErrorCannotShowMIMEType = 100,
	WebKitErrorCannotShowURL = 101,
	WebKitErrorFrameLoadInterruptedByPolicyChange = 102
};

/* Plug-in errors. */
enum {
	WebKitErrorCannotFindPlugIn = 200,
	WebKitErrorCannotLoadPlugIn = 201,
	WebKitErrorJavaUnavailable = 202
};
