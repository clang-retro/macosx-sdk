/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HTMLRendering/HTMLRendering*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __HTMLRENDERING__
#define __HTMLRENDERING__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/Controls.h>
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


typedef struct OpaqueHRReference *HRReference;

enum {
    kHRRendererHTML32Type = 'ht32',
};

typedef SInt16 HRScrollbarState;

enum {
    eHRScrollbarOn = 0,
    eHRScrollbarOff = 1,
    eHRScrollbarAuto = 2,
};

typedef UInt16 URLSourceType;

enum {
    kHRLookingForHTMLSource = 1,
    kHRLookingForImage = 2,
    kHRLookingForEmbedded = 3,
    kHRLookingForImageMap = 4,
    kHRLookingForFrame = 5,
};

extern OSStatus HRGetHTMLRenderingLibVersion(NumVersion *returnVers) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRNewReference(HRReference *hrRef, OSType rendererType, GrafPtr grafPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRNewReferenceInWindow(HRReference *hrRef, OSType rendererType, WindowRef inWindowRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRDisposeReference(HRReference hrRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 HRFreeMemory(Size inBytesNeeded) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HRScreenConfigurationChanged(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean HRIsHREvent(const EventRecord *eventRecord) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRSetGrafPtr(HRReference hrRef, GrafPtr grafPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRSetWindowRef(HRReference hrRef, WindowRef windowRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRSetEmbeddingControl(HRReference hrRef, ControlRef controlRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRActivate(HRReference hrRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRDeactivate(HRReference hrRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRDraw(HRReference hrRef, RgnHandle updateRgnH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRDrawInPort(HRReference hrRef, RgnHandle updateRgnH, CGrafPtr grafPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRSetRenderingRect(HRReference hrRef, const Rect *renderingRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGetRenderedImageSize(HRReference hrRef, Point *renderingSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGetRenderedImageSize32(HRReference hrRef, UInt32 *height, UInt32 *width) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRScrollToLocation(HRReference hrRef, Point *location) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRScrollToImageLocation32(HRReference hrRef, SInt32 h, SInt32 v) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRForceQuickdraw(HRReference hrRef, Boolean forceQuickdraw) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRSetScrollbarState(HRReference hrRef, HRScrollbarState hScrollbarState, HRScrollbarState vScrollbarState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRSetDrawBorder(HRReference hrRef, Boolean drawBorder) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRSetGrowboxCutout(HRReference hrRef, Boolean allowCutout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGoToFile(HRReference hrRef, const FSSpec *fsspec, Boolean addToHistory, Boolean forceRefresh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGoToURL(HRReference hrRef, const char *url, Boolean addToHistory, Boolean forceRefresh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGoToAnchor(HRReference hrRef, const char *anchorName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGoToPtr(HRReference hrRef, char *buffer, UInt32 bufferSize, Boolean addToHistory, Boolean forceRefresh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGoToFSRef(HRReference hrRef, const FSRef *fref, Boolean addToHistory, Boolean forceRefresh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGoToCFURL(HRReference hrRef, CFURLRef url, Boolean addToHistory, Boolean forceRefresh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGoToAnchorCFString(HRReference hrRef, CFStringRef anchorName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGoToData(HRReference hrRef, CFDataRef data, Boolean addToHistory, Boolean forceRefresh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGetRootURL(HRReference hrRef, Handle rootURLH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGetBaseURL(HRReference hrRef, Handle baseURLH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGetHTMLURL(HRReference hrRef, Handle HTMLURLH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGetTitle(HRReference hrRef, StringPtr title) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGetHTMLFile(HRReference hrRef, FSSpec *fsspec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGetRootURLAsCFString(HRReference hrRef, CFStringRef *rootString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGetBaseURLAsCFString(HRReference hrRef, CFStringRef *baseString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGetHTMLURLAsCFURL(HRReference hrRef, CFURLRef *theURL) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGetTitleAsCFString(HRReference hrRef, CFStringRef *title) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRGetHTMLFileAsFSRef(HRReference hrRef, FSRef *fref) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRUtilCreateFullURL(const char *rootURL, const char *linkURL, Handle fullURLH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRUtilGetFSSpecFromURL(const char *rootURL, const char *linkURL, FSSpec *destSpec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRUtilGetURLFromFSSpec(const FSSpec *fsspec, Handle urlHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRUtilCreateFullCFURL(CFStringRef rootString, CFStringRef linkString, CFURLRef *url) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRUtilGetFSRefFromURL(CFStringRef rootString, CFStringRef linkString, FSRef *destRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HRUtilGetURLFromFSRef(const FSRef *fileRef, CFURLRef *url) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*HRWasURLVisitedProcPtr)(const char *url, void *refCon);
typedef HRWasURLVisitedProcPtr HRWasURLVisitedUPP;
extern HRWasURLVisitedUPP NewHRWasURLVisitedUPP(HRWasURLVisitedProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeHRWasURLVisitedUPP(HRWasURLVisitedUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeHRWasURLVisitedUPP(const char *url, void *refCon, HRWasURLVisitedUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HRRegisterWasURLVisitedUPP(HRWasURLVisitedUPP inWasURLVisitedUPP, HRReference hrRef, void *inRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HRUnregisterWasURLVisitedUPP(HRReference hrRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*HRWasCFURLVisitedProcPtr)(CFURLRef url, void *refCon);
typedef HRWasCFURLVisitedProcPtr HRWasCFURLVisitedUPP;
extern HRWasCFURLVisitedUPP NewHRWasCFURLVisitedUPP(HRWasCFURLVisitedProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeHRWasCFURLVisitedUPP(HRWasCFURLVisitedUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeHRWasCFURLVisitedUPP(CFURLRef url, void *refCon, HRWasCFURLVisitedUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HRRegisterWasCFURLVisitedUPP(HRWasCFURLVisitedUPP inWasCFURLVisitedUPP, HRReference hrRef, void *inRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HRUnregisterWasCFURLVisitedUPP(HRReference hrRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*HRNewURLProcPtr)(const char *url, const char *targetFrame, Boolean addToHistory, void *refCon);
typedef HRNewURLProcPtr HRNewURLUPP;
extern HRNewURLUPP NewHRNewURLUPP(HRNewURLProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeHRNewURLUPP(HRNewURLUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeHRNewURLUPP(const char *url, const char *targetFrame, Boolean addToHistory, void *refCon, HRNewURLUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HRRegisterNewURLUPP(HRNewURLUPP inNewURLUPP, HRReference hrRef, void *inRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HRUnregisterNewURLUPP(HRReference hrRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*HRNewCFURLProcPtr)(CFURLRef url, CFStringRef targetString, Boolean addToHistory, void *refCon);
typedef HRNewCFURLProcPtr HRNewCFURLUPP;
extern HRNewCFURLUPP NewHRNewCFURLUPP(HRNewCFURLProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeHRNewCFURLUPP(HRNewCFURLUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeHRNewCFURLUPP(CFURLRef url, CFStringRef targetString, Boolean addToHistory, void *refCon, HRNewCFURLUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HRRegisterNewCFURLUPP(HRNewCFURLUPP inURLUPP, HRReference hrRef, void *inRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HRUnregisterNewCFURLUPP(HRReference hrRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*HRURLToFSSpecProcPtr)(const char *rootURL, const char *linkURL, FSSpec *fsspec, URLSourceType urlSourceType, void *refCon);
typedef HRURLToFSSpecProcPtr HRURLToFSSpecUPP;
extern HRURLToFSSpecUPP NewHRURLToFSSpecUPP(HRURLToFSSpecProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeHRURLToFSSpecUPP(HRURLToFSSpecUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeHRURLToFSSpecUPP(const char *rootURL, const char *linkURL, FSSpec *fsspec, URLSourceType urlSourceType, void *refCon, HRURLToFSSpecUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HRRegisterURLToFSSpecUPP(HRURLToFSSpecUPP inURLToFSSpecUPP, HRReference hrRef, void *inRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HRUnregisterURLToFSSpecUPP(HRReference hrRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSStatus (*HRURLToFSRefProcPtr)(CFStringRef rootString, CFStringRef linkString, FSRef *fref, URLSourceType urlSourceType, void *refCon);
typedef HRURLToFSRefProcPtr HRURLToFSRefUPP;
extern HRURLToFSRefUPP NewHRURLToFSRefUPP(HRURLToFSRefProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeHRURLToFSRefUPP(HRURLToFSRefUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeHRURLToFSRefUPP(CFStringRef rootString, CFStringRef linkString, FSRef *fref, URLSourceType urlSourceType, void *refCon, HRURLToFSRefUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HRRegisterURLToFSRefUPP(HRURLToFSRefUPP inURLToFSRefUPP, HRReference hrRef, void *inRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HRUnregisterURLToFSRefUPP(HRReference hrRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __HTMLRENDERING__ */
