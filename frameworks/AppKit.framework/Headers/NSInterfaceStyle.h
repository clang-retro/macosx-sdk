/*
 * NSInterfaceStyle.h: the look and feel of the user interface objects.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSResponder.h>
#import <AppKit/AppKitDefines.h>

@class NSString;

/* The interface styles. */
enum {
	NSNoInterfaceStyle = 0,
	NSNextStepInterfaceStyle = 1,
	NSWindows95InterfaceStyle = 2,
	NSMacintoshInterfaceStyle = 3
};
typedef unsigned int NSInterfaceStyle;

/* Get the interface style of a responder for a defaults key. */
APPKIT_EXTERN NSInterfaceStyle NSInterfaceStyleForKey(NSString *key, NSResponder *responder);

/* The interface style of a responder. */
@interface NSResponder (NSInterfaceStyle)
- (NSInterfaceStyle)interfaceStyle;
- (void)setInterfaceStyle:(NSInterfaceStyle)interfaceStyle;
@end

/* The user defaults key of the interface style. */
APPKIT_EXTERN NSString *NSInterfaceStyleDefault;
