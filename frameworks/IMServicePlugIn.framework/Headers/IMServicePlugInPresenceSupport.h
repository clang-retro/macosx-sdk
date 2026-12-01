/*
 * IMServicePlugInPresenceSupport.h: the presence support of a service plug-in.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IMServicePlugIn documentation.
 */
#import <IMServicePlugIn/IMServicePlugInTypes.h>

/* The methods of a plug-in that shows the state of the user to others. */
@protocol IMServicePlugInPresenceSupport
/* Change the properties of the session (availability, status message, picture). */
- (oneway void)updateSessionProperties:(NSDictionary *)properties;
@end
