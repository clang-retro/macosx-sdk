/*
 * NSApplicationScripting.h: the scripting methods of NSApplication.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSApplication.h>

@class NSArray, NSString;

/* The documents and windows of the application, front to back. */
@interface NSApplication (NSScripting)
- (NSArray *)orderedDocuments;
- (NSArray *)orderedWindows;
@end

/* The delegate tells if it supplies the value of a scripting key. */
@interface NSObject (NSApplicationScriptingDelegation)
- (BOOL)application:(NSApplication *)sender delegateHandlesKey:(NSString *)key;
@end
