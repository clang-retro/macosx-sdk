/*
 * WebPlugin.h: the methods of a WebKit plug-in view (Mac OS X 10.4 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>

/* The methods of a plug-in view. All of them are optional. */
@interface NSObject (WebPlugIn)
- (void)webPlugInInitialize;
- (void)webPlugInStart;
- (void)webPlugInStop;
- (void)webPlugInDestroy;
- (void)webPlugInSetIsSelected:(BOOL)isSelected;
- (id)objectForWebScript;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The main resource of the plug-in, when WebPlugInShouldLoadMainResourceKey is NO. */
- (void)webPlugInMainResourceDidReceiveResponse:(NSURLResponse *)response;
- (void)webPlugInMainResourceDidReceiveData:(NSData *)data;
- (void)webPlugInMainResourceDidFailWithError:(NSError *)error;
- (void)webPlugInMainResourceDidFinishLoading;
#endif
@end
