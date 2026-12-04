/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/Dialogs*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __DIALOGS__
#define __DIALOGS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/Controls.h>
#include <HIToolbox/Events.h>
#include <HIToolbox/TextEdit.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct AlertStdCFStringAlertParamRec AlertStdCFStringAlertParamRec;
typedef struct DialogTemplate DialogTemplate;
typedef struct AlertTemplate AlertTemplate;
typedef struct AlertStdAlertParamRec AlertStdAlertParamRec;

typedef SInt16 DialogItemIndexZeroBased;

struct AlertStdCFStringAlertParamRec {
    UInt32 version;
    Boolean movable;
    Boolean helpButton;
    CFStringRef defaultText;
    CFStringRef cancelText;
    CFStringRef otherText;
    SInt16 defaultButton;
    SInt16 cancelButton;
    UInt16 position;
    OptionBits flags;
};

typedef AlertStdCFStringAlertParamRec *AlertStdCFStringAlertParamPtr;

enum {
    kStdCFStringAlertVersionOne = 1,
    kStdCFStringAlertVersionTwo = 2,
};

enum {
    kStdAlertDoNotDisposeSheet = 1 << 0,
    kStdAlertDoNotAnimateOnDefault = 1 << 1,
    kStdAlertDoNotAnimateOnCancel = 1 << 2,
    kStdAlertDoNotAnimateOnOther = 1 << 3,
};

extern OSStatus GetStandardAlertDefaultParams(AlertStdCFStringAlertParamPtr param, UInt32 version) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt16 AlertType;

extern OSStatus CreateStandardAlert(AlertType alertType, CFStringRef error, CFStringRef explanation, const AlertStdCFStringAlertParamRec *param, DialogRef *outAlert) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt16 DialogItemIndex;

