/*
 * CGWindow.h: the list and the images of the windows (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz Window Services documentation.
 */
#ifndef CGWINDOW_H_
#define CGWINDOW_H_

#include <CoreGraphics/CGBase.h>
#include <CoreGraphics/CGGeometry.h>
#include <CoreGraphics/CGImage.h>

CG_EXTERN_C_BEGIN

typedef uint32_t CGWindowID;
#define kCGNullWindowID ((CGWindowID)0)

/* How other processes can read a window. */
enum {
	kCGWindowSharingNone = 0,
	kCGWindowSharingReadOnly = 1,
	kCGWindowSharingReadWrite = 2
};
typedef uint32_t CGWindowSharingType;

/* The backing store of a window. */
enum {
	kCGBackingStoreRetained = 0,
	kCGBackingStoreNonretained = 1,
	kCGBackingStoreBuffered = 2
};
typedef uint32_t CGWindowBackingType;

/* The windows that a window list holds. */
enum {
	kCGWindowListOptionAll = 0,
	kCGWindowListOptionOnScreenOnly = (1 << 0),
	kCGWindowListOptionOnScreenAboveWindow = (1 << 1),
	kCGWindowListOptionOnScreenBelowWindow = (1 << 2),
	kCGWindowListOptionIncludingWindow = (1 << 3),
	kCGWindowListExcludeDesktopElements = (1 << 4)
};
typedef uint32_t CGWindowListOption;

/* How an image of windows is made. */
enum {
	kCGWindowImageDefault = 0,
	kCGWindowImageBoundsIgnoreFraming = (1 << 0),
	kCGWindowImageShouldBeOpaque = (1 << 1),
	kCGWindowImageOnlyShadows = (1 << 2)
};
typedef uint32_t CGWindowImageOption;

/* The keys of a window description dictionary. */
CG_EXTERN const CFStringRef kCGWindowNumber AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCGWindowStoreType AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCGWindowLayer AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCGWindowBounds AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCGWindowSharingState AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCGWindowAlpha AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCGWindowOwnerPID AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCGWindowMemoryUsage AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCGWindowWorkspace AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCGWindowOwnerName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCGWindowName AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCGWindowIsOnscreen AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN const CFStringRef kCGWindowBackingLocationVideoMemory AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN CFArrayRef CGWindowListCopyWindowInfo(CGWindowListOption option, CGWindowID relativeToWindow) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFArrayRef CGWindowListCreate(CGWindowListOption option, CGWindowID relativeToWindow) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CFArrayRef CGWindowListCreateDescriptionFromArray(CFArrayRef windowArray) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGImageRef CGWindowListCreateImage(CGRect screenBounds, CGWindowListOption listOption, CGWindowID windowID, CGWindowImageOption imageOption) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGImageRef CGWindowListCreateImageFromArray(CGRect screenBounds, CFArrayRef windowArray, CGWindowImageOption imageOption) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

CG_EXTERN_C_END

#endif
