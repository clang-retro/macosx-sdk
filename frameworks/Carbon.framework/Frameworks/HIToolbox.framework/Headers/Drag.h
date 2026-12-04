/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/Drag*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __DRAG__
#define __DRAG__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<AE/AE.h>)
#include <AE/AE.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#if !defined(__has_include) || __has_include(<HIServices/HIServices.h>)
#include <HIServices/HIServices.h>
#elif __has_include(<HIToolbox/HIServices.h>)
#include <HIToolbox/HIServices.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <HIToolbox/Events.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct HFSFlavor HFSFlavor;
typedef struct PromiseHFSFlavor PromiseHFSFlavor;

typedef UInt32 DragActions;

enum {
    kDragActionNothing = 0,
    kDragActionCopy = 1,
    kDragActionAlias = 1 << 1,
    kDragActionGeneric = 1 << 2,
    kDragActionPrivate = 1 << 3,
    kDragActionMove = 1 << 4,
    kDragActionDelete = 1 << 5,
};

#define kDragActionAll ((DragActions)0xFFFFFFFF)

typedef struct OpaqueDragRef *DragRef;

extern OSStatus NewDragWithPasteboard(PasteboardRef inPasteboard, DragRef *outDrag) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus GetDragPasteboard(DragRef inDrag, PasteboardRef *outPasteboard) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

typedef UInt32 DragImageFlags;

