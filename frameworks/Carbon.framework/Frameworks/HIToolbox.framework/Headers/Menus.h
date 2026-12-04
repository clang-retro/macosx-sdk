/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/Menus*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __MENUS__
#define __MENUS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<ATS/ATS.h>)
#include <ATS/ATS.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <HIToolbox/CarbonEventsCore.h>
#include <HIToolbox/Events.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#include <ApplicationServices/ApplicationServices.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct MenuTrackingData MenuTrackingData;
typedef struct MenuItemDataRec MenuItemDataRec;
typedef struct MenuDefSpec MenuDefSpec;
typedef struct MCEntry MCEntry;

typedef UInt16 MenuItemIndex;

typedef SInt16 MenuID;

typedef UInt32 MenuCommand;

typedef UInt32 MenuItemID;

typedef UInt32 MenuAttributes;

typedef UInt32 MenuItemAttributes;

typedef UInt32 MenuTrackingMode;

typedef UInt32 MenuEventOptions;

typedef UInt32 MenuDefType;

typedef UInt64 MenuItemDataFlags;

typedef Handle MenuBarHandle;

enum {
    kMenuAttrExcludesMarkColumn = 1 << 0,
    kMenuAttrAutoDisable = 1 << 2,
    kMenuAttrUsePencilGlyph = 1 << 3,
    kMenuAttrHidden = 1 << 4,
    kMenuAttrCondenseSeparators = 1 << 5,
    kMenuAttrDoNotCacheImage = 1 << 6,
    kMenuAttrDoNotUseUserCommandKeys = 1 << 7,
};

enum {
    kMenuItemAttrDisabled = 1 << 0,
    kMenuItemAttrIconDisabled = 1 << 1,
    kMenuItemAttrSubmenuParentChoosable = 1 << 2,
    kMenuItemAttrDynamic = 1 << 3,
    kMenuItemAttrNotPreviousAlternate = 1 << 4,
    kMenuItemAttrHidden = 1 << 5,
    kMenuItemAttrSeparator = 1 << 6,
    kMenuItemAttrSectionHeader = 1 << 7,
    kMenuItemAttrIgnoreMeta = 1 << 8,
    kMenuItemAttrAutoRepeat = 1 << 9,
    kMenuItemAttrUseVirtualKey = 1 << 10,
    kMenuItemAttrCustomDraw = 1 << 11,
    kMenuItemAttrIncludeInCmdKeyMatching = 1 << 12,
    kMenuItemAttrAutoDisable = 1 << 13,
    kMenuItemAttrUpdateSingleItem = 1 << 14,
};

enum {
    kMenuTrackingModeMouse = 1,
    kMenuTrackingModeKeyboard = 2,
};

enum {
    kMenuEventIncludeDisabledItems = 1,
    kMenuEventQueryOnly = 2,
    kMenuEventDontCheckSubmenus = 4,
};

enum {
    kMenuDefProcPtr = 0,
    kMenuDefClassID = 1,
};

enum {
    kHierarchicalFontMenuOption = 1,
};

enum {
    kMenuDismissedBySelection = 'sltn',
    kMenuDismissedByUserCancel = 'uscl',
    kMenuDismissedByMouseDown = 'mdwn',
    kMenuDismissedByMouseUp = 'mupp',
    kMenuDismissedByKeyEvent = 'kevt',
    kMenuDismissedByAppSwitch = 'swch',
    kMenuDismissedByTimeout = 'time',
    kMenuDismissedByCancelMenuTracking = 'canc',
    kMenuDismissedByActivationChange = 'actv',
    kMenuDismissedByFocusChange = 'focs',
};

enum {
    kMenuItemDataText = 1 << 0,
    kMenuItemDataMark = 1 << 1,
    kMenuItemDataCmdKey = 1 << 2,
    kMenuItemDataCmdKeyGlyph = 1 << 3,
    kMenuItemDataCmdKeyModifiers = 1 << 4,
    kMenuItemDataStyle = 1 << 5,
    kMenuItemDataEnabled = 1 << 6,
    kMenuItemDataIconEnabled = 1 << 7,
    kMenuItemDataIconID = 1 << 8,
    kMenuItemDataIconHandle = 1 << 9,
    kMenuItemDataCommandID = 1 << 10,
    kMenuItemDataTextEncoding = 1 << 11,
    kMenuItemDataSubmenuID = 1 << 12,
    kMenuItemDataSubmenuHandle = 1 << 13,
    kMenuItemDataFontID = 1 << 14,
    kMenuItemDataRefcon = 1 << 15,
    kMenuItemDataAttributes = 1 << 16,
    kMenuItemDataCFString = 1 << 17,
    kMenuItemDataProperties = 1 << 18,
    kMenuItemDataIndent = 1 << 19,
    kMenuItemDataCmdVirtualKey = 1 << 20,
    kMenuItemDataAllDataVersionOne = 1048575,
    kMenuItemDataAllDataVersionTwo = 2097151,
};

