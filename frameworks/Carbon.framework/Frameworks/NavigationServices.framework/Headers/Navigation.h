/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/NavigationServices/Navigation*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __NAVIGATION__
#define __NAVIGATION__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<AE/AE.h>)
#include <AE/AE.h>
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

typedef struct __navcontext __navcontext;
typedef struct NavReplyRecord NavReplyRecord;
typedef struct NavDialogOptions NavDialogOptions;
typedef struct NavMenuItemSpec NavMenuItemSpec;
typedef struct NavFileOrFolderInfo NavFileOrFolderInfo;
typedef union NavEventDataInfo NavEventDataInfo;
typedef struct NavEventData NavEventData;
typedef struct NavCBRec NavCBRec;
typedef struct NavTypeList NavTypeList;

typedef UInt32 NavActionState;

typedef SInt32 NavCustomControlMessage;

typedef UInt32 NavDialogOptionFlags;

typedef UInt32 NavAskDiscardChangesResult;

typedef UInt32 NavEventCallbackMessage;

enum {
    kNavCBEvent = 0,
    kNavCBCustomize,
    kNavCBStart,
    kNavCBTerminate,
    kNavCBAdjustRect,
    kNavCBNewLocation,
    kNavCBShowDesktop,
    kNavCBSelectEntry,
    kNavCBPopupMenuSelect,
    kNavCBAccept,
    kNavCBCancel,
    kNavCBAdjustPreview,
};
#define kNavCBOpenSelection 0x80000000U

typedef UInt16 NavSortKeyField;

typedef UInt16 NavPopupMenuItem;

typedef UInt32 NavFilterModes;

typedef UInt32 NavAskSaveChangesResult;

typedef UInt32 NavAskSaveChangesAction;

typedef UInt16 NavSortOrder;

typedef UInt32 NavTranslationOptions;

typedef __navcontext *NavContext;

enum {
    kNavReplyRecordVersion = 0,
};

struct NavReplyRecord {
    UInt16 version;
    Boolean validRecord;
    Boolean replacing;
    Boolean isStationery;
    Boolean translationNeeded;
    AEDescList selection;
    ScriptCode keyScript;
    Handle fileTranslation;
};

enum {
    kNavDialogOptionsVersion = 0,
};

struct NavDialogOptions {
    UInt16 version;
    NavDialogOptionFlags dialogOptionFlags;
    Point location;
    Str255 clientName;
    Str255 windowTitle;
    Str255 actionButtonLabel;
    Str255 cancelButtonLabel;
    Str255 savedFileName;
    Str255 message;
    UInt32 preferenceKey;
    Handle popupExtension;
};

enum {
    kNavMenuItemSpecVersion = 0,
};

struct NavMenuItemSpec {
    UInt16 version;
    OSType menuCreator;
    OSType menuType;
    Str255 menuItemName;
};

struct NavFileOrFolderInfo {
    UInt16 version;
    Boolean isFolder;
    Boolean visible;
    UInt32 creationDate;
    UInt32 modificationDate;
    union {
        struct {
            Boolean locked;
            Boolean resourceOpen;
            Boolean dataOpen;
            Boolean reserved1;
            UInt32 dataSize;
            UInt32 resourceSize;
            FInfo finderInfo;
            FXInfo finderXInfo;
        } fileInfo;
        struct {
            Boolean shareable;
            Boolean sharePoint;
            Boolean mounted;
            Boolean readable;
            Boolean writeable;
            Boolean reserved2;
            UInt32 numberOfFiles;
            DInfo finderDInfo;
            DXInfo finderDXInfo;
            OSType folderType;
            OSType folderCreator;
            char reserved3[206];
        } folderInfo;
    } fileAndFolder;
};

union NavEventDataInfo {
    EventRecord *event;
    void *param;
};

struct NavEventData {
    NavEventDataInfo eventDataParms;
    SInt16 itemHit;
};

struct NavCBRec {
    UInt16 version;
    NavContext context;
    WindowPtr window;
    Rect customRect;
    Rect previewRect;
    NavEventData eventData;
};

typedef NavCBRec *NavCBRecPtr;

