/*
 * CGDisplayStream.h: a stream of the updates of a display, as IOSurfaces
 * (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz Display Services documentation.
 */
#ifndef CGDISPLAYSTREAM_H_
#define CGDISPLAYSTREAM_H_

#include <CoreGraphics/CGBase.h>
#include <CoreGraphics/CGDirectDisplay.h>
#include <CoreGraphics/CGError.h>
#include <CoreFoundation/CoreFoundation.h>

/* The stream API needs IOSurface and libdispatch. A sysroot without them
   leaves the API out. */
#if defined(__has_include)
#if __has_include(<IOSurface/IOSurface.h>) && __has_include(<dispatch/dispatch.h>)
#define __CG_DISPLAY_STREAM_DEPS 1
#endif
#else
#define __CG_DISPLAY_STREAM_DEPS 1
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080 && defined(__CG_DISPLAY_STREAM_DEPS)

#include <IOSurface/IOSurface.h>
#include <dispatch/dispatch.h>

CG_EXTERN_C_BEGIN

/* A display stream and an update of it. */
typedef struct CGDisplayStream *CGDisplayStreamRef;
typedef const struct CGDisplayStreamUpdate *CGDisplayStreamUpdateRef;

/* The kinds of rectangles of an update. */
enum {
	kCGDisplayStreamUpdateRefreshedRects,
	kCGDisplayStreamUpdateMovedRects,
	kCGDisplayStreamUpdateDirtyRects,
	kCGDisplayStreamUpdateReducedDirtyRects
};
typedef int32_t CGDisplayStreamUpdateRectType;

/* The states of a frame. */
enum {
	kCGDisplayStreamFrameStatusFrameComplete,
	kCGDisplayStreamFrameStatusFrameIdle,
	kCGDisplayStreamFrameStatusFrameBlank,
	kCGDisplayStreamFrameStatusStopped
};
typedef int32_t CGDisplayStreamFrameStatus;

/* The block that receives each frame. */
typedef void (^CGDisplayStreamFrameAvailableHandler)(CGDisplayStreamFrameStatus status, uint64_t displayTime, IOSurfaceRef frameSurface, CGDisplayStreamUpdateRef updateRef);

/* Return the type identifiers. */
CG_EXTERN CFTypeID CGDisplayStreamUpdateGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN CFTypeID CGDisplayStreamGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* Return the rectangles of UPDATEREF of RECTTYPE, and their number. */
CG_EXTERN const CGRect *CGDisplayStreamUpdateGetRects(CGDisplayStreamUpdateRef updateRef, CGDisplayStreamUpdateRectType rectType, size_t *rectCount) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
/* Merge two updates into a new update. */
CG_EXTERN CGDisplayStreamUpdateRef CGDisplayStreamUpdateCreateMergedUpdate(CGDisplayStreamUpdateRef firstUpdate, CGDisplayStreamUpdateRef secondUpdate) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
/* Return the distance of the moved rectangles. */
CG_EXTERN void CGDisplayStreamUpdateGetMovedRectsDelta(CGDisplayStreamUpdateRef updateRef, CGFloat *dx, CGFloat *dy) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
/* Return the number of frames that were dropped before this update. */
CG_EXTERN size_t CGDisplayStreamUpdateGetDropCount(CGDisplayStreamUpdateRef updateRef) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* The keys of the properties of a stream. */
CG_EXTERN const CFStringRef kCGDisplayStreamSourceRect AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGDisplayStreamDestinationRect AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGDisplayStreamPreserveAspectRatio AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGDisplayStreamColorSpace AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGDisplayStreamMinimumFrameTime AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGDisplayStreamShowCursor AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGDisplayStreamQueueDepth AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGDisplayStreamYCbCrMatrix AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* The values of kCGDisplayStreamYCbCrMatrix. */
CG_EXTERN const CFStringRef kCGDisplayStreamYCbCrMatrix_ITU_R_709_2 AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGDisplayStreamYCbCrMatrix_ITU_R_601_4 AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN const CFStringRef kCGDisplayStreamYCbCrMatrix_SMPTE_240M_1995 AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

/* Make a stream of DISPLAY that delivers its frames on a run loop or a queue. */
CG_EXTERN CGDisplayStreamRef CGDisplayStreamCreate(CGDirectDisplayID display, size_t outputWidth, size_t outputHeight, int32_t pixelFormat, CFDictionaryRef properties, CGDisplayStreamFrameAvailableHandler handler) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN CGDisplayStreamRef CGDisplayStreamCreateWithDispatchQueue(CGDirectDisplayID display, size_t outputWidth, size_t outputHeight, int32_t pixelFormat, CFDictionaryRef properties, dispatch_queue_t queue, CGDisplayStreamFrameAvailableHandler handler) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
/* Start and stop the stream. */
CG_EXTERN CGError CGDisplayStreamStart(CGDisplayStreamRef displayStream) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
CG_EXTERN CGError CGDisplayStreamStop(CGDisplayStreamRef displayStream) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
/* Return the run loop source of a stream that CGDisplayStreamCreate made. */
CG_EXTERN CFRunLoopSourceRef CGDisplayStreamGetRunLoopSource(CGDisplayStreamRef displayStream) AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;

CG_EXTERN_C_END

#endif

#endif
