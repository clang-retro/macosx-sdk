/*
 * CGWindowLevel.h: the levels of the windows of the window server.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz documentation.
 */
#ifndef CGWINDOWLEVEL_H_
#define CGWINDOWLEVEL_H_

#include <CoreGraphics/CGBase.h>

CG_EXTERN_C_BEGIN

typedef int32_t CGWindowLevel;
typedef int32_t CGWindowLevelKey;

/* The keys of the levels, for CGWindowLevelForKey. */
enum _CGCommonWindowLevelKey {
	kCGBaseWindowLevelKey = 0,
	kCGMinimumWindowLevelKey,
	kCGDesktopWindowLevelKey,
	kCGBackstopMenuLevelKey,
	kCGNormalWindowLevelKey,
	kCGFloatingWindowLevelKey,
	kCGTornOffMenuWindowLevelKey,
	kCGDockWindowLevelKey,
	kCGMainMenuWindowLevelKey,
	kCGStatusWindowLevelKey,
	kCGModalPanelWindowLevelKey,
	kCGPopUpMenuWindowLevelKey,
	kCGDraggingWindowLevelKey,
	kCGScreenSaverWindowLevelKey,
	kCGMaximumWindowLevelKey,
	kCGOverlayWindowLevelKey,
	kCGHelpWindowLevelKey,
	kCGUtilityWindowLevelKey,
	kCGDesktopIconWindowLevelKey,
	kCGCursorWindowLevelKey,
	kCGAssistiveTechHighWindowLevelKey,
	kCGNumberOfWindowLevelKeys
};

CG_EXTERN CGWindowLevel CGWindowLevelForKey(CGWindowLevelKey key);

/* The values of the common levels. */
#define kCGNormalWindowLevel 0
#define kCGFloatingWindowLevel 3
#define kCGTornOffMenuWindowLevel 3
#define kCGModalPanelWindowLevel 8
#define kCGUtilityWindowLevel 19
#define kCGDockWindowLevel 20
#define kCGMainMenuWindowLevel 24
#define kCGStatusWindowLevel 25
#define kCGPopUpMenuWindowLevel 101
#define kCGOverlayWindowLevel 102
#define kCGHelpWindowLevel 200
#define kCGDraggingWindowLevel 500
#define kCGScreenSaverWindowLevel 1000

CG_EXTERN_C_END

#endif
