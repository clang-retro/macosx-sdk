/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/TextServices*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __TEXTSERVICES__
#define __TEXTSERVICES__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<AE/AE.h>)
#include <AE/AE.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <HIToolbox/AEInteraction.h>
#include <HIToolbox/CarbonEventsCore.h>
#include <HIToolbox/Menus.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct ScriptLanguageRecord ScriptLanguageRecord;
typedef struct ScriptLanguageSupport ScriptLanguageSupport;
typedef struct TextServiceInfo TextServiceInfo;
typedef struct TextServiceList TextServiceList;

typedef OSType TSMDocumentPropertyTag;

enum {
    kTSMDocumentPropertySupportGlyphInfo = 'dpgi',
    kTSMDocumentPropertyUnicodeInputWindow = 'dpub',
    kTSMDocumentRefconPropertyTag = 'refc',
    kTSMDocumentInputModePropertyTag = 'imim',
    kTSMDocumentWindowLevelPropertyTag = 'twlp',
    kTSMDocumentTextServicePropertyTag = 'tssp',
    kTSMDocumentUnicodePropertyTag = 'uprp',
    kTSMDocumentTSMTEPropertyTag = 'tmte',
    kTSMDocumentSupportDocumentAccessPropertyTag = 'dapy',
    kTSMDocumentUseFloatingWindowPropertyTag = 'uswm',
};

typedef OSType TextServiceClass;

enum {
    kKeyboardInputMethodClass = 'inpm',
    kInkInputMethodClass = 'ink ',
    kCharacterPaletteInputMethodClass = 'cplt',
};

typedef struct OpaqueTSMDocumentID *TSMDocumentID;

extern TSMDocumentID TSMGetActiveDocument(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TSMSetDocumentProperty(TSMDocumentID docID, TSMDocumentPropertyTag propertyTag, UInt32 propertySize, void *propertyData) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus TSMGetDocumentProperty(TSMDocumentID docID, TSMDocumentPropertyTag propertyTag, UInt32 bufferSize, UInt32 *actualSize, void *propertyBuffer) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus TSMRemoveDocumentProperty(TSMDocumentID docID, TSMDocumentPropertyTag propertyTag) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus TSMSetInlineInputRegion(TSMDocumentID inTSMDocument, WindowRef inWindow, RgnHandle inRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TSMProcessRawKeyEvent(EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetTextServiceProperty(ComponentInstance ts, OSType propertySelector, SInt32 *result) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetTextServiceProperty(ComponentInstance ts, OSType propertySelector, SInt32 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDefaultInputMethodOfClass(Component *aComp, ScriptLanguageRecord *slRecPtr, TextServiceClass tsClass) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr SetDefaultInputMethodOfClass(Component aComp, ScriptLanguageRecord *slRecPtr, TextServiceClass tsClass) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SelectTextService(Component aComp) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus DeselectTextService(Component aComp) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus EnableTextService(Component aComp, Boolean enableService) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern void KeyScript(short code) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SendTextInputEvent(EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TextServiceEventRef(ComponentInstance aTextServiceComponent, EventRef event) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CopyTextServiceInputModeList(ComponentInstance aComp, CFDictionaryRef *outInputModes) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean TSMCopyInputMethodEnabledInputModes(Component inputMethod, CFArrayRef *enabledInputModes) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TSMSelectInputMode(Component inputMethod, CFStringRef inputMode) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean IsTextServiceSelected(Component aComp) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void TSMInputModePaletteLoadButtons(CFArrayRef paletteButtonsArray) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void TSMInputModePaletteUpdateButtons(CFArrayRef paletteButtonsArray) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult InputModePaletteItemHit(ComponentInstance inInstance, UInt32 inItemID, UInt32 inItemState) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern ComponentResult GetInputModePaletteMenu(ComponentInstance inInstance, UInt32 inItemID, CFArrayRef *outMenuItemsArray) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef OSType InterfaceTypeList[1];

struct ScriptLanguageRecord {
    ScriptCode fScript;
    LangCode fLanguage;
};

struct ScriptLanguageSupport {
    SInt16 fScriptLanguageCount;
    ScriptLanguageRecord fScriptLanguageArray[1];
};

typedef ScriptLanguageSupport *ScriptLanguageSupportPtr;

typedef ScriptLanguageSupportPtr *ScriptLanguageSupportHandle;

struct TextServiceInfo {
    Component fComponent;
    Str255 fItemName;
};

typedef TextServiceInfo *TextServiceInfoPtr;

struct TextServiceList {
    SInt16 fTextServiceCount;
    TextServiceInfo fServices[1];
};

typedef TextServiceList *TextServiceListPtr;

typedef TextServiceListPtr *TextServiceListHandle;

enum {
    kTSMVersion = 336,
    kTextService = 'tsvc',
    kInputMethodService = 'inpm',
    kTSMTEInterfaceType = 'tmTE',
    kTextServiceDocumentInterfaceType = 'tdoc',
    kUnicodeDocument = 'udoc',
    kUnicodeTextService = 'utsv',
};

enum {
    bTakeActiveEvent = 15,
    bHandleAERecording = 16,
    bScriptMask = 32512,
    bLanguageMask = 255,
    bScriptLanguageMask = 32767,
};

enum {
    kUpdateActiveInputArea = 'updt',
    kPos2Offset = 'p2st',
    kOffset2Pos = 'st2p',
    kShowHideInputWindow = 'shiw',
    kGetSelectedText = 'gtxt',
    kTextServiceClass = 'tsvc',
    kCaretPosition = 1,
    kRawText = 2,
    kSelectedRawText = 3,
    kConvertedText = 4,
    kSelectedConvertedText = 5,
    kBlockFillText = 6,
    kOutlineText = 7,
    kSelectedText = 8,
};

extern OSErr NewTSMDocument(SInt16 numOfInterface, InterfaceTypeList supportedInterfaceTypes, TSMDocumentID *idocID, SInt32 refcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DeleteTSMDocument(TSMDocumentID idocID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ActivateTSMDocument(TSMDocumentID idocID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DeactivateTSMDocument(TSMDocumentID idocID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FixTSMDocument(TSMDocumentID idocID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetServiceList(SInt16 numOfInterface, OSType *supportedInterfaceTypes, TextServiceListHandle *serviceInfo, SInt32 *seedValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr OpenTextService(TSMDocumentID idocID, Component aComponent, ComponentInstance *aComponentInstance) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CloseTextService(TSMDocumentID idocID, ComponentInstance aComponentInstance) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SendAEFromTSMComponent(const AppleEvent *theAppleEvent, AppleEvent *reply, AESendMode sendMode, AESendPriority sendPriority, SInt32 timeOutInTicks, AEIdleUPP idleProc, AEFilterUPP filterProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDefaultInputMethod(Component ts, ScriptLanguageRecord *slRecordPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDefaultInputMethod(Component *ts, ScriptLanguageRecord *slRecordPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetTextServiceLanguage(ScriptLanguageRecord *slRecordPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetTextServiceLanguage(ScriptLanguageRecord *slRecordPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UseInputWindow(TSMDocumentID idocID, Boolean useWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult InitiateTextService(ComponentInstance ts) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TerminateTextService(ComponentInstance ts) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult ActivateTextService(ComponentInstance ts) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult DeactivateTextService(ComponentInstance ts) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult GetTextServiceMenu(ComponentInstance ts, MenuHandle *serviceMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult FixTextService(ComponentInstance ts) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult HidePaletteWindows(ComponentInstance ts) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetScriptLanguageSupport(ScriptLanguageSupportHandle *scriptHdl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __TEXTSERVICES__ */
