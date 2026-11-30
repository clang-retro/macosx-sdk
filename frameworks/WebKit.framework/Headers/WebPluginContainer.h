/*
 * WebPluginContainer.h: the methods that a plug-in can call on its
 * container (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <AppKit/AppKit.h>

@class WebFrame;

@interface NSObject (WebPlugInContainer)
- (void)webPlugInContainerLoadRequest:(NSURLRequest *)request inFrame:(NSString *)target;
- (void)webPlugInContainerShowStatus:(NSString *)message;
- (NSColor *)webPlugInContainerSelectionColor;
- (WebFrame *)webFrame;
@end
