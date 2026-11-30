/*
 * NSNibOutletConnector.h: a connection of a nib file that sets an
 * outlet.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSNibConnector.h>

/* Sets the outlet LABEL of the source to the destination. */
@interface NSNibOutletConnector : NSNibConnector
- (void)establishConnection;
@end