extern OSStatus SetDragImageWithCGImage(DragRef inDrag, CGImageRef inCGImage, const HIPoint *inImageOffset, DragImageFlags inImageFlags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus GetDragAllowableActions(DragRef theDrag, DragActions *outActions) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus SetDragAllowableActions(DragRef theDrag, DragActions inActions, Boolean isLocal) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus GetDragDropAction(DragRef theDrag, DragActions *outAction) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus SetDragDropAction(DragRef theDrag, DragActions inAction) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

typedef OSType StandardDropLocation;

enum {
    kDragStandardDropLocationTrash = 'trsh',
    kDragStandardDropLocationUnknown = 'unkn',
};

extern OSStatus SetStandardDropLocation(DragRef theDrag, StandardDropLocation location) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus GetStandardDropLocation(DragRef theDrag, StandardDropLocation *outDropLocation) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1010
extern OSErr SetDragImageWithAlpha(DragRef theDrag, PixMapHandle imagePix, PixMapHandle maskPix, Point imageOffsetPt, DragImageFlags theImageFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1010
extern OSErr GetDragRegion(DragRef ref, RgnHandle region, Point *offset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1010
extern OSErr SetDragRegion(DragRef ref, RgnHandle region, const Point *offset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

typedef UInt32 DragItemRef;

typedef OSType FlavorType;

typedef UInt32 DragAttributes;

typedef UInt32 DragBehaviors;

typedef UInt32 FlavorFlags;

typedef SInt16 DragTrackingMessage;

typedef SInt16 DragRegionMessage;

typedef SInt16 ZoomAcceleration;

typedef DragRef DragReference;

typedef DragItemRef ItemReference;

enum {
    kDragHasLeftSenderWindow = 1,
    kDragInsideSenderApplication = 2,
    kDragInsideSenderWindow = 4,
};

enum {
    kDragBehaviorNone = 0,
    kDragBehaviorZoomBackAnimation = 1,
};

enum {
    kDragRegionAndImage = 16,
};

enum {
    kDragStandardTranslucency = 0,
    kDragDarkTranslucency = 1,
    kDragDarkerTranslucency = 2,
    kDragOpaqueTranslucency = 3,
};

enum {
    flavorSenderOnly = 1,
    flavorSenderTranslated = 2,
    flavorNotSaved = 4,
    flavorSystemTranslated = 256,
};

enum {
    flavorTypeHFS = 'hfs ',
    flavorTypePromiseHFS = 'phfs',
    flavorTypeDirectory = 'diry',
};

enum {
    kFlavorTypeClippingName = 'clnm',
    kFlavorTypeClippingFilename = 'clfn',
    kFlavorTypeDragToTrashOnly = 'fdtt',
    kFlavorTypeFinderNoTrackingBehavior = 'fntb',
};

enum {
    kDragTrackingEnterHandler = 1,
    kDragTrackingEnterWindow = 2,
    kDragTrackingInWindow = 3,
    kDragTrackingLeaveWindow = 4,
    kDragTrackingLeaveHandler = 5,
};

enum {
    kDragRegionBegin = 1,
    kDragRegionDraw = 2,
    kDragRegionHide = 3,
    kDragRegionIdle = 4,
    kDragRegionEnd = 5,
};

enum {
    kZoomNoAcceleration = 0,
    kZoomAccelerate = 1,
    kZoomDecelerate = 2,
};

struct HFSFlavor {
    OSType fileType;
    OSType fileCreator;
    UInt16 fdFlags;
    FSSpec fileSpec;
};

struct PromiseHFSFlavor {
    OSType fileType;
    OSType fileCreator;
    UInt16 fdFlags;
    FlavorType promisedFlavor;
};

typedef OSErr (*DragTrackingHandlerProcPtr)(DragTrackingMessage message, WindowRef theWindow, void *handlerRefCon, DragRef theDrag);
typedef DragTrackingHandlerProcPtr DragTrackingHandlerUPP;
extern DragTrackingHandlerUPP NewDragTrackingHandlerUPP(DragTrackingHandlerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDragTrackingHandlerUPP(DragTrackingHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeDragTrackingHandlerUPP(DragTrackingMessage message, WindowRef theWindow, void *handlerRefCon, DragRef theDrag, DragTrackingHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*DragReceiveHandlerProcPtr)(WindowRef theWindow, void *handlerRefCon, DragRef theDrag);
typedef DragReceiveHandlerProcPtr DragReceiveHandlerUPP;
extern DragReceiveHandlerUPP NewDragReceiveHandlerUPP(DragReceiveHandlerProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDragReceiveHandlerUPP(DragReceiveHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeDragReceiveHandlerUPP(WindowRef theWindow, void *handlerRefCon, DragRef theDrag, DragReceiveHandlerUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*DragSendDataProcPtr)(FlavorType theType, void *dragSendRefCon, DragItemRef theItemRef, DragRef theDrag);
typedef DragSendDataProcPtr DragSendDataUPP;
extern DragSendDataUPP NewDragSendDataUPP(DragSendDataProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDragSendDataUPP(DragSendDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeDragSendDataUPP(FlavorType theType, void *dragSendRefCon, DragItemRef theItemRef, DragRef theDrag, DragSendDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*DragInputProcPtr)(Point *mouse, SInt16 *modifiers, void *dragInputRefCon, DragRef theDrag);
typedef DragInputProcPtr DragInputUPP;
extern DragInputUPP NewDragInputUPP(DragInputProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDragInputUPP(DragInputUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeDragInputUPP(Point *mouse, SInt16 *modifiers, void *dragInputRefCon, DragRef theDrag, DragInputUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*DragDrawingProcPtr)(DragRegionMessage message, RgnHandle showRegion, Point showOrigin, RgnHandle hideRegion, Point hideOrigin, void *dragDrawingRefCon, DragRef theDrag);
typedef DragDrawingProcPtr DragDrawingUPP;
extern DragDrawingUPP NewDragDrawingUPP(DragDrawingProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDragDrawingUPP(DragDrawingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeDragDrawingUPP(DragRegionMessage message, RgnHandle showRegion, Point showOrigin, RgnHandle hideRegion, Point hideOrigin, void *dragDrawingRefCon, DragRef theDrag, DragDrawingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr InstallTrackingHandler(DragTrackingHandlerUPP trackingHandler, WindowRef theWindow, void *handlerRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr InstallReceiveHandler(DragReceiveHandlerUPP receiveHandler, WindowRef theWindow, void *handlerRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RemoveTrackingHandler(DragTrackingHandlerUPP trackingHandler, WindowRef theWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RemoveReceiveHandler(DragReceiveHandlerUPP receiveHandler, WindowRef theWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewDrag(DragRef *theDrag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DisposeDrag(DragRef theDrag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddDragItemFlavor(DragRef theDrag, DragItemRef theItemRef, FlavorType theType, const void *dataPtr, Size dataSize, FlavorFlags theFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDragItemFlavorData(DragRef theDrag, DragItemRef theItemRef, FlavorType theType, const void *dataPtr, Size dataSize, UInt32 dataOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDragSendProc(DragRef theDrag, DragSendDataUPP sendProc, void *dragSendRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDragInputProc(DragRef theDrag, DragInputUPP inputProc, void *dragInputRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDragDrawingProc(DragRef theDrag, DragDrawingUPP drawingProc, void *dragDrawingRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr TrackDrag(DragRef theDrag, const EventRecord *theEvent, RgnHandle theRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CountDragItems(DragRef theDrag, UInt16 *numItems) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDragItemReferenceNumber(DragRef theDrag, UInt16 index, DragItemRef *theItemRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CountDragItemFlavors(DragRef theDrag, DragItemRef theItemRef, UInt16 *numFlavors) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetFlavorType(DragRef theDrag, DragItemRef theItemRef, UInt16 index, FlavorType *theType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetFlavorFlags(DragRef theDrag, DragItemRef theItemRef, FlavorType theType, FlavorFlags *theFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetFlavorDataSize(DragRef theDrag, DragItemRef theItemRef, FlavorType theType, Size *dataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetFlavorData(DragRef theDrag, DragItemRef theItemRef, FlavorType theType, void *dataPtr, Size *dataSize, UInt32 dataOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDragItemBounds(DragRef theDrag, DragItemRef theItemRef, Rect *itemBounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDragItemBounds(DragRef theDrag, DragItemRef theItemRef, const Rect *itemBounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDropLocation(DragRef theDrag, AEDesc *dropLocation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDropLocation(DragRef theDrag, const AEDesc *dropLocation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDragAttributes(DragRef theDrag, DragAttributes *flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDragMouse(DragRef theDrag, Point *mouse, Point *globalPinnedMouse) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDragMouse(DragRef theDrag, Point globalPinnedMouse) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDragOrigin(DragRef theDrag, Point *globalInitialMouse) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDragModifiers(DragRef theDrag, SInt16 *modifiers, SInt16 *mouseDownModifiers, SInt16 *mouseUpModifiers) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ShowDragHilite(DragRef theDrag, RgnHandle hiliteFrame, Boolean inside) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HideDragHilite(DragRef theDrag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DragPreScroll(DragRef theDrag, SInt16 dH, SInt16 dV) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DragPostScroll(DragRef theDrag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UpdateDragHilite(DragRef theDrag, RgnHandle updateRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean WaitMouseMoved(Point initialMouse) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ZoomRects(const Rect *fromRect, const Rect *toRect, SInt16 zoomSteps, ZoomAcceleration acceleration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ZoomRegion(RgnHandle region, Point zoomDistance, SInt16 zoomSteps, ZoomAcceleration acceleration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDragHiliteColor(WindowRef window, RGBColor *color) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDragImage(DragRef theDrag, PixMapHandle imagePixMap, RgnHandle imageRgn, Point imageOffsetPt, DragImageFlags theImageFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ChangeDragBehaviors(DragRef theDrag, DragBehaviors inBehaviorsToSet, DragBehaviors inBehaviorsToClear) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __DRAG__ */
