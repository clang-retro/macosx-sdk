/*
 * CGDisplayConfiguration.h: change the arrangement and the modes of the displays.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Quartz Display Services and Quartz Event Services documentation.
 */
#ifndef CGDISPLAYCONFIGURATION_H_
#define CGDISPLAYCONFIGURATION_H_

#include <CoreGraphics/CGDirectDisplay.h>
#include <IOKit/IOTypes.h>

CG_EXTERN_C_BEGIN

typedef struct _CGDisplayConfigRef *CGDisplayConfigRef;

/* How long a configuration stays. */
enum {
	kCGConfigureForAppOnly = 0,
	kCGConfigureForSession = 1,
	kCGConfigurePermanently = 2
};
typedef uint32_t CGConfigureOption;

/* The flags of a reconfiguration callback. */
enum {
	kCGDisplayBeginConfigurationFlag = (1 << 0),
	kCGDisplayMovedFlag = (1 << 1),
	kCGDisplaySetMainFlag = (1 << 2),
	kCGDisplaySetModeFlag = (1 << 3),
	kCGDisplayAddFlag = (1 << 4),
	kCGDisplayRemoveFlag = (1 << 5),
	kCGDisplayEnabledFlag = (1 << 8),
	kCGDisplayDisabledFlag = (1 << 9),
	kCGDisplayMirrorFlag = (1 << 10),
	kCGDisplayUnMirrorFlag = (1 << 11),
	kCGDisplayDesktopShapeChangedFlag = (1 << 12)
};
typedef uint32_t CGDisplayChangeSummaryFlags;

/* The function that Quartz calls before and after a display changes. */
typedef void (*CGDisplayReconfigurationCallBack)(CGDirectDisplayID display, CGDisplayChangeSummaryFlags flags, void *userInfo);

CG_EXTERN CGError CGBeginDisplayConfiguration(CGDisplayConfigRef *pConfigRef) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGError CGConfigureDisplayOrigin(CGDisplayConfigRef configRef, CGDirectDisplayID display, CGDisplayCoord x, CGDisplayCoord y) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGError CGConfigureDisplayMode(CGDisplayConfigRef configRef, CGDirectDisplayID display, CFDictionaryRef mode) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGError CGConfigureDisplayStereoOperation(CGDisplayConfigRef configRef, CGDirectDisplayID display, boolean_t stereo, boolean_t forceBlueLine) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGError CGConfigureDisplayMirrorOfDisplay(CGDisplayConfigRef configRef, CGDirectDisplayID display, CGDirectDisplayID masterDisplay) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGError CGCompleteDisplayConfiguration(CGDisplayConfigRef configRef, CGConfigureOption option) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGError CGCancelDisplayConfiguration(CGDisplayConfigRef configRef) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN void CGRestorePermanentDisplayConfiguration(void) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGError CGDisplayRegisterReconfigurationCallback(CGDisplayReconfigurationCallBack proc, void *userInfo) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CGError CGDisplayRemoveReconfigurationCallback(CGDisplayReconfigurationCallBack proc, void *userInfo) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN CGError CGDisplaySetStereoOperation(CGDirectDisplayID display, boolean_t stereo, boolean_t forceBlueLine, CGConfigureOption option) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The state of a display. */
CG_EXTERN boolean_t CGDisplayIsActive(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN boolean_t CGDisplayIsAsleep(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN boolean_t CGDisplayIsOnline(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN boolean_t CGDisplayIsMain(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN boolean_t CGDisplayIsBuiltin(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN boolean_t CGDisplayIsInMirrorSet(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN boolean_t CGDisplayIsAlwaysInMirrorSet(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN boolean_t CGDisplayIsInHWMirrorSet(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGDirectDisplayID CGDisplayMirrorsDisplay(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN boolean_t CGDisplayUsesOpenGLAcceleration(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN boolean_t CGDisplayIsStereo(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGDirectDisplayID CGDisplayPrimaryDisplay(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN uint32_t CGDisplayUnitNumber(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN uint32_t CGDisplayVendorNumber(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN uint32_t CGDisplayModelNumber(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN uint32_t CGDisplaySerialNumber(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN io_service_t CGDisplayIOServicePort(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
CG_EXTERN CGSize CGDisplayScreenSize(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
CG_EXTERN double CGDisplayRotation(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
CG_EXTERN CGColorSpaceRef CGDisplayCopyColorSpace(CGDirectDisplayID display) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Set the display mode of DISPLAY in the configuration CONFIG. OPTIONS is reserved; use NULL. */
CG_EXTERN CGError CGConfigureDisplayWithDisplayMode(CGDisplayConfigRef config, CGDirectDisplayID display, CGDisplayModeRef mode, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

CG_EXTERN_C_END

#endif
