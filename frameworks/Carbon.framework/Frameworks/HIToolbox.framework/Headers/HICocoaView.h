/*
 * HICocoaView.h: the views of HIToolbox that hold a Cocoa view, and the
 * drawing of a Cocoa image in a view. Mac OS X 10.5 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written
 * from the public HIView documentation.
 */
#ifndef __HICOCOAVIEW__
#define __HICOCOAVIEW__

#include <AvailabilityMacros.h>
#include <HIToolbox/HIView.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/*
 * The Cocoa view and image classes. In Objective-C they are the classes of
 * AppKit. In C and C++ they are incomplete structs.
 */
#ifdef __OBJC__
@class NSView;
@class NSImage;
#else
typedef struct NSView NSView;
typedef struct NSImage NSImage;
#endif

/* Make a view that holds the Cocoa view inNSView. */
extern OSStatus HICocoaViewCreate(NSView *inNSView, OptionBits inOptions, HIViewRef *outHIView) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* Set the Cocoa view of the view inHIView. */
extern OSStatus HICocoaViewSetView(HIViewRef inHIView, NSView *inNSView) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* Return the Cocoa view of the view inView. */
extern NSView *HICocoaViewGetView(HIViewRef inView) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* Draw the Cocoa image inImage in the rectangle inBounds of the context inContext. */
extern OSStatus HIViewDrawNSImage(CGContextRef inContext, const HIRect *inBounds, NSImage *inImage) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif /* __HICOCOAVIEW__ */