struct NavTypeList {
    OSType componentSignature;
    SInt16 reserved;
    SInt16 osTypeCount;
    OSType osType[1];
};

typedef NavTypeList **NavTypeListHandle;

typedef void (*NavEventProcPtr)(NavEventCallbackMessage callBackSelector, NavCBRecPtr callbackParms, void *callBackUD);
typedef NavEventProcPtr NavEventUPP;
extern NavEventUPP NewNavEventUPP(NavEventProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeNavEventUPP(NavEventUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeNavEventUPP(NavEventCallbackMessage callBackSelector, NavCBRecPtr callbackParms, void *callBackUD, NavEventUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*NavPreviewProcPtr)(NavCBRecPtr callbackParms, void *callBackUD);
typedef NavPreviewProcPtr NavPreviewUPP;
extern NavPreviewUPP NewNavPreviewUPP(NavPreviewProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeNavPreviewUPP(NavPreviewUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeNavPreviewUPP(NavCBRecPtr callbackParms, void *callBackUD, NavPreviewUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*NavObjectFilterProcPtr)(AEDesc *theItem, void *info, void *callBackUD, NavFilterModes filterMode);
typedef NavObjectFilterProcPtr NavObjectFilterUPP;
extern NavObjectFilterUPP NewNavObjectFilterUPP(NavObjectFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeNavObjectFilterUPP(NavObjectFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeNavObjectFilterUPP(AEDesc *theItem, void *info, void *callBackUD, NavFilterModes filterMode, NavObjectFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 NavLibraryVersion(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NavDisposeReply(NavReplyRecord *reply) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NavGetFile(AEDesc *defaultLocation, NavReplyRecord *reply, NavDialogOptions *dialogOptions, NavEventUPP eventProc, NavPreviewUPP previewProc, NavObjectFilterUPP filterProc, NavTypeListHandle typeList, void *callBackUD) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NavChooseFile(AEDesc *defaultLocation, NavReplyRecord *reply, NavDialogOptions *dialogOptions, NavEventUPP eventProc, NavPreviewUPP previewProc, NavObjectFilterUPP filterProc, NavTypeListHandle typeList, void *callBackUD) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NavTranslateFile(NavReplyRecord *translateInfo, NavTranslationOptions howToTranslate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NavChooseVolume(AEDesc *defaultLocation, NavReplyRecord *reply, NavDialogOptions *dialogOptions, NavEventUPP eventProc, NavObjectFilterUPP filterProc, void *callBackUD) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NavChooseFolder(AEDesc *defaultLocation, NavReplyRecord *reply, NavDialogOptions *dialogOptions, NavEventUPP eventProc, NavObjectFilterUPP filterProc, void *callBackUD) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NavChooseObject(AEDesc *defaultLocation, NavReplyRecord *reply, NavDialogOptions *dialogOptions, NavEventUPP eventProc, NavObjectFilterUPP filterProc, void *callBackUD) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NavNewFolder(AEDesc *defaultLocation, NavReplyRecord *reply, NavDialogOptions *dialogOptions, NavEventUPP eventProc, void *callBackUD) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NavPutFile(AEDesc *defaultLocation, NavReplyRecord *reply, NavDialogOptions *dialogOptions, NavEventUPP eventProc, OSType fileType, OSType fileCreator, void *callBackUD) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NavAskSaveChanges(NavDialogOptions *dialogOptions, NavAskSaveChangesAction action, NavAskSaveChangesResult *reply, NavEventUPP eventProc, void *callBackUD) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NavCustomAskSaveChanges(NavDialogOptions *dialogOptions, NavAskSaveChangesResult *reply, NavEventUPP eventProc, void *callBackUD) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NavAskDiscardChanges(NavDialogOptions *dialogOptions, NavAskDiscardChangesResult *reply, NavEventUPP eventProc, void *callBackUD) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NavCompleteSave(NavReplyRecord *translateInfo, NavTranslationOptions howToTranslate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NavCreatePreview(AEDesc *theObject, OSType previewDataType, const void *previewData, Size previewDataSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NavCustomControl(NavContext context, NavCustomControlMessage selector, void *parms) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __NAVIGATION__ */
