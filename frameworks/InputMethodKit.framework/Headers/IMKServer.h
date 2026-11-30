/*
 * IMKServer.h: the server object of an input method, that connects the
 * input method to its clients.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Input Method Kit documentation.
 */
#import <Cocoa/Cocoa.h>

@interface IMKServer : NSObject {
@private
    id _private;
}
- (id)initWithName:(NSString *)name bundleIdentifier:(NSString *)bundleIdentifier;
- (id)initWithName:(NSString *)name controllerClass:(Class)controllerClassID
     delegateClass:(Class)delegateClassID;
- (NSBundle *)bundle;
@end
