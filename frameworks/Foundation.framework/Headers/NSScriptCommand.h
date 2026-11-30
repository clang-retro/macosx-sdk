/*
 * NSScriptCommand.h: a scripting command that a program runs.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSAppleEventDescriptor, NSDictionary, NSMutableDictionary,
	NSScriptCommandDescription, NSScriptObjectSpecifier, NSString;

/* The error codes of a script command. */
enum {
	NSNoScriptError = 0,
	NSReceiverEvaluationScriptError,
	NSKeySpecifierEvaluationScriptError,
	NSArgumentEvaluationScriptError,
	NSReceiversCantHandleCommandScriptError,
	NSRequiredArgumentsMissingScriptError,
	NSArgumentsWrongScriptError,
	NSUnknownKeyScriptError,
	NSInternalScriptError,
	NSOperationNotSupportedForKeyScriptError,
	NSCannotCreateScriptCommandError
};

/* A command that a script sends: its receivers, its arguments and its
   result. */
@interface NSScriptCommand : NSObject <NSCoding> {
@private
	void *_retro_NSScriptCommand_reserved[9];
}
- (id)initWithCommandDescription:(NSScriptCommandDescription *)commandDef;
- (NSScriptCommandDescription *)commandDescription;
- (void)setDirectParameter:(id)directParameter;
- (id)directParameter;
- (void)setReceiversSpecifier:(NSScriptObjectSpecifier *)receiversRef;
- (NSScriptObjectSpecifier *)receiversSpecifier;
- (id)evaluatedReceivers;
- (void)setArguments:(NSDictionary *)args;
- (NSDictionary *)arguments;
- (NSDictionary *)evaluatedArguments;
- (BOOL)isWellFormed;
- (id)performDefaultImplementation;
- (id)executeCommand;
- (void)setScriptErrorNumber:(NSInteger)errorNumber;
- (void)setScriptErrorOffendingObjectDescriptor:(NSAppleEventDescriptor *)errorOffendingObjectDescriptor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setScriptErrorExpectedTypeDescriptor:(NSAppleEventDescriptor *)errorExpectedTypeDescriptor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setScriptErrorString:(NSString *)errorString;
- (NSInteger)scriptErrorNumber;
- (NSAppleEventDescriptor *)scriptErrorOffendingObjectDescriptor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSAppleEventDescriptor *)scriptErrorExpectedTypeDescriptor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)scriptErrorString;
+ (NSScriptCommand *)currentCommand AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSAppleEventDescriptor *)appleEvent AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)suspendExecution AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)resumeExecutionWithResult:(id)result AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
@end
