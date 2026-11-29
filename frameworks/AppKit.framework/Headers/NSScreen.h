/*
 * NSScreen.h: the displays of the computer.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

@class NSArray, NSDictionary;

/* One display. The first screen of +screens has the menu bar. */
@interface NSScreen : NSObject {
@private
	void *_retro_NSScreen_reserved[7];
}
+ (NSArray *)screens;
+ (NSScreen *)mainScreen;
+ (NSScreen *)deepestScreen;
- (NSRect)frame;
- (NSRect)visibleFrame;
- (NSDictionary *)deviceDescription;
- (float)userSpaceScaleFactor AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
@end
