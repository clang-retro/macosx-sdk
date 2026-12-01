/*
 * NSScriptClassDescription.h: the scripting description of a class.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSClassDescription.h>
#include <CoreFoundation/CFBase.h>

@class NSScriptCommandDescription, NSString, NSDictionary;

/* The description of a scriptable class: its Apple event code, its
   attributes, its elements and its commands. */
@interface NSScriptClassDescription : NSClassDescription {
@private
	void *_retro_NSScriptClassDescription_reserved[9];
}
+ (NSScriptClassDescription *)classDescriptionForClass:(Class)aClass;
- (id)initWithSuiteName:(NSString *)suiteName className:(NSString *)className dictionary:(NSDictionary *)classDeclaration;
- (NSString *)suiteName;
- (NSString *)className;
- (NSString *)implementationClassName AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSScriptClassDescription *)superclassDescription;
- (FourCharCode)appleEventCode;
- (BOOL)matchesAppleEventCode:(FourCharCode)appleEventCode;
- (BOOL)supportsCommand:(NSScriptCommandDescription *)commandDescription;
- (SEL)selectorForCommand:(NSScriptCommandDescription *)commandDescription;
- (NSString *)typeForKey:(NSString *)key;
- (NSScriptClassDescription *)classDescriptionForKey:(NSString *)key;
- (FourCharCode)appleEventCodeForKey:(NSString *)key;
- (NSString *)keyWithAppleEventCode:(FourCharCode)appleEventCode;
- (NSString *)defaultSubcontainerAttributeKey;
- (BOOL)isLocationRequiredToCreateForKey:(NSString *)toManyRelationshipKey;
- (BOOL)hasPropertyForKey:(NSString *)key AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)hasOrderedToManyRelationshipForKey:(NSString *)key AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)hasReadablePropertyForKey:(NSString *)key AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)hasWritablePropertyForKey:(NSString *)key AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The deprecated methods of a script class description. */
@interface NSScriptClassDescription (NSDeprecated)
- (BOOL)isReadOnlyKey:(NSString *)key;
@end
#endif

/* The scripting class description methods of each object. */
@interface NSObject (NSScriptClassDescription)
- (FourCharCode)classCode;
- (NSString *)className;
@end
