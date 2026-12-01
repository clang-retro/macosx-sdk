/*
 * NSFileWrapperExtensions.h: the icon of a file wrapper (10.7 and
 * later; the class NSFileWrapper is in Foundation from 10.7).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSFileWrapper.h>
#import <AppKit/AppKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

@class NSImage;

/* The icon that the Application Kit shows for a file wrapper. */
@interface NSFileWrapper (NSExtensions)
- (void)setIcon:(NSImage *)icon;
- (NSImage *)icon;
@end

#endif
