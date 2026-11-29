/*
 * NSAffineTransform.h: the drawing methods that the Application Kit
 * adds to NSAffineTransform.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSAffineTransform.h>
#import <AppKit/AppKitDefines.h>

@class NSBezierPath;

/* Apply a transformation to the current graphics context or to a
   path. */
@interface NSAffineTransform (NSAppKitAdditions)
- (NSBezierPath *)transformBezierPath:(NSBezierPath *)aPath;
- (void)set;
- (void)concat;
@end
