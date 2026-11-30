/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QuickTime/QuickTimeVR*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __QUICKTIMEVR__
#define __QUICKTIMEVR__

#include <CoreServices/CoreServices.h>
#include <ApplicationServices/ApplicationServices.h>
#include <AvailabilityMacros.h>
#include <QuickTime/ImageCompression.h>
#include <QuickTime/Movies.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct QTVRFloatPoint QTVRFloatPoint;
typedef struct QTVRCursorRecord QTVRCursorRecord;
typedef struct QTVRAreaOfInterest QTVRAreaOfInterest;
typedef struct QTVRInterceptRecord QTVRInterceptRecord;

typedef struct OpaqueQTVRInstance *QTVRInstance;

typedef UInt32 QTVRAngularUnits;

typedef UInt32 QTVRNudgeControl;

typedef UInt32 QTVRImagingMode;

typedef UInt32 QTVRProcSelector;

typedef UInt32 QTVRViewStateType;

typedef UInt32 QTVRObjectAnimationSetting;

typedef UInt32 QTVRControlSetting;

enum {
    kQTVRDegrees = 0,
    kQTVRRadians = 1,
};

enum {
    kQTVRRight = 0,
    kQTVRUpRight = 45,
    kQTVRUp = 90,
    kQTVRUpLeft = 135,
    kQTVRLeft = 180,
    kQTVRDownLeft = 225,
    kQTVRDown = 270,
    kQTVRDownRight = 315,
};

enum {
    kQTVRCurrentMode = 0,
    kQTVRStatic = 1,
    kQTVRMotion = 2,
    kQTVRAllModes = 100,
};

enum {
    kQTVRPanoramaType = 'pano',
    kQTVRObjectType = 'obje',
};

#if !__LP64__
struct QTVRFloatPoint {
    float x;
    float y;
};
#endif

#if !__LP64__
struct QTVRCursorRecord {
    UInt16 theType;
    SInt16 rsrcID;
    Handle handle;
};
#endif

#if !__LP64__
struct QTVRAreaOfInterest {
    float panAngle;
    float tiltAngle;
    float width;
    float height;
    UInt32 flags;
};
#endif

#if !__LP64__
struct QTVRInterceptRecord {
    SInt32 reserved1;
    SInt32 selector;
    SInt32 reserved2;
    SInt32 reserved3;
    SInt32 paramCount;
    void *parameter[6];
};
#endif

typedef QTVRInterceptRecord *QTVRInterceptPtr;

