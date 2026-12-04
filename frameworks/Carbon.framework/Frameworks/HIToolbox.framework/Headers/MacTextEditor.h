/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/MacTextEditor*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __MACTEXTEDITOR__
#define __MACTEXTEDITOR__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<HIServices/HIServices.h>)
#include <HIServices/HIServices.h>
#elif __has_include(<HIToolbox/HIServices.h>)
#include <HIToolbox/HIServices.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <HIToolbox/Drag.h>
#include <HIToolbox/Events.h>
#include <HIToolbox/HIObject.h>
#include <HIToolbox/HIView.h>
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

typedef union TXNAttributeData TXNAttributeData;
typedef struct TXNTypeAttributes TXNTypeAttributes;
typedef struct TXNMacOSPreferredFontDescription TXNMacOSPreferredFontDescription;
typedef struct TXNMatchTextRecord TXNMatchTextRecord;
typedef union TXNBackgroundData TXNBackgroundData;
typedef struct TXNBackground TXNBackground;
typedef struct TXNLongRect TXNLongRect;
typedef struct TXNTab TXNTab;
typedef struct TXNMargins TXNMargins;
typedef union TXNControlData TXNControlData;
typedef struct TXNCarbonEventInfo TXNCarbonEventInfo;
typedef struct TXNTextBoxOptionsData TXNTextBoxOptionsData;

typedef struct OpaqueTXNObject *TXNObject;

typedef struct OpaqueTXNFontMenuObject *TXNFontMenuObject;

typedef UInt32 TXNFrameID;

typedef UInt32 TXNVersionValue;

typedef OptionBits TXNFeatureBits;

typedef OptionBits TXNInitOptions;

typedef OptionBits TXNFrameOptions;

typedef OSType TXNFileType;

typedef UInt32 TXNFrameType;

typedef OSType TXNDataType;

typedef UInt32 TXNOffset;

typedef OSType TXNTypeRunAttributes;

typedef ByteCount TXNTypeRunAttributeSizes;

typedef void *TXNObjectRefcon;

typedef FourCharCode TXNControlTag;

typedef UInt32 TXNActionKey;

typedef UInt32 TXNScrollUnit;

typedef UInt32 TXNScrollBarOrientation;

typedef Boolean TXNScrollBarState;

typedef OptionBits TXNMatchOptions;

typedef UInt32 TXNPermanentTextEncodingType;

typedef OptionBits TXNContinuousFlags;

typedef OptionBits TXNCountOptions;

typedef OptionBits TXNDrawItems;

typedef UInt32 TXNRectKey;

typedef OptionBits TXNCommandEventSupportOptions;

typedef UInt32 TXNBackgroundType;

typedef SInt8 TXNTabType;

enum {
    kTXNTextEditStyleFrameType = 1,
    kTXNPageFrameType = 2,
    kTXNMultipleFrameType = 3,
};

enum {
    kTXNTextData = 'TEXT',
    kTXNPictureData = 'PICT',
    kTXNMovieData = 'moov',
    kTXNSoundData = 'snd ',
    kTXNUnicodeTextData = 'utxt',
    kTXNRichTextFormatData = 'RTF ',
};

enum {
    kTXNTextensionFile = 'txtn',
    kTXNTextFile = 'TEXT',
    kTXNPictureFile = 'PICT',
    kTXNMovieFile = 'MooV',
    kTXNSoundFile = 'sfil',
    kTXNAIFFFile = 'AIFF',
    kTXNUnicodeTextFile = 'utxt',
};

enum {
    kTXNSystemDefaultEncoding = 0,
    kTXNMacOSEncoding = 1,
    kTXNUnicodeEncoding = 2,
};

enum {
    kTXNStartOffset = 0,
    kTXNEndOffset = 0x7FFFFFFF,
};

#define kTXNUseCurrentSelection ((TXNOffset)0xFFFFFFFF)

