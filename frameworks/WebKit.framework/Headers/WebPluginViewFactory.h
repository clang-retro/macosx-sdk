/*
 * WebPluginViewFactory.h: the factory that makes the views of a WebKit
 * plug-in (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <AppKit/AppKit.h>

/* The keys of the arguments of plugInViewWithArguments:. */
extern NSString *WebPlugInBaseURLKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern NSString *WebPlugInAttributesKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern NSString *WebPlugInContainerKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern NSString *WebPlugInContainingElementKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *WebPlugInShouldLoadMainResourceKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The protocol of the principal class of a plug-in bundle. */
@protocol WebPlugInViewFactory <NSObject>
+ (NSView *)plugInViewWithArguments:(NSDictionary *)arguments;
@end
