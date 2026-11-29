/*
 * NSObjectScripting.h: the scripting methods of each object.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSDictionary, NSScriptObjectSpecifier, NSString;

/* Get and set the scripting properties of an object, and make new
   objects for scripts (10.5 and later). */
@interface NSObject (NSScripting)
- (id)scriptingValueForSpecifier:(NSScriptObjectSpecifier *)objectSpecifier AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSDictionary *)scriptingProperties AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setScriptingProperties:(NSDictionary *)properties AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)copyScriptingValue:(id)value forKey:(NSString *)key withProperties:(NSDictionary *)properties AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)newScriptingObjectOfClass:(Class)objectClass forValueForKey:(NSString *)key withContentsValue:(id)contentsValue properties:(NSDictionary *)properties AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end