enum {
    kTXNWantMoviesMask = 1 << 0,
    kTXNWantSoundMask = 1 << 1,
    kTXNWantGraphicsMask = 1 << 2,
    kTXNAlwaysUseQuickDrawTextMask = 1 << 3,
    kTXNUseTemporaryMemoryMask = 1 << 4,
};

enum {
    kTXNReadOnlyMask = 1 << 5,
    kTXNNoSelectionMask = 1 << 7,
    kTXNAlwaysWrapAtViewEdgeMask = 1 << 11,
    kTXNSingleLineOnlyMask = 1 << 14,
    kTXNDisableDragAndDropMask = 1 << 15,
    kTXNMonostyledTextMask = 1 << 17,
    kTXNDrawGrowIconMask = 1 << 20,
    kTXNShowWindowMask = 1 << 22,
    kTXNWantVScrollBarMask = 1 << 28,
    kTXNWantHScrollBarMask = 1 << 29,
};

enum {
    kTXNQDFontNameAttribute = 'fntn',
    kTXNQDFontFamilyIDAttribute = 'font',
    kTXNQDFontSizeAttribute = 'size',
    kTXNQDFontStyleAttribute = 'face',
    kTXNQDFontColorAttribute = 'klor',
    kTXNTextEncodingAttribute = 'encd',
    kTXNATSUIFontFeaturesAttribute = 'atfe',
    kTXNATSUIFontVariationsAttribute = 'atva',
    kTXNURLAttribute = 'urla',
    kTXNATSUIStyle = 'astl',
};

#define kTXNQDFontNameAttributeSize sizeof(Str255)

#define kTXNQDFontFamilyIDAttributeSize sizeof(SInt16)

#define kTXNQDFontSizeAttributeSize sizeof(SInt16)

#define kTXNQDFontStyleAttributeSize sizeof(Style)

#define kTXNQDFontColorAttributeSize sizeof(RGBColor)

#define kTXNTextEncodingAttributeSize sizeof(TextEncoding)

#define kTXNDefaultFontName ((StringPtr)NULL)

enum {
    kTXNDefaultFontSize = 0x000C0000,
    kTXNDefaultFontStyle = 0,
};

union TXNAttributeData {
    void *dataPtr;
    UInt32 dataValue;
    void *atsuFeatures;
    void *atsuVariations;
    CFURLRef urlReference;
};

struct TXNTypeAttributes {
    TXNTypeRunAttributes tag;
    ByteCount size;
    TXNAttributeData data;
};

struct TXNMacOSPreferredFontDescription {
    UInt32 fontID;
    Fixed pointSize;
    TextEncoding encoding;
    Style fontStyle;
};

struct TXNMatchTextRecord {
    const void *iTextPtr;
    SInt32 iTextToMatchLength;
    TextEncoding iTextEncoding;
};

enum {
    kTXNBackgroundTypeRGB = 1,
};

union TXNBackgroundData {
    RGBColor color;
};

struct TXNBackground {
    TXNBackgroundType bgType;
    TXNBackgroundData bg;
};

struct TXNLongRect {
    SInt32 top;
    SInt32 left;
    SInt32 bottom;
    SInt32 right;
};

enum {
    kTXNRightTab = -1,
    kTXNLeftTab = 0,
    kTXNCenterTab = 1,
};

struct TXNTab {
    SInt16 value;
    TXNTabType tabType;
    UInt8 filler;
};

struct TXNMargins {
    SInt16 topMargin;
    SInt16 leftMargin;
    SInt16 bottomMargin;
    SInt16 rightMargin;
};

union TXNControlData {
    UInt32 uValue;
    SInt32 sValue;
    TXNTab tabValue;
    TXNMargins *marginsPtr;
};

struct TXNCarbonEventInfo {
    Boolean useCarbonEvents;
    UInt8 filler;
    UInt16 flags;
    CFDictionaryRef fDictionary;
};

#define kTXNTextHandlerKey CFSTR("TextInput")

#define kTXNWindowEventHandlerKey CFSTR("WindowEvent")

#define kTXNWindowResizeEventHandlerKey CFSTR("WindowResize")

