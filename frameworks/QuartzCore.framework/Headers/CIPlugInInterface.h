/*
 * CIPlugInInterface.h: the protocol of the principal class of an image
 * unit (a plug-in with Core Image filters), 10.4 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#import <Foundation/Foundation.h>

/* The principal class of an image unit implements this method. It
 * registers the filters of the plug-in and returns YES on success. */
@protocol CIPlugInRegistration
- (BOOL)load:(void *)host;
@end
