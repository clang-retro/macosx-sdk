/*
 * CVDisplayLink.h: display links, which call a program for each frame of a display.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Video documentation.
 */
#ifndef __COREVIDEO_CVDISPLAYLINK_H__
#define __COREVIDEO_CVDISPLAYLINK_H__

#include <ApplicationServices/ApplicationServices.h>
#include <OpenGL/OpenGL.h>
#include <QuartzCore/CVBase.h>
#include <QuartzCore/CVReturn.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A display link. */
typedef struct __CVDisplayLink *CVDisplayLinkRef;

/* Called for each video frame that the display shows. */
typedef CVReturn (*CVDisplayLinkOutputCallback)(CVDisplayLinkRef displayLink, const CVTimeStamp *inNow,
    const CVTimeStamp *inOutputTime, CVOptionFlags flagsIn, CVOptionFlags *flagsOut,
    void *displayLinkContext);

/* Return the type of the display links. */
CV_EXPORT CFTypeID CVDisplayLinkGetTypeID(void) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Make a display link for a set of displays. */
CV_EXPORT CVReturn CVDisplayLinkCreateWithCGDisplays(CGDirectDisplayID *displayArray, CFIndex count,
    CVDisplayLinkRef *displayLinkOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Make a display link for the displays of an OpenGL display mask. */
CV_EXPORT CVReturn CVDisplayLinkCreateWithOpenGLDisplayMask(CGOpenGLDisplayMask mask,
    CVDisplayLinkRef *displayLinkOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Make a display link for one display. */
CV_EXPORT CVReturn CVDisplayLinkCreateWithCGDisplay(CGDirectDisplayID displayID,
    CVDisplayLinkRef *displayLinkOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Make a display link for all active displays. */
CV_EXPORT CVReturn CVDisplayLinkCreateWithActiveCGDisplays(CVDisplayLinkRef *displayLinkOut) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Set the current display of a display link. */
CV_EXPORT CVReturn CVDisplayLinkSetCurrentCGDisplay(CVDisplayLinkRef displayLink,
    CGDirectDisplayID displayID) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Set the current display of a display link from an OpenGL context. */
CV_EXPORT CVReturn CVDisplayLinkSetCurrentCGDisplayFromOpenGLContext(CVDisplayLinkRef displayLink,
    CGLContextObj cglContext, CGLPixelFormatObj cglPixelFormat) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the current display of a display link. */
CV_EXPORT CGDirectDisplayID CVDisplayLinkGetCurrentCGDisplay(CVDisplayLinkRef displayLink) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Set the function that a display link calls for each frame. */
CV_EXPORT CVReturn CVDisplayLinkSetOutputCallback(CVDisplayLinkRef displayLink,
    CVDisplayLinkOutputCallback callback, void *userInfo) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Start a display link. */
CV_EXPORT CVReturn CVDisplayLinkStart(CVDisplayLinkRef displayLink) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Stop a display link. */
CV_EXPORT CVReturn CVDisplayLinkStop(CVDisplayLinkRef displayLink) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the nominal refresh period of the current display. */
CV_EXPORT CVTime CVDisplayLinkGetNominalOutputVideoRefreshPeriod(CVDisplayLinkRef displayLink) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the latency of the current display. */
CV_EXPORT CVTime CVDisplayLinkGetOutputVideoLatency(CVDisplayLinkRef displayLink) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Return the measured refresh period of the current display, in seconds. */
CV_EXPORT double CVDisplayLinkGetActualOutputVideoRefreshPeriod(CVDisplayLinkRef displayLink) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Tell if a display link runs. */
CV_EXPORT Boolean CVDisplayLinkIsRunning(CVDisplayLinkRef displayLink) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Get the current time of a display link. */
CV_EXPORT CVReturn CVDisplayLinkGetCurrentTime(CVDisplayLinkRef displayLink, CVTimeStamp *outTime) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Change a time stamp to the time base of the display link. */
CV_EXPORT CVReturn CVDisplayLinkTranslateTime(CVDisplayLinkRef displayLink, const CVTimeStamp *inTime,
    CVTimeStamp *outTime) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Add a reference to a display link. */
CV_EXPORT CVDisplayLinkRef CVDisplayLinkRetain(CVDisplayLinkRef displayLink) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
/* Remove a reference from a display link. */
CV_EXPORT void CVDisplayLinkRelease(CVDisplayLinkRef displayLink) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
