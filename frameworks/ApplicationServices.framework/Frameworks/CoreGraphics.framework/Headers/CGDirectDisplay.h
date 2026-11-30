/*
 * CGDirectDisplay.h: the displays and their modes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz Display Services and Quartz Event Services documentation.
 */
#ifndef CGDIRECTDISPLAY_H_
#define CGDIRECTDISPLAY_H_

#include <CoreGraphics/CGBase.h>
#include <CoreGraphics/CGContext.h>
#include <CoreGraphics/CGError.h>
#include <CoreGraphics/CGGeometry.h>
#include <CoreGraphics/CGWindowLevel.h>
#include <mach/boolean.h>

CG_EXTERN_C_BEGIN

/* A display. Mac OS X 10.5 changed the type to an integer of the same
 * size. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= MAC_OS_X_VERSION_10_5
typedef uint32_t CGDirectDisplayID;
#else
typedef struct _CGDirectDisplayID *CGDirectDisplayID;
#endif
typedef struct _CGDirectPaletteRef *CGDirectPaletteRef;

typedef uint32_t CGDisplayCount;
typedef uint32_t CGTableCount;
typedef int32_t CGDisplayCoord;
typedef uint8_t CGByteValue;
typedef uint32_t CGOpenGLDisplayMask;
typedef uint32_t CGBeamPosition;
typedef int32_t CGMouseDelta;
typedef double CGRefreshRate;
typedef CGError CGDisplayErr;
typedef float CGGammaValue;

#define kCGNullDirectDisplay ((CGDirectDisplayID)0)
#define kCGDirectMainDisplay CGMainDisplayID()
#define kCGDisplayNoErr kCGErrorSuccess

/* The options of the capture functions. */
typedef uint32_t CGCaptureOptions;
enum {
	kCGCaptureNoOptions = 0,
	kCGCaptureNoFill = (1 << 0)
};

/* The keys of a display mode dictionary. */
CG_EXTERN const CFStringRef kCGDisplayWidth;
CG_EXTERN const CFStringRef kCGDisplayHeight;
CG_EXTERN const CFStringRef kCGDisplayMode;
CG_EXTERN const CFStringRef kCGDisplayBitsPerPixel;
CG_EXTERN const CFStringRef kCGDisplayBitsPerSample;
CG_EXTERN const CFStringRef kCGDisplaySamplesPerPixel;
CG_EXTERN const CFStringRef kCGDisplayRefreshRate;
CG_EXTERN const CFStringRef kCGDisplayModeUsableForDesktopGUI;
CG_EXTERN const CFStringRef kCGDisplayIOFlags;
CG_EXTERN const CFStringRef kCGDisplayModeIsSafeForHardware AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN const CFStringRef kCGDisplayModeIsInterlaced AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN const CFStringRef kCGDisplayModeIsStretched AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN const CFStringRef kCGDisplayModeIsTelevisionOutput AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#define kCGDisplayBytesPerRow CFSTR("kCGDisplayBytesPerRow")
#define kCGIODisplayModeID CFSTR("IODisplayModeID")