#define kTXNCommandTargetKey CFSTR("CommandTarget")

#define kTXNCommandUpdateKey CFSTR("CommandUpdate")

#define kTXNFontMenuRefKey CFSTR("FontMenuRef")

#define kTXNFontMenuObjectKey CFSTR("FontMenuObject")

#define kTXNActionKeyMapperKey CFSTR("ActionKeyMapper")

#define kTXNWheelMouseEventHandlerKey CFSTR("WheelMouseEvent")

#define kTXNTSMDocumentAccessHandlerKey CFSTR("TSMDocumentAccess")

#define kTXNFontPanelEventHandlerKey CFSTR("FontPanel")

enum {
    kTXNLineDirectionTag = 'lndr',
    kTXNJustificationTag = 'just',
    kTXNIOPrivilegesTag = 'iopv',
    kTXNSelectionStateTag = 'slst',
    kTXNInlineStateTag = 'inst',
    kTXNWordWrapStateTag = 'wwrs',
    kTXNKeyboardSyncStateTag = 'kbsy',
    kTXNAutoIndentStateTag = 'auin',
    kTXNTabSettingsTag = 'tabs',
    kTXNRefConTag = 'rfcn',
    kTXNMarginsTag = 'marg',
    kTXNFlattenMoviesTag = 'flat',
    kTXNDoFontSubstitution = 'fSub',
    kTXNNoUserIOTag = 'nuio',
    kTXNUseCarbonEvents = 'cbcb',
    kTXNDrawCaretWhenInactiveTag = 'dcrt',
    kTXNDrawSelectionWhenInactiveTag = 'dsln',
    kTXNDisableDragAndDropTag = 'drag',
    kTXNSingleLevelUndoTag = 'undo',
    kTXNVisibilityTag = 'visb',
};

enum {
    kTXNAutoWrap = 0,
    kTXNNoAutoWrap = 1,
};

enum {
    kTXNFlushDefault = 0,
    kTXNFlushLeft = 1,
    kTXNFlushRight = 2,
    kTXNCenter = 4,
    kTXNFullJust = 8,
    kTXNForceFullJust = 16,
};

enum {
    kTXNReadWrite = false,
    kTXNReadOnly = true,
};

enum {
    kTXNScrollUnitsInPixels = 0,
    kTXNScrollUnitsInLines = 1,
    kTXNScrollUnitsInViewRects = 2,
};

enum {
    kTXNHorizontal = 0,
    kTXNVertical = 1,
};

enum {
    kScrollBarsAlwaysActive = true,
    kScrollBarsSyncWithFocus = false,
};

enum {
    kTXNTypingAction = 0,
    kTXNCutAction = 1,
    kTXNPasteAction = 2,
    kTXNClearAction = 3,
    kTXNChangeFontAction = 4,
    kTXNChangeFontColorAction = 5,
    kTXNChangeFontSizeAction = 6,
    kTXNChangeStyleAction = 7,
    kTXNAlignLeftAction = 8,
    kTXNAlignCenterAction = 9,
    kTXNAlignRightAction = 10,
    kTXNDropAction = 11,
    kTXNMoveAction = 12,
    kTXNChangeFontFeatureAction = 13,
    kTXNChangeFontVariationAction = 14,
    kTXNChangeGlyphVariationAction = 15,
    kTXNChangeTextPositionAction = 16,
    kTXNUndoLastAction = 1024,
};

enum {
    kTXNViewRectKey = 0,
    kTXNDestinationRectKey = 1,
    kTXNTextRectKey = 2,
    kTXNVerticalScrollBarRectKey = 3,
    kTXNHorizontalScrollBarRectKey = 4,
};

enum {
    kTXNDrawItemScrollbarsMask = 1 << 0,
    kTXNDrawItemTextMask = 1 << 1,
    kTXNDrawItemTextAndSelectionMask = 1 << 2,
};

#define kTXNDrawItemAllMask ((TXNDrawItems)0xFFFFFFFF)

