/*
 * NSScriptSuiteRegistry.h: the registry of the scripting suites of a
 * program.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#include <CoreFoundation/CFBase.h>

@class NSArray, NSBundle, NSData, NSDictionary, NSScriptClassDescription,
	NSScriptCommandDescription, NSString;

/* The scripting suites, classes and commands that a program has. */
@interface NSScriptSuiteRegistry : NSObject {
@private
	void *_retro_reserved[14];
	void *_retro_NSScriptSuiteRegistry_reserved[2];
}
+ (NSScriptSuiteRegistry *)sharedScriptSuiteRegistry;
+ (void)setSharedScriptSuiteRegistry:(NSScriptSuiteRegistry *)registry;
- (void)loadSuitesFromBundle:(NSBundle *)bundle;
- (void)loadSuiteWithDictionary:(NSDictionary *)suiteDeclaration fromBundle:(NSBundle *)bundle;
- (void)registerClassDescription:(NSScriptClassDescription *)classDescription;
- (void)registerCommandDescription:(NSScriptCommandDescription *)commandDescription;
- (NSArray *)suiteNames;
- (FourCharCode)appleEventCodeForSuite:(NSString *)suiteName;
- (NSBundle *)bundleForSuite:(NSString *)suiteName;
- (NSDictionary *)classDescriptionsInSuite:(NSString *)suiteName;
- (NSDictionary *)commandDescriptionsInSuite:(NSString *)suiteName;
- (NSString *)suiteForAppleEventCode:(FourCharCode)appleEventCode;
- (NSScriptClassDescription *)classDescriptionWithAppleEventCode:(FourCharCode)appleEventCode;
- (NSScriptCommandDescription *)commandDescriptionWithAppleEventClass:(FourCharCode)appleEventClassCode andAppleEventCode:(FourCharCode)appleEventIDCode;
- (NSData *)aeteResource:(NSString *)languageName;
@end