typedef void (*QTVRInterceptProcPtr)(QTVRInstance qtvr, QTVRInterceptPtr qtvrMsg, SInt32 refCon, Boolean *cancel);
typedef QTVRInterceptProcPtr QTVRInterceptUPP;
extern QTVRInterceptUPP NewQTVRInterceptUPP(QTVRInterceptProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQTVRInterceptUPP(QTVRInterceptUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeQTVRInterceptUPP(QTVRInstance qtvr, QTVRInterceptPtr qtvrMsg, SInt32 refCon, Boolean *cancel, QTVRInterceptUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*QTVRLeavingNodeProcPtr)(QTVRInstance qtvr, UInt32 fromNodeID, UInt32 toNodeID, Boolean *cancel, SInt32 refCon);
typedef QTVRLeavingNodeProcPtr QTVRLeavingNodeUPP;
extern QTVRLeavingNodeUPP NewQTVRLeavingNodeUPP(QTVRLeavingNodeProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQTVRLeavingNodeUPP(QTVRLeavingNodeUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeQTVRLeavingNodeUPP(QTVRInstance qtvr, UInt32 fromNodeID, UInt32 toNodeID, Boolean *cancel, SInt32 refCon, QTVRLeavingNodeUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*QTVREnteringNodeProcPtr)(QTVRInstance qtvr, UInt32 nodeID, SInt32 refCon);
typedef QTVREnteringNodeProcPtr QTVREnteringNodeUPP;
extern QTVREnteringNodeUPP NewQTVREnteringNodeUPP(QTVREnteringNodeProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQTVREnteringNodeUPP(QTVREnteringNodeUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeQTVREnteringNodeUPP(QTVRInstance qtvr, UInt32 nodeID, SInt32 refCon, QTVREnteringNodeUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*QTVRMouseOverHotSpotProcPtr)(QTVRInstance qtvr, UInt32 hotSpotID, UInt32 flags, SInt32 refCon);
typedef QTVRMouseOverHotSpotProcPtr QTVRMouseOverHotSpotUPP;
extern QTVRMouseOverHotSpotUPP NewQTVRMouseOverHotSpotUPP(QTVRMouseOverHotSpotProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQTVRMouseOverHotSpotUPP(QTVRMouseOverHotSpotUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeQTVRMouseOverHotSpotUPP(QTVRInstance qtvr, UInt32 hotSpotID, UInt32 flags, SInt32 refCon, QTVRMouseOverHotSpotUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*QTVRImagingCompleteProcPtr)(QTVRInstance qtvr, SInt32 refCon);
typedef QTVRImagingCompleteProcPtr QTVRImagingCompleteUPP;
extern QTVRImagingCompleteUPP NewQTVRImagingCompleteUPP(QTVRImagingCompleteProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQTVRImagingCompleteUPP(QTVRImagingCompleteUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeQTVRImagingCompleteUPP(QTVRInstance qtvr, SInt32 refCon, QTVRImagingCompleteUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*QTVRBackBufferImagingProcPtr)(QTVRInstance qtvr, Rect *drawRect, UInt16 areaIndex, UInt32 flagsIn, UInt32 *flagsOut, SInt32 refCon);
typedef QTVRBackBufferImagingProcPtr QTVRBackBufferImagingUPP;
extern QTVRBackBufferImagingUPP NewQTVRBackBufferImagingUPP(QTVRBackBufferImagingProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeQTVRBackBufferImagingUPP(QTVRBackBufferImagingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeQTVRBackBufferImagingUPP(QTVRInstance qtvr, Rect *drawRect, UInt16 areaIndex, UInt32 flagsIn, UInt32 *flagsOut, SInt32 refCon, QTVRBackBufferImagingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Track QTVRGetQTVRTrack(Movie theMovie, SInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetQTVRInstance(QTVRInstance *qtvr, Track qtvrTrack, MovieController mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetAngularUnits(QTVRInstance qtvr, QTVRAngularUnits units) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern QTVRAngularUnits QTVRGetAngularUnits(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetPanAngle(QTVRInstance qtvr, float panAngle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern float QTVRGetPanAngle(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetTiltAngle(QTVRInstance qtvr, float tiltAngle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern float QTVRGetTiltAngle(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetFieldOfView(QTVRInstance qtvr, float fieldOfView) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern float QTVRGetFieldOfView(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRShowDefaultView(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetViewCenter(QTVRInstance qtvr, const QTVRFloatPoint *viewCenter) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetViewCenter(QTVRInstance qtvr, QTVRFloatPoint *viewCenter) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRNudge(QTVRInstance qtvr, QTVRNudgeControl direction) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRInteractionNudge(QTVRInstance qtvr, QTVRNudgeControl direction) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetVRWorld(QTVRInstance qtvr, QTAtomContainer *VRWorld) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetNodeInfo(QTVRInstance qtvr, UInt32 nodeID, QTAtomContainer *nodeInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGoToNodeID(QTVRInstance qtvr, UInt32 nodeID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 QTVRGetCurrentNodeID(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSType QTVRGetNodeType(QTVRInstance qtvr, UInt32 nodeID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRPtToHotSpotID(QTVRInstance qtvr, Point pt, UInt32 *hotSpotID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetHotSpotType(QTVRInstance qtvr, UInt32 hotSpotID, OSType *hotSpotType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRTriggerHotSpot(QTVRInstance qtvr, UInt32 hotSpotID, QTAtomContainer nodeInfo, QTAtom selectedAtom) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetMouseOverHotSpotProc(QTVRInstance qtvr, QTVRMouseOverHotSpotUPP mouseOverHotSpotProc, SInt32 refCon, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVREnableHotSpot(QTVRInstance qtvr, UInt32 enableFlag, UInt32 hotSpotValue, Boolean enable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 QTVRGetVisibleHotSpots(QTVRInstance qtvr, Handle hotSpots) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetHotSpotRegion(QTVRInstance qtvr, UInt32 hotSpotID, RgnHandle hotSpotRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetMouseOverTracking(QTVRInstance qtvr, Boolean enable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean QTVRGetMouseOverTracking(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetMouseDownTracking(QTVRInstance qtvr, Boolean enable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean QTVRGetMouseDownTracking(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRMouseEnter(QTVRInstance qtvr, Point pt, UInt32 *hotSpotID, WindowRef w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRMouseWithin(QTVRInstance qtvr, Point pt, UInt32 *hotSpotID, WindowRef w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRMouseLeave(QTVRInstance qtvr, Point pt, WindowRef w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRMouseDown(QTVRInstance qtvr, Point pt, UInt32 when, UInt16 modifiers, UInt32 *hotSpotID, WindowRef w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRMouseStillDown(QTVRInstance qtvr, Point pt, UInt32 *hotSpotID, WindowRef w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRMouseUp(QTVRInstance qtvr, Point pt, UInt32 *hotSpotID, WindowRef w) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRMouseStillDownExtended(QTVRInstance qtvr, Point pt, UInt32 *hotSpotID, WindowRef w, UInt32 when, UInt16 modifiers) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRMouseUpExtended(QTVRInstance qtvr, Point pt, UInt32 *hotSpotID, WindowRef w, UInt32 when, UInt16 modifiers) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRInstallInterceptProc(QTVRInstance qtvr, QTVRProcSelector selector, QTVRInterceptUPP interceptProc, SInt32 refCon, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRCallInterceptedProc(QTVRInstance qtvr, QTVRInterceptRecord *qtvrMsg) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetLeavingNodeProc(QTVRInstance qtvr, QTVRLeavingNodeUPP leavingNodeProc, SInt32 refCon, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetEnteringNodeProc(QTVRInstance qtvr, QTVREnteringNodeUPP enteringNodeProc, SInt32 refCon, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRReplaceCursor(QTVRInstance qtvr, QTVRCursorRecord *cursRecord) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetViewingLimits(QTVRInstance qtvr, UInt16 kind, float *hMin, float *hMax, float *vMin, float *vMax, float *fMin, float *fMax) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 QTVRGetConstraintStatus(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetConstraints(QTVRInstance qtvr, UInt16 kind, float *minValue, float *maxValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetConstraints(QTVRInstance qtvr, UInt16 kind, float minValue, float maxValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetAvailableResolutions(QTVRInstance qtvr, UInt16 *resolutionsMask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetBackBufferMemInfo(QTVRInstance qtvr, UInt32 geometry, UInt16 resolution, UInt32 cachePixelFormat, SInt32 *minCacheBytes, SInt32 *suggestedCacheBytes, SInt32 *fullCacheBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetBackBufferSettings(QTVRInstance qtvr, UInt32 *geometry, UInt16 *resolution, UInt32 *cachePixelFormat, SInt16 *cacheSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetBackBufferPrefs(QTVRInstance qtvr, UInt32 geometry, UInt16 resolution, UInt32 cachePixelFormat, SInt16 cacheSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetPrescreenImagingCompleteProc(QTVRInstance qtvr, QTVRImagingCompleteUPP imagingCompleteProc, SInt32 refCon, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetBackBufferImagingProc(QTVRInstance qtvr, QTVRBackBufferImagingUPP backBufferImagingProc, UInt16 numAreas, QTVRAreaOfInterest areasOfInterest[], SInt32 refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRRefreshBackBuffer(QTVRInstance qtvr, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRCoordToAngles(QTVRInstance qtvr, QTVRFloatPoint *coord, float *panAngle, float *tiltAngle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRAnglesToCoord(QTVRInstance qtvr, float panAngle, float tiltAngle, QTVRFloatPoint *coord) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRPtToAngles(QTVRInstance qtvr, Point pt, float *panAngle, float *tiltAngle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short QTVRPanToColumn(QTVRInstance qtvr, float panAngle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern float QTVRColumnToPan(QTVRInstance qtvr, short column) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern short QTVRTiltToRow(QTVRInstance qtvr, float tiltAngle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern float QTVRRowToTilt(QTVRInstance qtvr, short row) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRWrapAndConstrain(QTVRInstance qtvr, short kind, float value, float *result) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetTransitionProperty(QTVRInstance qtvr, UInt32 transitionType, UInt32 transitionProperty, SInt32 transitionValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVREnableTransition(QTVRInstance qtvr, UInt32 transitionType, Boolean enable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRUpdate(QTVRInstance qtvr, QTVRImagingMode imagingMode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRBeginUpdateStream(QTVRInstance qtvr, QTVRImagingMode imagingMode) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVREndUpdateStream(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetImagingProperty(QTVRInstance qtvr, QTVRImagingMode imagingMode, UInt32 imagingProperty, SInt32 propertyValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetImagingProperty(QTVRInstance qtvr, QTVRImagingMode imagingMode, UInt32 imagingProperty, SInt32 *propertyValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetInteractionProperty(QTVRInstance qtvr, UInt32 property, void *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetInteractionProperty(QTVRInstance qtvr, UInt32 property, void *value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetVisible(QTVRInstance qtvr, Boolean visible) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean QTVRGetVisible(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetFrameRate(QTVRInstance qtvr, float rate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern float QTVRGetFrameRate(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetViewRate(QTVRInstance qtvr, float rate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern float QTVRGetViewRate(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetViewCurrentTime(QTVRInstance qtvr, TimeValue time) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeValue QTVRGetViewCurrentTime(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TimeValue QTVRGetCurrentViewDuration(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetViewState(QTVRInstance qtvr, QTVRViewStateType viewStateType, UInt16 state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetViewState(QTVRInstance qtvr, QTVRViewStateType viewStateType, UInt16 *state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt16 QTVRGetViewStateCount(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetAnimationSetting(QTVRInstance qtvr, QTVRObjectAnimationSetting setting, Boolean enable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetAnimationSetting(QTVRInstance qtvr, QTVRObjectAnimationSetting setting, Boolean *enable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetControlSetting(QTVRInstance qtvr, QTVRControlSetting setting, Boolean enable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetControlSetting(QTVRInstance qtvr, QTVRControlSetting setting, Boolean *enable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVREnableFrameAnimation(QTVRInstance qtvr, Boolean enable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean QTVRGetFrameAnimation(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVREnableViewAnimation(QTVRInstance qtvr, Boolean enable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean QTVRGetViewAnimation(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 QTVRGetCurrentMouseMode(QTVRInstance qtvr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRSetViewParameter(QTVRInstance qtvr, UInt32 viewParameter, void *value, UInt32 flagsIn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr QTVRGetViewParameter(QTVRInstance qtvr, UInt32 viewParameter, void *value, UInt32 flagsIn, UInt32 *flagsOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __QUICKTIMEVR__ */