typedef Boolean (*ModalFilterProcPtr)(DialogPtr theDialog, EventRecord *theEvent, SInt16 *itemHit);
typedef ModalFilterProcPtr ModalFilterUPP;
extern ModalFilterUPP NewModalFilterUPP(ModalFilterProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeModalFilterUPP(ModalFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeModalFilterUPP(DialogPtr theDialog, EventRecord *theEvent, SInt16 *itemHit, ModalFilterUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RunStandardAlert(DialogRef inAlert, ModalFilterUPP filterProc, DialogItemIndex *outItemHit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt16 DialogItemType;

extern OSStatus InsertDialogItem(DialogRef theDialog, DialogItemIndex afterItem, DialogItemType itemType, Handle itemHandle, const Rect *box) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RemoveDialogItems(DialogRef theDialog, DialogItemIndex itemNo, DialogItemIndex amountToRemove, Boolean disposeItemData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetDialogDefaultItem(DialogRef dialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetDialogCancelItem(DialogRef dialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetDialogKeyboardFocusItem(DialogRef dialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern TEHandle GetDialogTextEditHandle(DialogRef dialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPortDialogPort(DialogRef dialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CGrafPtr GetDialogPort(DialogRef dialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern WindowRef GetDialogWindow(DialogRef dialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DialogRef GetDialogFromWindow(WindowRef window) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetParamText(StringPtr param0, StringPtr param1, StringPtr param2, StringPtr param3) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DialogRef NewFeaturesDialog(void *inStorage, const Rect *inBoundsRect, ConstStr255Param inTitle, Boolean inIsVisible, SInt16 inProcID, WindowRef inBehind, Boolean inGoAwayFlag, SInt32 inRefCon, Handle inItemListHandle, UInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    ctrlItem = 4,
    btnCtrl = 0,
    chkCtrl = 1,
    radCtrl = 2,
    resCtrl = 3,
    statText = 8,
    editText = 16,
    iconItem = 32,
    picItem = 64,
    userItem = 0,
    itemDisable = 128,
};

enum {
    OK = 1,
    Cancel = 2,
};

enum {
    stopIcon = 0,
    noteIcon = 1,
    cautionIcon = 2,
};

struct DialogTemplate {
    Rect boundsRect;
    SInt16 procID;
    Boolean visible;
    Boolean filler1;
    Boolean goAwayFlag;
    Boolean filler2;
    SInt32 refCon;
    SInt16 itemsID;
    Str255 title;
};

typedef DialogTemplate *DialogTPtr;

typedef DialogTPtr *DialogTHndl;

typedef SInt16 StageList;

struct AlertTemplate {
    Rect boundsRect;
    SInt16 itemsID;
    StageList stages;
};

typedef AlertTemplate *AlertTPtr;

typedef AlertTPtr *AlertTHndl;

enum {
    overlayDITL = 0,
    appendDITLRight = 1,
    appendDITLBottom = 2,
};

typedef SInt16 DITLMethod;

enum {
    TEdoFont = 1,
    TEdoFace = 2,
    TEdoSize = 4,
    TEdoColor = 8,
    TEdoAll = 15,
};

enum {
    TEaddSize = 16,
};

enum {
    doBColor = 8192,
    doMode = 16384,
    doFontName = 32768,
};

typedef void (*SoundProcPtr)(SInt16 soundNumber);
typedef SoundProcPtr SoundUPP;

typedef Boolean (*ModalFilterYDProcPtr)(DialogPtr theDialog, EventRecord *theEvent, SInt16 *itemHit, void *yourDataPtr);
typedef ModalFilterYDProcPtr ModalFilterYDUPP;
extern ModalFilterYDUPP NewModalFilterYDUPP(ModalFilterYDProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeModalFilterYDUPP(ModalFilterYDUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeModalFilterYDUPP(DialogPtr theDialog, EventRecord *theEvent, SInt16 *itemHit, void *yourDataPtr, ModalFilterYDUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*UserItemProcPtr)(DialogPtr theDialog, SInt16 itemNo);
typedef UserItemProcPtr UserItemUPP;
extern UserItemUPP NewUserItemUPP(UserItemProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeUserItemUPP(UserItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeUserItemUPP(DialogPtr theDialog, SInt16 itemNo, UserItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 Alert(SInt16 id, ModalFilterUPP fp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 StopAlert(SInt16 id, ModalFilterUPP fp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 NoteAlert(SInt16 id, ModalFilterUPP fp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 CautionAlert(SInt16 id, ModalFilterUPP fp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DialogPtr NewDialog(void *dst, const Rect *r, ConstStringPtr tit, Boolean vis, SInt16 procid, WindowPtr behind, Boolean gaflag, SInt32 rc, Handle items) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DialogPtr GetNewDialog(SInt16 id, void *dst, WindowPtr behind) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeDialog(DialogPtr dp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ModalDialog(ModalFilterUPP fp, SInt16 *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsDialogEvent(EventRecord *evt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DrawDialog(DialogPtr dp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 FindDialogItem(DialogPtr dp, Point pt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void UpdateDialog(DialogPtr dp, RgnHandle rgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean DialogSelect(EventRecord *evt, DialogPtr *dpp, SInt16 *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DialogCut(DialogPtr dp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DialogCopy(DialogPtr dp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DialogPaste(DialogPtr dp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DialogDelete(DialogPtr dp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetDialogFont(SInt16 i) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ParamText(ConstStringPtr p0, ConstStringPtr p1, ConstStringPtr p2, ConstStringPtr p3) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetDialogItem(DialogPtr dp, SInt16 itemno, SInt16 *itype, Handle *item, Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetDialogItem(DialogPtr dp, SInt16 itemno, SInt16 itype, Handle item, const Rect *r) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetDialogItemText(Handle item, StringPtr text) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetDialogItemText(Handle item, ConstStringPtr text) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SelectDialogItemText(DialogPtr dp, SInt16 itemno, SInt16 start, SInt16 stop) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetAlertStage(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ResetAlertStage(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HideDialogItem(DialogPtr dp, SInt16 item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ShowDialogItem(DialogPtr dp, SInt16 item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DialogPtr NewColorDialog(void*, const Rect*, ConstStringPtr, Boolean, SInt16, WindowPtr, Boolean, SInt32, Handle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetStdFilterProc(ProcPtr *proc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDialogDefaultItem(DialogPtr dialog, SInt16 new_item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDialogCancelItem(DialogPtr dialog, SInt16 new_item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDialogTracksCursor(DialogPtr dialog, Boolean tracks) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AppendDITL(DialogPtr, Handle, DITLMethod) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ShortenDITL(DialogPtr, SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 CountDITL(DialogPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean StdFilterProc(DialogPtr theDialog, EventRecord *event, DialogItemIndex *itemHit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kAlertStopAlert = 0,
    kAlertNoteAlert = 1,
    kAlertCautionAlert = 2,
    kAlertPlainAlert = 3,
    kAlertDefaultOKText = -1,
    kAlertDefaultCancelText = -1,
    kAlertDefaultOtherText = -1,
    kAlertStdAlertOKButton = 1,
    kAlertStdAlertCancelButton = 2,
    kAlertStdAlertOtherButton = 3,
    kAlertStdAlertHelpButton = 4,
    kDialogFlagsUseThemeBackground = 1,
    kDialogFlagsUseControlHierarchy = 2,
    kDialogFlagsHandleMovableModal = 4,
    kDialogFlagsUseThemeControls = 8,
    kAlertFlagsUseThemeBackground = 1,
    kAlertFlagsUseControlHierarchy = 2,
    kAlertFlagsAlertIsMovable = 4,
    kAlertFlagsUseThemeControls = 8,
    gestaltDialogMgrAttr = 'dlog',
    gestaltDialogMgrPresent = 1,
    gestaltDialogMgrPresentBit = 0,
};

struct AlertStdAlertParamRec {
    Boolean movable;
    Boolean helpButton;
    ModalFilterUPP filterProc;
    StringPtr defaultText;
    StringPtr cancelText;
    StringPtr otherText;
    SInt16 defaultButton;
    SInt16 cancelButton;
    UInt16 position;
};

typedef AlertStdAlertParamRec *AlertStdAlertParamPtr;

extern OSErr AutoSizeDialog(DialogRef inDialog) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDialogItemAsControl(DialogRef inDialog, SInt16 inItemNo, ControlRef *outControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr MoveDialogItem(DialogRef inDialog, SInt16 inItemNo, SInt16 inHoriz, SInt16 inVert) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SizeDialogItem(DialogRef inDialog, SInt16 inItemNo, SInt16 inWidth, SInt16 inHeight) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr StandardAlert(AlertType inAlertType, StringPtr inError, StringPtr inExplanation, AlertStdAlertParamPtr inAlertParam, SInt16 *outItemHit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AppendDialogItemList(DialogRef dialog, SInt16 ditlID, DITLMethod method) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDialogTimeout(DialogRef inDialog, SInt16 inButtonToPress, UInt32 inSecondsToWait) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDialogTimeout(DialogRef inDialog, SInt16 *outButtonToPress, UInt32 *outSecondsToWait, UInt32 *outSecondsRemaining) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetModalDialogEventMask(DialogRef inDialog, EventMask inMask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetModalDialogEventMask(DialogRef inDialog, EventMask *outMask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __DIALOGS__ */
