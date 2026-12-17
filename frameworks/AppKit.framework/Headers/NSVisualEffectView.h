/*
 * NSVisualEffectView.h: a view with a blurred, translucent background
 * (10.10 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <AppKit/NSView.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000

@class NSImage;

/* The material that the view shows. */
enum {
	NSVisualEffectMaterialAppearanceBased = 0,
	NSVisualEffectMaterialLight = 1,
	NSVisualEffectMaterialDark = 2,
	NSVisualEffectMaterialTitlebar = 3,
	NSVisualEffectMaterialSelection = 4,
	NSVisualEffectMaterialMenu = 5,
	NSVisualEffectMaterialPopover = 6,
	NSVisualEffectMaterialSidebar = 7,
	NSVisualEffectMaterialMediumLight = 8,
	NSVisualEffectMaterialUltraDark = 9,
	NSVisualEffectMaterialHeaderView = 10,
	NSVisualEffectMaterialSheet = 11,
	NSVisualEffectMaterialWindowBackground = 12,
	NSVisualEffectMaterialHUDWindow = 13,
	NSVisualEffectMaterialFullScreenUI = 15,
	NSVisualEffectMaterialToolTip = 17,
	NSVisualEffectMaterialContentBackground = 18,
	NSVisualEffectMaterialUnderWindowBackground = 21,
	NSVisualEffectMaterialUnderPageBackground = 22
};
typedef NSInteger NSVisualEffectMaterial;

/* What the view blurs: the content behind the window, or the content
 * of the window behind the view. */
enum {
	NSVisualEffectBlendingModeBehindWindow = 0,
	NSVisualEffectBlendingModeWithinWindow = 1
};
typedef NSInteger NSVisualEffectBlendingMode;

/* When the view shows the effect as active. */
enum {
	NSVisualEffectStateFollowsWindowActiveState = 0,
	NSVisualEffectStateActive = 1,
	NSVisualEffectStateInactive = 2
};
typedef NSInteger NSVisualEffectState;

/* A view that shows a material behind its subviews. */
@interface NSVisualEffectView : NSView
@property NSVisualEffectMaterial material;
@property NSVisualEffectBlendingMode blendingMode;
@property NSVisualEffectState state;
/* An image whose alpha channel masks the effect. */
@property (retain) NSImage *maskImage;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101200
@property (getter=isEmphasized) BOOL emphasized;
#endif
@end

#endif