enum {
    kTXNSupportNone = 0,
    kTXNSupportEditCommandProcessing = 1 << 0,
    kTXNSupportEditCommandUpdating = 1 << 1,
    kTXNSupportSpellCheckCommandProcessing = 1 << 2,
    kTXNSupportSpellCheckCommandUpdating = 1 << 3,
    kTXNSupportFontCommandProcessing = 1 << 4,
    kTXNSupportFontCommandUpdating = 1 << 5,
};

enum {
    kTXNFontContinuousMask = 1 << 0,
    kTXNSizeContinuousMask = 1 << 1,
    kTXNStyleContinuousMask = 1 << 2,
    kTXNColorContinuousMask = 1 << 3,
};

enum {
    kTXNIgnoreCaseMask = 1 << 0,
    kTXNEntireWordMask = 1 << 1,
};

#define kTXNUseEncodingWordRulesMask ((TXNMatchOptions)0x80000000)

extern const CFStringRef kTXNActionAlignCenter AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionAlignLeft AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionAlignRight AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionChangeColor AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionChangeFont AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionChangeFontFeature AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionChangeFontVariation AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionChangeGlyphVariation AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionChangeSize AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionChangeStyle AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionChangeTextPosition AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionClear AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionCountOfAllChanges AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionCountOfStyleChanges AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionCountOfTextChanges AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionCut AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionDrop AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionMove AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionPaste AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionTyping AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNActionUndoLast AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNDataOptionCharacterEncodingKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNDataOptionDocumentTypeKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNDocumentAttributeAuthorKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNDocumentAttributeCommentKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNDocumentAttributeCompanyNameKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNDocumentAttributeCopyrightKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNDocumentAttributeCreationTimeKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNDocumentAttributeEditorKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNDocumentAttributeKeywordsKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNDocumentAttributeModificationTimeKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNDocumentAttributeSubjectKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNDocumentAttributeTitleKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNMLTEDocumentType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNPlainTextDocumentType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNQuickTimeDocumentType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNRTFDDocumentType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern const CFStringRef kTXNRTFDocumentType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef OSStatus (*TXNFindProcPtr)(const TXNMatchTextRecord *matchData, TXNDataType iDataType, TXNMatchOptions iMatchOptions, const void *iSearchTextPtr, TextEncoding encoding, TXNOffset absStartOffset, ByteCount searchTextLength, TXNOffset *oStartMatch, TXNOffset *oEndMatch, Boolean *ofound, UInt32 refCon);
typedef TXNFindProcPtr TXNFindUPP;
extern TXNFindUPP NewTXNFindUPP(TXNFindProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeTXNFindUPP(TXNFindUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeTXNFindUPP(const TXNMatchTextRecord *matchData, TXNDataType iDataType, TXNMatchOptions iMatchOptions, const void *iSearchTextPtr, TextEncoding encoding, TXNOffset absStartOffset, ByteCount searchTextLength, TXNOffset *oStartMatch, TXNOffset *oEndMatch, Boolean *ofound, UInt32 refCon, TXNFindUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef CFStringRef (*TXNActionKeyMapperProcPtr)(TXNActionKey actionKey, UInt32 commandID);
typedef TXNActionKeyMapperProcPtr TXNActionKeyMapperUPP;
extern TXNActionKeyMapperUPP NewTXNActionKeyMapperUPP(TXNActionKeyMapperProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeTXNActionKeyMapperUPP(TXNActionKeyMapperUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern CFStringRef InvokeTXNActionKeyMapperUPP(TXNActionKey actionKey, UInt32 commandID, TXNActionKeyMapperUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef CFStringRef (*TXNActionNameMapperProcPtr)(CFStringRef actionName, UInt32 commandID, void *inUserData);
typedef TXNActionNameMapperProcPtr TXNActionNameMapperUPP;
extern TXNActionNameMapperUPP NewTXNActionNameMapperUPP(TXNActionNameMapperProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern void DisposeTXNActionNameMapperUPP(TXNActionNameMapperUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern CFStringRef InvokeTXNActionNameMapperUPP(CFStringRef actionName, UInt32 commandID, void *inUserData, TXNActionNameMapperUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TXNActionNameMapperUPP NewTXNActionNameMapperWithUserDataUPP(TXNActionNameMapperProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void DisposeTXNActionNameMapperWithUserDataUPP(TXNActionNameMapperUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern CFStringRef InvokeTXNActionNameMapperWithUserDataUPP(CFStringRef actionName, UInt32 commandID, void *inUserData, TXNActionNameMapperUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef void (*TXNContextualMenuSetupProcPtr)(MenuRef iContextualMenu, TXNObject object, void *inUserData);
typedef TXNContextualMenuSetupProcPtr TXNContextualMenuSetupUPP;
extern TXNContextualMenuSetupUPP NewTXNContextualMenuSetupUPP(TXNContextualMenuSetupProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern void DisposeTXNContextualMenuSetupUPP(TXNContextualMenuSetupUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern void InvokeTXNContextualMenuSetupUPP(MenuRef iContextualMenu, TXNObject object, void *inUserData, TXNContextualMenuSetupUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

typedef void (*TXNScrollInfoProcPtr)(SInt32 iValue, SInt32 iMaximumValue, TXNScrollBarOrientation iScrollBarOrientation, SInt32 iRefCon);
typedef TXNScrollInfoProcPtr TXNScrollInfoUPP;
extern TXNScrollInfoUPP NewTXNScrollInfoUPP(TXNScrollInfoProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void DisposeTXNScrollInfoUPP(TXNScrollInfoUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void InvokeTXNScrollInfoUPP(SInt32 iValue, SInt32 iMaximumValue, TXNScrollBarOrientation iScrollBarOrientation, SInt32 iRefCon, TXNScrollInfoUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus TXNNewObject(const FSSpec *iFileSpec, WindowRef iWindow, const Rect *iFrame, TXNFrameOptions iFrameOptions, TXNFrameType iFrameType, TXNFileType iFileType, TXNPermanentTextEncodingType iPermanentEncoding, TXNObject *oTXNObject, TXNFrameID *oTXNFrameID, TXNObjectRefcon iRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNCreateObject(const HIRect *iFrameRect, TXNFrameOptions iFrameOptions, TXNObject *oTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void TXNDeleteObject(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNResizeFrame(TXNObject iTXNObject, UInt32 iWidth, UInt32 iHeight, TXNFrameID iTXNFrameID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNSetFrameBounds(TXNObject iTXNObject, SInt32 iTop, SInt32 iLeft, SInt32 iBottom, SInt32 iRight, TXNFrameID iTXNFrameID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNInitTextension(const TXNMacOSPreferredFontDescription iDefaultFonts[], ItemCount iCountDefaultFonts, TXNInitOptions iUsageFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNTerminateTextension(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNKeyDown(TXNObject iTXNObject, const EventRecord *iEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNAdjustCursor(TXNObject iTXNObject, RgnHandle ioCursorRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNClick(TXNObject iTXNObject, const EventRecord *iEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNSelectAll(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNFocus(TXNObject iTXNObject, Boolean iBecomingFocused) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNUpdate(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNDraw(TXNObject iTXNObject, GWorldPtr iDrawPort) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNForceUpdate(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 TXNGetSleepTicks(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNIdle(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNGrowWindow(TXNObject iTXNObject, const EventRecord *iEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNZoomWindow(TXNObject iTXNObject, SInt16 iPart) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean TXNCanUndo(TXNObject iTXNObject, TXNActionKey *oTXNActionKey) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNUndo(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean TXNCanRedo(TXNObject iTXNObject, TXNActionKey *oTXNActionKey) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNRedo(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNCut(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNCopy(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNPaste(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNClear(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNGetSelection(TXNObject iTXNObject, TXNOffset *oStartOffset, TXNOffset *oEndOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNShowSelection(TXNObject iTXNObject, Boolean iShowEnd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean TXNIsSelectionEmpty(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNSetSelection(TXNObject iTXNObject, TXNOffset iStartOffset, TXNOffset iEndOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNGetContinuousTypeAttributes(TXNObject iTXNObject, TXNContinuousFlags *oContinuousFlags, ItemCount iCount, TXNTypeAttributes ioTypeAttributes[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNSetTypeAttributes(TXNObject iTXNObject, ItemCount iAttrCount, const TXNTypeAttributes iAttributes[], TXNOffset iStartOffset, TXNOffset iEndOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNSetTXNObjectControls(TXNObject iTXNObject, Boolean iClearAll, ItemCount iControlCount, const TXNControlTag iControlTags[], const TXNControlData iControlData[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNGetTXNObjectControls(TXNObject iTXNObject, ItemCount iControlCount, const TXNControlTag iControlTags[], TXNControlData oControlData[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNCountRunsInRange(TXNObject iTXNObject, TXNOffset iStartOffset, TXNOffset iEndOffset, ItemCount *oRunCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNGetIndexedRunInfoFromRange(TXNObject iTXNObject, ItemCount iIndex, TXNOffset iStartOffset, TXNOffset iEndOffset, TXNOffset *oRunStartOffset, TXNOffset *oRunEndOffset, TXNDataType *oRunDataType, ItemCount iTypeAttributeCount, TXNTypeAttributes *ioTypeAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ByteCount TXNDataSize(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNGetData(TXNObject iTXNObject, TXNOffset iStartOffset, TXNOffset iEndOffset, Handle *oDataHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNGetDataEncoded(TXNObject iTXNObject, TXNOffset iStartOffset, TXNOffset iEndOffset, Handle *oDataHandle, TXNDataType iEncoding) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNSetDataFromFile(TXNObject iTXNObject, SInt16 iFileRefNum, OSType iFileType, ByteCount iFileLength, TXNOffset iStartOffset, TXNOffset iEndOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNSetData(TXNObject iTXNObject, TXNDataType iDataType, const void *iDataPtr, ByteCount iDataSize, TXNOffset iStartOffset, TXNOffset iEndOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ItemCount TXNGetChangeCount(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNSave(TXNObject iTXNObject, TXNFileType iType, OSType iResType, TXNPermanentTextEncodingType iPermanentEncoding, const FSSpec *iFileSpecification, SInt16 iDataReference, SInt16 iResourceReference) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNRevert(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNPageSetup(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNPrint(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean TXNIsScrapPastable(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNConvertToPublicScrap(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNConvertFromPublicScrap(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNGetViewRect(TXNObject iTXNObject, Rect *oViewRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TXNSetViewRect(TXNObject iTXNObject, const Rect *iViewRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNFind(TXNObject iTXNObject, const TXNMatchTextRecord *iMatchTextDataPtr, TXNDataType iDataType, TXNMatchOptions iMatchOptions, TXNOffset iStartSearchOffset, TXNOffset iEndSearchOffset, TXNFindUPP iFindProc, SInt32 iRefCon, TXNOffset *oStartMatchOffset, TXNOffset *oEndMatchOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNSetFontDefaults(TXNObject iTXNObject, ItemCount iCount, const TXNMacOSPreferredFontDescription iFontDefaults[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNGetFontDefaults(TXNObject iTXNObject, ItemCount *ioCount, TXNMacOSPreferredFontDescription iFontDefaults[]) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNAttachObjectToWindow(TXNObject iTXNObject, GWorldPtr iWindow, Boolean iIsActualWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean TXNIsObjectAttachedToWindow(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr TXNDragTracker(TXNObject iTXNObject, TXNFrameID iTXNFrameID, DragTrackingMessage iMessage, WindowRef iWindow, DragReference iDragReference, Boolean iDifferentObjectSameWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr TXNDragReceiver(TXNObject iTXNObject, TXNFrameID iTXNFrameID, WindowRef iWindow, DragReference iDragReference, Boolean iDifferentObjectSameWindow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNActivate(TXNObject iTXNObject, TXNFrameID iTXNFrameID, TXNScrollBarState iActiveState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNEchoMode(TXNObject iTXNObject, UniChar iEchoCharacter, TextEncoding iEncoding, Boolean iOn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNNewFontMenuObject(MenuRef iFontMenuHandle, SInt16 iMenuID, SInt16 iStartHierMenuID, TXNFontMenuObject *oTXNFontMenuObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNGetFontMenuHandle(TXNFontMenuObject iTXNFontMenuObject, MenuRef *oFontMenuHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNDisposeFontMenuObject(TXNFontMenuObject iTXNFontMenuObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNDoFontMenuSelection(TXNObject iTXNObject, TXNFontMenuObject iTXNFontMenuObject, SInt16 iMenuID, SInt16 iMenuItem) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNPrepareFontMenu(TXNObject iTXNObject, TXNFontMenuObject iTXNFontMenuObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNGetLineCount(TXNObject iTXNObject, ItemCount *oLineTotal) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNGetLineMetrics(TXNObject iTXNObject, UInt32 iLineNumber, Fixed *oLineWidth, Fixed *oLineHeight) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNGetActionChangeCount(TXNObject iTXNObject, TXNCountOptions iOptions, ItemCount *oCount) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus TXNClearActionChangeCount(TXNObject iTXNObject, TXNCountOptions iOptions) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern WindowRef TXNGetWindowRef(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TXNSetBackground(TXNObject iTXNObject, const TXNBackground *iBackgroundInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNRecalcTextLayout(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus TXNScroll(TXNObject iTXNObject, TXNScrollUnit iVerticalScrollUnit, TXNScrollUnit iHorizontalScrollUnit, SInt32 *ioVerticalDelta, SInt32 *ioHorizontalDelta) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern void TXNRegisterScrollInfoProc(TXNObject iTXNObject, TXNScrollInfoUPP iTXNScrollInfoUPP, SInt32 iRefCon) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus TXNClearUndo(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus TXNSetCommandEventSupport(TXNObject iTXNObject, TXNCommandEventSupportOptions iOptions) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus TXNGetCommandEventSupport(TXNObject iTXNObject, TXNCommandEventSupportOptions *oOptions) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus TXNSetSpellCheckAsYouType(TXNObject iTXNObject, Boolean iActivate) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean TXNGetSpellCheckAsYouType(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void TXNSetActionNameMapper(TXNObject iTXNObject, TXNActionNameMapperUPP iStringForKeyProc, const void *iUserData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern void TXNSetContextualMenuSetup(TXNObject iTXNObject, TXNContextualMenuSetupUPP iMenuSetupProc, const void *iUserData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus TXNGetAccessibilityHIObject(TXNObject iTXNObject, HIObjectRef *oHIObjectRef) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus TXNGetHIRect(TXNObject iTXNObject, TXNRectKey iTXNRectKey, HIRect *oRectangle) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern void TXNSetHIRectBounds(TXNObject iTXNObject, const HIRect *iViewRect, const HIRect *iDestinationRect, Boolean iUpdate) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TXNGetRectBounds(TXNObject iTXNObject, Rect *oViewRect, TXNLongRect *oDestinationRect, TXNLongRect *oTextRect) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern void TXNSetRectBounds(TXNObject iTXNObject, const Rect *iViewRect, const TXNLongRect *iDestinationRect, Boolean iUpdate) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus TXNHIPointToOffset(TXNObject iTXNObject, const HIPoint *iHIPoint, TXNOffset *oOffset) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TXNOffsetToHIPoint(TXNObject iTXNObject, TXNOffset iOffset, HIPoint *oHIPoint) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TXNPointToOffset(TXNObject iTXNObject, Point iPoint, TXNOffset *oOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNOffsetToPoint(TXNObject iTXNObject, TXNOffset iOffset, Point *oPoint) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNDrawObject(TXNObject iTXNObject, const HIRect *iClipRect, TXNDrawItems iDrawItems) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TXNSetEventTarget(TXNObject iTXNObject, HIObjectRef iEventTarget) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus TXNGetEventTarget(TXNObject iTXNObject, HIObjectRef *oEventTarget) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus TXNSetScrollbarState(TXNObject iTXNObject, TXNScrollBarState iActiveState) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TXNAttachObjectToWindowRef(TXNObject iTXNObject, WindowRef iWindowRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TXNSetDataFromCFURLRef(TXNObject iTXNObject, CFURLRef iURL, TXNOffset iStartOffset, TXNOffset iEndOffset) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TXNFlattenObjectToCFDataRef(TXNObject iTXNObject, TXNDataType iTXNDataType, CFDataRef *oDataRef) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TXNReadFromCFURL(TXNObject iTXNObject, TXNOffset iStartOffset, TXNOffset iEndOffset, CFDictionaryRef iDataOptions, CFURLRef iFileURL, CFDictionaryRef *oDocumentAttributes) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus TXNWriteRangeToCFURL(TXNObject iTXNObject, TXNOffset iStartOffset, TXNOffset iEndOffset, CFDictionaryRef iDataOptions, CFDictionaryRef iDocumentAttributes, CFURLRef iFileURL) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus TXNCopyTypeIdentifiersForRange(TXNObject iTXNObject, TXNOffset iStartOffset, TXNOffset iEndOffset, CFArrayRef *oTypeIdentifiersForRange) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus TXNBeginActionGroup(TXNObject iTXNObject, CFStringRef iActionGroupName) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus TXNEndActionGroup(TXNObject iTXNObject) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean TXNCanUndoAction(TXNObject iTXNObject, CFStringRef *oActionName) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern Boolean TXNCanRedoAction(TXNObject iTXNObject, CFStringRef *oActionName) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus TXNGetCountForActionType(TXNObject iTXNObject, CFStringRef iActionTypeName, ItemCount *oCount) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus TXNClearCountForActionType(TXNObject iTXNObject, CFStringRef iActionTypeName) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern TXNVersionValue TXNVersionInformation(TXNFeatureBits *oFeatureFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus HITextViewCreate(const HIRect *inBoundsRect, OptionBits inOptions, TXNFrameOptions inTXNFrameOptions, HIViewRef *outTextView) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern TXNObject HITextViewGetTXNObject(HIViewRef inTextView) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HITextViewSetBackgroundColor(HIViewRef inTextView, CGColorRef inColor) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus HITextViewCopyBackgroundColor(HIViewRef inTextView, CGColorRef *outColor) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus TXNIsObjectAttachedToSpecificWindow(TXNObject iTXNObject, WindowRef iWindow, Boolean *oAttached) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OptionBits TXNTextBoxOptions;

enum {
    kTXNSetFlushnessMask = 1 << 0,
    kTXNSetJustificationMask = 1 << 1,
    kTXNUseFontFallBackMask = 1 << 2,
    kTXNRotateTextMask = 1 << 3,
    kTXNUseVerticalTextMask = 1 << 4,
    kTXNDontUpdateBoxRectMask = 1 << 5,
    kTXNUseCGContextRefMask = 1 << 6,
};

struct TXNTextBoxOptionsData {
    TXNTextBoxOptions optionTags;
    Fract flushness;
    Fract justification;
    Fixed rotation;
    void *options;
};

extern OSStatus TXNDrawUnicodeTextBox(const UniChar *iText, UniCharCount iLen, Rect *ioBox, ATSUStyle iStyle, const TXNTextBoxOptionsData *iOptions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus TXNDrawCFStringTextBox(CFStringRef iText, Rect *ioBox, ATSUStyle iStyle, const TXNTextBoxOptionsData *iOptions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern void TXNShowOffset(TXNObject iTXNObject, TXNOffset inOffset) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __MACTEXTEDITOR__ */
