/*
 * NSNibControlConnector.h: a connection of a nib file that sets the
 * target and action of a control.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSNibConnector.h>

/* Sets the target of the source to the destination and its action to
   the selector LABEL. */
@interface NSNibControlConnector : NSNibConnector
- (void)establishConnection;
@end