typedef struct OpaqueMenuRef *MenuRef;

struct MenuTrackingData {
    MenuRef menu;
    MenuItemIndex itemSelected;
    MenuItemIndex itemUnderMouse;
    Rect itemRect;
    SInt32 virtualMenuTop;
    SInt32 virtualMenuBottom;
};

typedef MenuTrackingData *MenuTrackingDataPtr;

struct MenuItemDataRec {
    MenuItemDataFlags whichData;
    StringPtr text;
    UniChar mark;
    UniChar cmdKey;
    UInt32 cmdKeyGlyph;
    UInt32 cmdKeyModifiers;
    Style style;
    Boolean enabled;
    Boolean iconEnabled;
    UInt8 filler1;
    SInt32 iconID;
    UInt32 iconType;
    Handle iconHandle;
    MenuCommand cmdID;
    TextEncoding encoding;
    MenuID submenuID;
    MenuRef submenuHandle;
    SInt32 fontID;
    UInt32 refcon;
    OptionBits attr;
    CFStringRef cfText;
    Collection properties;
    UInt32 indent;
    UInt16 cmdVirtualKey;
};

typedef MenuItemDataRec *MenuItemDataPtr;

typedef void (*MenuDefProcPtr)(SInt16 message, MenuRef theMenu, Rect *menuRect, Point hitPt, SInt16 *whichItem);
typedef MenuDefProcPtr MenuDefUPP;
extern MenuDefUPP NewMenuDefUPP(MenuDefProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMenuDefUPP(MenuDefUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeMenuDefUPP(SInt16 message, MenuRef theMenu, Rect *menuRect, Point hitPt, SInt16 *whichItem, MenuDefUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct MenuDefSpec {
    MenuDefType defType;
    union {
        MenuDefUPP defProc;
        struct {
            CFStringRef classID;
            EventRef initEvent;
        } view;
    } u;
};

typedef MenuDefSpec *MenuDefSpecPtr;

extern OSStatus CreateNewMenu(MenuID inMenuID, MenuAttributes inMenuAttributes, MenuRef *outMenuRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateCustomMenu(const MenuDefSpec *inDefSpec, MenuID inMenuID, MenuAttributes inMenuAttributes, MenuRef *outMenuRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsValidMenu(MenuRef inMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ItemCount GetMenuRetainCount(MenuRef inMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RetainMenu(MenuRef inMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ReleaseMenu(MenuRef inMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DuplicateMenu(MenuRef inSourceMenu, MenuRef *outMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CopyMenuTitleAsCFString(MenuRef inMenu, CFStringRef *outString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetMenuTitleWithCFString(MenuRef inMenu, CFStringRef inString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetMenuTitleIcon(MenuRef inMenu, UInt32 inType, void *inIcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMenuTitleIcon(MenuRef inMenu, UInt32 *outType, void **outIcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus InvalidateMenuSize(MenuRef inMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsMenuSizeInvalid(MenuRef inMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus EraseMenuBackground(MenuRef inMenu, const Rect *inEraseRect, CGContextRef inContext) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus ScrollMenuImage(MenuRef inMenu, const Rect *inScrollRect, int inHScroll, int inVScroll, CGContextRef inContext) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus AppendMenuItemTextWithCFString(MenuRef inMenu, CFStringRef inString, MenuItemAttributes inAttributes, MenuCommand inCommandID, MenuItemIndex *outNewItem) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus InsertMenuItemTextWithCFString(MenuRef inMenu, CFStringRef inString, MenuItemIndex inAfterItem, MenuItemAttributes inAttributes, MenuCommand inCommandID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt16 CountMenuItems(MenuRef theMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DeleteMenuItems(MenuRef inMenu, MenuItemIndex inFirstItem, ItemCount inNumItems) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CopyMenuItems(MenuRef inSourceMenu, MenuItemIndex inFirstItem, ItemCount inNumItems, MenuRef inDestMenu, MenuItemIndex inInsertAfter) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetMenuItemTextWithCFString(MenuRef inMenu, MenuItemIndex inItem, CFStringRef inString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CopyMenuItemTextAsCFString(MenuRef inMenu, MenuItemIndex inItem, CFStringRef *outString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMenuItemCommandKey(MenuRef inMenu, MenuItemIndex inItem, Boolean inSetVirtualKey, UInt16 inKey) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMenuItemCommandKey(MenuRef inMenu, MenuItemIndex inItem, Boolean inGetVirtualKey, UInt16 *outKey) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetMenuItemHierarchicalMenu(MenuRef inMenu, MenuItemIndex inItem, MenuRef inHierMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMenuItemHierarchicalMenu(MenuRef inMenu, MenuItemIndex inItem, MenuRef *outHierMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetMenuItemIndent(MenuRef inMenu, MenuItemIndex inItem, UInt32 inIndent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMenuItemIndent(MenuRef inMenu, MenuItemIndex inItem, UInt32 *outIndent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMenuAttributes(MenuRef menu, MenuAttributes *outAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ChangeMenuAttributes(MenuRef menu, MenuAttributes setTheseAttributes, MenuAttributes clearTheseAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMenuItemAttributes(MenuRef menu, MenuItemIndex item, MenuItemAttributes *outAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ChangeMenuItemAttributes(MenuRef menu, MenuItemIndex item, MenuItemAttributes setTheseAttributes, MenuItemAttributes clearTheseAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisableAllMenuItems(MenuRef theMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void EnableAllMenuItems(MenuRef theMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean MenuHasEnabledItems(MenuRef theMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMenuType(MenuRef theMenu, UInt16 *outType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ItemCount CountMenuItemsWithCommandID(MenuRef inMenu, MenuCommand inCommandID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetIndMenuItemWithCommandID(MenuRef inMenu, MenuCommand inCommandID, UInt32 inItemIndex, MenuRef *outMenu, MenuItemIndex *outIndex) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void EnableMenuCommand(MenuRef inMenu, MenuCommand inCommandID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisableMenuCommand(MenuRef inMenu, MenuCommand inCommandID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsMenuCommandEnabled(MenuRef inMenu, MenuCommand inCommandID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetMenuCommandMark(MenuRef inMenu, MenuCommand inCommandID, UniChar inMark) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMenuCommandMark(MenuRef inMenu, MenuCommand inCommandID, UniChar *outMark) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMenuCommandProperty(MenuRef inMenu, MenuCommand inCommandID, OSType inPropertyCreator, OSType inPropertyTag, ByteCount inBufferSize, ByteCount *outActualSize, void *inPropertyBuffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMenuCommandPropertySize(MenuRef inMenu, MenuCommand inCommandID, OSType inPropertyCreator, OSType inPropertyTag, ByteCount *outSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetMenuCommandProperty(MenuRef inMenu, MenuCommand inCommandID, OSType inPropertyCreator, OSType inPropertyTag, ByteCount inPropertySize, const void *inPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RemoveMenuCommandProperty(MenuRef inMenu, MenuCommand inCommandID, OSType inPropertyCreator, OSType inPropertyTag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMenuItemPropertyAttributes(MenuRef menu, MenuItemIndex item, OSType propertyCreator, OSType propertyTag, UInt32 *attributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ChangeMenuItemPropertyAttributes(MenuRef menu, MenuItemIndex item, OSType propertyCreator, OSType propertyTag, UInt32 attributesToSet, UInt32 attributesToClear) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CopyMenuItemData(MenuRef inMenu, MenuItemID inItem, Boolean inIsCommandID, MenuItemDataPtr ioData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetMenuItemData(MenuRef inMenu, MenuItemID inItem, Boolean inIsCommandID, const MenuItemDataRec *inData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus InvalidateMenuItems(MenuRef inMenu, MenuItemIndex inFirstItem, ItemCount inNumItems) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsMenuItemInvalid(MenuRef inMenu, MenuItemIndex inItem) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UpdateInvalidMenuItems(MenuRef inMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus InvalidateMenuEnabling(MenuRef inMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsMenuBarInvalid(MenuRef rootMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMenuTrackingData(MenuRef theMenu, MenuTrackingData *outData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CancelMenuTracking(MenuRef inRootMenu, Boolean inImmediate, UInt32 inDismissalReason) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern Boolean IsMenuKeyEvent(MenuRef inStartMenu, EventRef inEvent, MenuEventOptions inOptions, MenuRef *outMenu, MenuItemIndex *outMenuItem) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsShowContextualMenuEvent(EventRef inEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetRootMenu(MenuRef inMenu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern MenuRef AcquireRootMenu(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern MenuID GetMenuID(MenuRef menu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMenuID(MenuRef menu, MenuID menuID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetMenuWidth(MenuRef menu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMenuWidth(MenuRef menu, SInt16 width) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetMenuHeight(MenuRef menu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMenuHeight(MenuRef menu, SInt16 height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern StringPtr GetMenuTitle(MenuRef menu, Str255 title) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetMenuTitle(MenuRef menu, ConstStr255Param title) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMenuDefinition(MenuRef menu, MenuDefSpecPtr outDefSpec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetMenuDefinition(MenuRef menu, const MenuDefSpec *defSpec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RegisterMenuDefinition(SInt16 inResID, MenuDefSpecPtr inDefSpec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DisposeMenuBar(MenuBarHandle inMbar) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DuplicateMenuBar(MenuBarHandle inMbar, MenuBarHandle *outMbar) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMenuFlashCount(short count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateStandardFontMenu(MenuRef menu, MenuItemIndex afterItem, MenuID firstHierMenuID, OptionBits options, ItemCount *outHierMenuCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UpdateStandardFontMenu(MenuRef menu, ItemCount *outHierMenuCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetFontFamilyFromMenuSelection(MenuRef menu, MenuItemIndex item, FMFontFamily *outFontFamily, FMFontStyle *outStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CopyServicesMenuCommandKeys(CFArrayRef *outCommandKeyArray) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 && defined(CTFONT_H_)
extern OSStatus HIMenuSetFont(MenuRef inMenu, MenuItemIndex inItem, CTFontRef inFont) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 && defined(CTFONT_H_)
extern CTFontRef HIMenuCopyFont(MenuRef inMenu, MenuItemIndex inItem) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

extern OSStatus HIMenuSetAttributedItemText(MenuRef inMenu, MenuItemIndex inItem, CFAttributedStringRef inText) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFAttributedStringRef HIMenuCopyAttributedItemText(MenuRef inMenu, MenuItemIndex inItem) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern CFArrayRef HIMenuCopyParents(MenuRef inMenu) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIMenuSetItemViewClass(MenuRef inMenu, MenuItemIndex inItem, CFStringRef inClassID, EventRef inInitEvent) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
extern OSStatus HIMenuCopyItemViewClass(MenuRef inMenu, MenuItemIndex inItem, CFStringRef *outClassID, EventRef *outInitEvent) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

enum {
    noMark = 0,
};

enum {
    mDrawMsg = 0,
    mChooseMsg = 1,
    mSizeMsg = 2,
    mPopUpRect = 3,
};

enum {
    textMenuProc = 0,
};

struct MCEntry {
    SInt16 mctID;
    SInt16 mctItem;
    RGBColor mctRGB1;
    RGBColor mctRGB2;
    RGBColor mctRGB3;
    RGBColor mctRGB4;
    SInt16 mctReserved;
};

typedef MCEntry *MCEntryPtr;

typedef MCEntry MCTable[1];

typedef MCEntry *MCTablePtr;

typedef MCTablePtr *MCTableHandle;

extern void DrawMenuBar(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ClearMenuBar(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef MenuRef MenuHandle;

extern MenuHandle NewMenu(SInt16 mid, ConstStringPtr str) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CalcMenuSize(MenuHandle mh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern MenuHandle GetMenu(SInt16 rid) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeMenu(MenuHandle mh) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AppendMenu(MenuHandle mh, ConstStringPtr str) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AppendResMenu(MenuHandle mh, ResType restype) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DeleteMenuItem(MenuHandle mh, SInt16 item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InsertResMenu(MenuHandle mh, ResType restype, SInt16 after) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InsertMenuItem(MenuHandle mh, ConstStringPtr str, SInt16 after) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InsertMenu(MenuHandle mh, SInt16 before) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DeleteMenu(SInt16 mid) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle GetNewMBar(SInt16 mbarid) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle GetMenuBar(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMenuBar(Handle ml) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HiliteMenu(SInt16 mid) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 MenuSelect(Point p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FlashMenuBar(SInt16 mid) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 MenuKey(CharParameter thec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMenuItemText(MenuHandle mh, SInt16 item, ConstStringPtr str) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetMenuItemText(MenuHandle mh, SInt16 item, StringPtr str) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetItemMark(MenuHandle mh, SInt16 item, CharParameter mark) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetItemMark(MenuHandle mh, SInt16 item, SInt16 *markp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetItemIcon(MenuHandle mh, SInt16 item, Byte icon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetItemIcon(MenuHandle mh, SInt16 item, SInt16 *iconp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetItemStyle(MenuHandle mh, SInt16 item, SInt16 style) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetItemStyle(MenuHandle mh, SInt16 item, SInt16 *stylep) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern MenuHandle GetMenuHandle(SInt16 mid) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 MenuChoice(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetItemCmd(MenuHandle mh, SInt16 item, CharParameter *cmdp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetItemCmd(MenuHandle mh, SInt16 item, CharParameter cmd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 PopUpMenuSelect(MenuHandle mh, SInt16 top, SInt16 left, SInt16 item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DeleteMCEntries(SInt16, SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern MCTableHandle GetMCInfo(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMCInfo(MCTableHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeMCInfo(MCTableHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern MCEntryPtr GetMCEntry(SInt16, SInt16) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetMCEntries(SInt16, MCTablePtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InvalMenuBar(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt32 (*MenuBarDefProcPtr)(SInt16 selector, SInt16 message, SInt16 parameter1, SInt32 parameter2);
typedef MenuBarDefProcPtr MenuBarDefUPP;

extern void CheckMenuItem(MenuHandle mh, SInt16 item, Boolean cflag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void EnableMenuItem(MenuHandle mh, SInt16 item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisableMenuItem(MenuHandle mh, SInt16 item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetMBarHeight(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InsertFontResMenu(MenuHandle theMenu, SInt16 afterItem, SInt16 scriptFilter) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InsertIntlResMenu(MenuHandle theMenu, ResType theType, SInt16 afterItem, SInt16 scriptFilter) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt32 MenuCommand;

enum {
    gestaltMenuMgrAttr = 'menu',
    gestaltMenuMgrPresent = 1,
    gestaltMenuMgrPresentBit = 0,
    kMenuNoModifiers = 0,
    kMenuShiftModifier = 1,
    kMenuOptionModifier = 2,
    kMenuControlModifier = 4,
    kMenuNoCommandModifier = 8,
    kMenuNoIcon = 0,
    kMenuIconType = 1,
    kMenuShrinkIconType = 2,
    kMenuSmallIconType = 3,
    kMenuColorIconType = 4,
    kMenuIconSuiteType = 5,
    kMenuIconRefType = 6,
    kMenuNullGlyph = 0,
    kMenuTabRightGlyph = 2,
    kMenuTabLeftGlyph = 3,
    kMenuEnterGlyph = 4,
    kMenuShiftGlyph = 5,
    kMenuControlGlyph = 6,
    kMenuOptionGlyph = 7,
    kMenuSpaceGlyph = 9,
    kMenuDeleteRightGlyph = 10,
    kMenuReturnGlyph = 11,
    kMenuReturnR2LGlyph = 12,
    kMenuNonmarkingReturnGlyph = 13,
    kMenuPencilGlyph = 15,
    kMenuDownwardArrowDashedGlyph = 16,
    kMenuCommandGlyph = 17,
    kMenuCheckmarkGlyph = 18,
    kMenuDiamondGlyph = 19,
    kMenuAppleLogoFilledGlyph = 20,
    kMenuParagraphKoreanGlyph = 21,
    kMenuDeleteLeftGlyph = 23,
    kMenuLeftArrowDashedGlyph = 24,
    kMenuUpArrowDashedGlyph = 25,
    kMenuRightArrowDashedGlyph = 26,
    kMenuEscapeGlyph = 27,
    kMenuClearGlyph = 28,
    kMenuLeftDoubleQuotesJapaneseGlyph = 29,
    kMenuRightDoubleQuotesJapaneseGlyph = 30,
    kMenuTrademarkJapaneseGlyph = 31,
    kMenuBlankGlyph = 97,
    kMenuPageUpGlyph = 98,
    kMenuCapsLockGlyph = 99,
    kMenuLeftArrowGlyph = 100,
    kMenuRightArrowGlyph = 101,
    kMenuNorthwestArrowGlyph = 102,
    kMenuHelpGlyph = 103,
    kMenuUpArrowGlyph = 104,
    kMenuSoutheastArrowGlyph = 105,
    kMenuDownArrowGlyph = 106,
    kMenuPageDownGlyph = 107,
    kMenuAppleLogoOutlineGlyph = 108,
    kMenuContextualMenuGlyph = 109,
    kMenuPowerGlyph = 110,
    kMenuF1Glyph = 111,
    kMenuF2Glyph = 112,
    kMenuF3Glyph = 113,
    kMenuF4Glyph = 114,
    kMenuF5Glyph = 115,
    kMenuF6Glyph = 116,
    kMenuF7Glyph = 117,
    kMenuF8Glyph = 118,
    kMenuF9Glyph = 119,
    kMenuF10Glyph = 120,
    kMenuF11Glyph = 121,
    kMenuF12Glyph = 122,
    kMenuF13Glyph = 135,
    kMenuF14Glyph = 136,
    kMenuF15Glyph = 137,
    kMenuControlISOGlyph = 138,
};

extern UInt32 MenuEvent(const EventRecord *inEvent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMenuItemCommandID(MenuRef inMenu, SInt16 inItem, UInt32 inCommandID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMenuItemCommandID(MenuRef inMenu, SInt16 inItem, UInt32 *outCommandID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMenuItemModifiers(MenuRef inMenu, SInt16 inItem, UInt8 inModifiers) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMenuItemModifiers(MenuRef inMenu, SInt16 inItem, UInt8 *outModifiers) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMenuItemIconHandle(MenuRef inMenu, SInt16 inItem, UInt8 inIconType, Handle inIconHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMenuItemIconHandle(MenuRef inMenu, SInt16 inItem, UInt8 *outIconType, Handle *outIconHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMenuItemTextEncoding(MenuRef inMenu, SInt16 inItem, TextEncoding inScriptID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMenuItemTextEncoding(MenuRef inMenu, SInt16 inItem, TextEncoding *outScriptID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMenuItemHierarchicalID(MenuRef inMenu, SInt16 inItem, SInt16 inHierID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMenuItemHierarchicalID(MenuRef inMenu, SInt16 inItem, SInt16 *outHierID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMenuItemFontID(MenuRef inMenu, SInt16 inItem, SInt16 inFontID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMenuItemFontID(MenuRef inMenu, SInt16 inItem, SInt16 *outFontID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMenuItemRefCon(MenuRef inMenu, SInt16 inItem, UInt32 inRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMenuItemRefCon(MenuRef inMenu, SInt16 inItem, UInt32 *outRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetMenuItemKeyGlyph(MenuRef inMenu, SInt16 inItem, SInt16 inGlyph) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetMenuItemKeyGlyph(MenuRef inMenu, SInt16 inItem, SInt16 *outGlyph) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void EnableMenuItemIcon(MenuRef theMenu, UInt16 item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisableMenuItemIcon(MenuRef theMenu, UInt16 item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsMenuItemIconEnabled(MenuRef theMenu, UInt16 item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsMenuItemEnabled(MenuRef menu, UInt16 item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsMenuBarVisible(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ShowMenuBar(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HideMenuBar(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMenuFont(MenuRef menu, SInt16 *outFontID, UInt16 *outFontSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetMenuFont(MenuRef menu, SInt16 inFontID, UInt16 inFontSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean GetMenuExcludesMarkColumn(MenuRef menu) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetMenuExcludesMarkColumn(MenuRef menu, Boolean excludesMark) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMenuItemProperty(MenuRef menu, SInt16 item, OSType propertyCreator, OSType propertyTag, UInt32 bufferSize, UInt32 *actualSize, void *propertyBuffer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetMenuItemPropertySize(MenuRef menu, SInt16 item, OSType propertyCreator, OSType propertyTag, UInt32 *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetMenuItemProperty(MenuRef menu, SInt16 item, OSType propertyCreator, OSType propertyTag, UInt32 propertySize, void *propertyData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RemoveMenuItemProperty(MenuRef menu, SInt16 item, OSType propertyCreator, OSType propertyTag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus InsertMenuItemText(MenuRef menu, ConstStr255Param inString, UInt16 afterItem) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AppendMenuItemText(MenuRef menu, ConstStr255Param inString) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    hierMenu = -1,
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __MENUS__ */
