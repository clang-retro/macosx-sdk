/*
 * NSScriptStandardSuiteCommands.h: the commands of the standard
 * scripting suite.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSScriptCommand.h>

@class NSDictionary, NSScriptClassDescription, NSScriptObjectSpecifier, NSString;

/* The options of the save argument of a close or quit command. */
typedef enum {
	NSSaveOptionsYes = 0,
	NSSaveOptionsNo,
	NSSaveOptionsAsk
} NSSaveOptions;

/* Make a copy of an object. */
@interface NSCloneCommand : NSScriptCommand {
@private
	NSScriptObjectSpecifier *_retro_keySpecifier;
}
- (void)setReceiversSpecifier:(NSScriptObjectSpecifier *)receiversRef;
- (NSScriptObjectSpecifier *)keySpecifier;
@end

/* Close an object. */
@interface NSCloseCommand : NSScriptCommand
- (NSSaveOptions)saveOptions;
@end

/* Count the elements of an object. */
@interface NSCountCommand : NSScriptCommand
@end

/* Make a new object. */
@interface NSCreateCommand : NSScriptCommand {
@private
	id _retro_moreVars2;
}
- (NSScriptClassDescription *)createClassDescription;
- (NSDictionary *)resolvedKeyDictionary;
@end

/* Delete an object. */
@interface NSDeleteCommand : NSScriptCommand {
@private
	NSScriptObjectSpecifier *_retro_keySpecifier;
}
- (void)setReceiversSpecifier:(NSScriptObjectSpecifier *)receiversRef;
- (NSScriptObjectSpecifier *)keySpecifier;
@end

/* Test if an object exists. */
@interface NSExistsCommand : NSScriptCommand
@end

/* Get the value of an object. */
@interface NSGetCommand : NSScriptCommand
@end

/* Move an object. */
@interface NSMoveCommand : NSScriptCommand {
@private
	NSScriptObjectSpecifier *_retro_keySpecifier;
}
- (void)setReceiversSpecifier:(NSScriptObjectSpecifier *)receiversRef;
- (NSScriptObjectSpecifier *)keySpecifier;
@end

/* Quit the program. */
@interface NSQuitCommand : NSScriptCommand
- (NSSaveOptions)saveOptions;
@end

/* Set the value of an object. */
@interface NSSetCommand : NSScriptCommand {
@private
	NSScriptObjectSpecifier *_retro_keySpecifier;
}
- (void)setReceiversSpecifier:(NSScriptObjectSpecifier *)receiversRef;
- (NSScriptObjectSpecifier *)keySpecifier;
@end
