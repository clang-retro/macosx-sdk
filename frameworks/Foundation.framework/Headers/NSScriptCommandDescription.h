/*
 * NSScriptCommandDescription.h: the scripting description of a command.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#include <CoreFoundation/CFBase.h>

@class NSAppleEventDescriptor, NSArray, NSDictionary, NSScriptCommand, NSString;

/* The description of a command: its Apple event codes, its arguments and
   its result. */
@interface NSScriptCommandDescription : NSObject <NSCoding> {
@private
	void *_retro_NSScriptCommandDescription_reserved[8];
}
- (id)initWithSuiteName:(NSString *)suiteName commandName:(NSString *)commandName dictionary:(NSDictionary *)commandDeclaration AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSString *)suiteName;
- (NSString *)commandName;
- (FourCharCode)appleEventClassCode;
- (FourCharCode)appleEventCode;
- (NSString *)commandClassName;
- (NSString *)returnType;
- (FourCharCode)appleEventCodeForReturnType;
- (NSArray *)argumentNames;
- (NSString *)typeForArgumentWithName:(NSString *)argumentName;
- (FourCharCode)appleEventCodeForArgumentWithName:(NSString *)argumentName;
- (BOOL)isOptionalArgumentWithName:(NSString *)argumentName;
- (NSScriptCommand *)createCommandInstance;
- (NSScriptCommand *)createCommandInstanceWithZone:(NSZone *)zone;
@end