/* Find the displays. */
CG_EXTERN CGDirectDisplayID CGMainDisplayID(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGDisplayErr CGGetDisplaysWithPoint(CGPoint point, CGDisplayCount maxDisplays, CGDirectDisplayID *dspys, CGDisplayCount *dspyCnt);
CG_EXTERN CGDisplayErr CGGetDisplaysWithRect(CGRect rect, CGDisplayCount maxDisplays, CGDirectDisplayID *dspys, CGDisplayCount *dspyCnt);
CG_EXTERN CGDisplayErr CGGetDisplaysWithOpenGLDisplayMask(CGOpenGLDisplayMask mask, CGDisplayCount maxDisplays, CGDirectDisplayID *dspys, CGDisplayCount *dspyCnt);
CG_EXTERN CGDisplayErr CGGetActiveDisplayList(CGDisplayCount maxDisplays, CGDirectDisplayID *activeDspys, CGDisplayCount *dspyCnt);
CG_EXTERN CGDisplayErr CGGetOnlineDisplayList(CGDisplayCount maxDisplays, CGDirectDisplayID *onlineDspys, CGDisplayCount *dspyCnt) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGOpenGLDisplayMask CGDisplayIDToOpenGLDisplayMask(CGDirectDisplayID display);
CG_EXTERN CGDirectDisplayID CGOpenGLDisplayMaskToDisplayID(CGOpenGLDisplayMask mask) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

/* The size and the modes of a display. */
CG_EXTERN CGRect CGDisplayBounds(CGDirectDisplayID display);
CG_EXTERN size_t CGDisplayPixelsWide(CGDirectDisplayID display);
CG_EXTERN size_t CGDisplayPixelsHigh(CGDirectDisplayID display);
CG_EXTERN CFArrayRef CGDisplayAvailableModes(CGDirectDisplayID display);
CG_EXTERN CFDictionaryRef CGDisplayBestModeForParameters(CGDirectDisplayID display, size_t bitsPerPixel, size_t width, size_t height, boolean_t *exactMatch);
CG_EXTERN CFDictionaryRef CGDisplayBestModeForParametersAndRefreshRate(CGDirectDisplayID display, size_t bitsPerPixel, size_t width, size_t height, CGRefreshRate refresh, boolean_t *exactMatch);
CG_EXTERN CFDictionaryRef CGDisplayBestModeForParametersAndRefreshRateWithProperty(CGDirectDisplayID display, size_t bitsPerPixel, size_t width, size_t height, CGRefreshRate refresh, CFStringRef property, boolean_t *exactMatch) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CFDictionaryRef CGDisplayCurrentMode(CGDirectDisplayID display);
CG_EXTERN CGDisplayErr CGDisplaySwitchToMode(CGDirectDisplayID display, CFDictionaryRef mode);
CG_EXTERN size_t CGDisplayBitsPerPixel(CGDirectDisplayID display);
CG_EXTERN size_t CGDisplayBitsPerSample(CGDirectDisplayID display);
CG_EXTERN size_t CGDisplaySamplesPerPixel(CGDirectDisplayID display);
CG_EXTERN size_t CGDisplayBytesPerRow(CGDirectDisplayID display);

/* The gamma tables. */
CG_EXTERN CGDisplayErr CGSetDisplayTransferByFormula(CGDirectDisplayID display, CGGammaValue redMin, CGGammaValue redMax, CGGammaValue redGamma, CGGammaValue greenMin, CGGammaValue greenMax, CGGammaValue greenGamma, CGGammaValue blueMin, CGGammaValue blueMax, CGGammaValue blueGamma);
CG_EXTERN CGDisplayErr CGGetDisplayTransferByFormula(CGDirectDisplayID display, CGGammaValue *redMin, CGGammaValue *redMax, CGGammaValue *redGamma, CGGammaValue *greenMin, CGGammaValue *greenMax, CGGammaValue *greenGamma, CGGammaValue *blueMin, CGGammaValue *blueMax, CGGammaValue *blueGamma);
CG_EXTERN CGTableCount CGDisplayGammaTableCapacity(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CGDisplayErr CGSetDisplayTransferByTable(CGDirectDisplayID display, CGTableCount tableSize, const CGGammaValue *redTable, const CGGammaValue *greenTable, const CGGammaValue *blueTable);
CG_EXTERN CGDisplayErr CGGetDisplayTransferByTable(CGDirectDisplayID display, CGTableCount capacity, CGGammaValue *redTable, CGGammaValue *greenTable, CGGammaValue *blueTable, CGTableCount *sampleCount);
CG_EXTERN CGDisplayErr CGSetDisplayTransferByByteTable(CGDirectDisplayID display, CGTableCount tableSize, const CGByteValue *redTable, const CGByteValue *greenTable, const CGByteValue *blueTable);
CG_EXTERN void CGDisplayRestoreColorSyncSettings(void);

/* Capture the displays. */
CG_EXTERN boolean_t CGDisplayIsCaptured(CGDirectDisplayID display);
CG_EXTERN CGDisplayErr CGDisplayCapture(CGDirectDisplayID display);
CG_EXTERN CGDisplayErr CGDisplayCaptureWithOptions(CGDirectDisplayID display, CGCaptureOptions options) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CGDisplayErr CGDisplayRelease(CGDirectDisplayID display);
CG_EXTERN CGDisplayErr CGCaptureAllDisplays(void);
CG_EXTERN CGDisplayErr CGCaptureAllDisplaysWithOptions(CGCaptureOptions options) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CGDisplayErr CGReleaseAllDisplays(void);
CG_EXTERN uint32_t CGShieldingWindowID(CGDirectDisplayID display);
CG_EXTERN CGWindowLevel CGShieldingWindowLevel(void);
CG_EXTERN CGContextRef CGDisplayGetDrawingContext(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* The frame buffer. */
CG_EXTERN void *CGDisplayBaseAddress(CGDirectDisplayID display);
CG_EXTERN void *CGDisplayAddressForPosition(CGDirectDisplayID display, CGDisplayCoord x, CGDisplayCoord y);
CG_EXTERN CGDisplayErr CGDisplayWaitForBeamPositionOutsideLines(CGDirectDisplayID display, CGBeamPosition upperScanLine, CGBeamPosition lowerScanLine);
CG_EXTERN CGBeamPosition CGDisplayBeamPosition(CGDirectDisplayID display);

/* The cursor. */
CG_EXTERN CGDisplayErr CGDisplayHideCursor(CGDirectDisplayID display);
CG_EXTERN CGDisplayErr CGDisplayShowCursor(CGDirectDisplayID display);
CG_EXTERN CGDisplayErr CGDisplayMoveCursorToPoint(CGDirectDisplayID display, CGPoint point);
CG_EXTERN void CGGetLastMouseDelta(CGMouseDelta *deltaX, CGMouseDelta *deltaY);

/* The palette of an indexed display. */
CG_EXTERN boolean_t CGDisplayCanSetPalette(CGDirectDisplayID display);
CG_EXTERN CGDisplayErr CGDisplaySetPalette(CGDirectDisplayID display, CGDirectPaletteRef palette);

CG_EXTERN_C_END

#endif
