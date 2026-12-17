/*
 * NSUserInterfaceLayout.h: the direction and the orientation of a
 * layout (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <Foundation/NSObjCRuntime.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* The direction of the text and the controls of a user interface. */
enum {
	NSUserInterfaceLayoutDirectionLeftToRight = 0,
	NSUserInterfaceLayoutDirectionRightToLeft = 1
};
typedef NSInteger NSUserInterfaceLayoutDirection;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1090
/* The axis of a layout, for example of a stack view (10.9 and later). */
enum {
	NSUserInterfaceLayoutOrientationHorizontal = 0,
	NSUserInterfaceLayoutOrientationVertical = 1
};
typedef NSInteger NSUserInterfaceLayoutOrientation;
#endif
