/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/DataBrowser*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __DATABROWSER__
#define __DATABROWSER__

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
#include <HIToolbox/Appearance.h>
#include <HIToolbox/CarbonEvents.h>
#include <HIToolbox/Controls.h>
#include <HIToolbox/Drag.h>
#include <HIToolbox/MacHelp.h>
#include <HIToolbox/Menus.h>
#if !defined(__has_include) || __has_include(<LaunchServices/LaunchServices.h>)
#include <LaunchServices/LaunchServices.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct DataBrowserPropertyDesc DataBrowserPropertyDesc;
typedef struct DataBrowserListViewHeaderDesc DataBrowserListViewHeaderDesc;
typedef struct DataBrowserListViewColumnDesc DataBrowserListViewColumnDesc;
typedef struct DataBrowserCallbacks DataBrowserCallbacks;
typedef struct DataBrowserCustomCallbacks DataBrowserCustomCallbacks;
typedef struct DataBrowserAccessibilityItemInfoV0 DataBrowserAccessibilityItemInfoV0;
typedef struct DataBrowserAccessibilityItemInfoV1 DataBrowserAccessibilityItemInfoV1;
typedef struct DataBrowserAccessibilityItemInfo DataBrowserAccessibilityItemInfo;

typedef OSType DataBrowserViewStyle;

enum {
    kDataBrowserNoView = 0x3F3F3F3F,
    kDataBrowserListView = 'lstv',
    kDataBrowserColumnView = 'clmv',
};

typedef UInt32 DataBrowserSelectionFlags;

enum {
    kDataBrowserDragSelect = 1 << 0,
    kDataBrowserSelectOnlyOne = 1 << 1,
    kDataBrowserResetSelection = 1 << 2,
    kDataBrowserCmdTogglesSelection = 1 << 3,
    kDataBrowserNoDisjointSelection = 1 << 4,
    kDataBrowserAlwaysExtendSelection = 1 << 5,
    kDataBrowserNeverEmptySelectionSet = 1 << 6,
};

typedef UInt16 DataBrowserSortOrder;

enum {
    kDataBrowserOrderUndefined = 0,
    kDataBrowserOrderIncreasing = 1,
    kDataBrowserOrderDecreasing = 2,
};

typedef UInt32 DataBrowserItemID;

enum {
    kDataBrowserNoItem = 0,
};

typedef UInt32 DataBrowserEditCommand;

enum {
    kDataBrowserEditMsgUndo = kHICommandUndo,
    kDataBrowserEditMsgRedo = kHICommandRedo,
    kDataBrowserEditMsgCut = kHICommandCut,
    kDataBrowserEditMsgCopy = kHICommandCopy,
    kDataBrowserEditMsgPaste = kHICommandPaste,
    kDataBrowserEditMsgClear = kHICommandClear,
    kDataBrowserEditMsgSelectAll = kHICommandSelectAll,
};

typedef UInt32 DataBrowserItemState;

enum {
    kDataBrowserItemNoState = 0,
    kDataBrowserItemIsSelected = 1 << 0,
    kDataBrowserContainerIsOpen = 1 << 1,
    kDataBrowserItemIsDragTarget = 1 << 2,
};

#define kDataBrowserItemAnyState ((DataBrowserItemState)0xFFFFFFFF)

typedef UInt8 DataBrowserRevealOptions;

enum {
    kDataBrowserRevealOnly = 0,
    kDataBrowserRevealAndCenterInView = 1 << 0,
    kDataBrowserRevealWithoutSelecting = 1 << 1,
};

typedef UInt32 DataBrowserSetOption;

enum {
    kDataBrowserItemsAdd = 0,
    kDataBrowserItemsAssign = 1,
    kDataBrowserItemsToggle = 2,
    kDataBrowserItemsRemove = 3,
};

typedef UInt32 DataBrowserSelectionAnchorDirection;

enum {
    kDataBrowserSelectionAnchorUp = 0,
    kDataBrowserSelectionAnchorDown = 1,
    kDataBrowserSelectionAnchorLeft = 2,
    kDataBrowserSelectionAnchorRight = 3,
};

typedef UInt32 DataBrowserItemNotification;

enum {
    kDataBrowserItemAdded = 1,
    kDataBrowserItemRemoved = 2,
    kDataBrowserEditStarted = 3,
    kDataBrowserEditStopped = 4,
    kDataBrowserItemSelected = 5,
    kDataBrowserItemDeselected = 6,
    kDataBrowserItemDoubleClicked = 7,
    kDataBrowserContainerOpened = 8,
    kDataBrowserContainerClosing = 9,
    kDataBrowserContainerClosed = 10,
    kDataBrowserContainerSorting = 11,
    kDataBrowserContainerSorted = 12,
    kDataBrowserUserStateChanged = 13,
    kDataBrowserSelectionSetChanged = 14,
    kDataBrowserTargetChanged = 15,
    kDataBrowserUserToggledContainer = 16,
};

typedef UInt32 DataBrowserPropertyID;

enum {
    kDataBrowserItemNoProperty = 0,
    kDataBrowserItemIsActiveProperty = 1,
    kDataBrowserItemIsSelectableProperty = 2,
    kDataBrowserItemIsEditableProperty = 3,
    kDataBrowserItemIsContainerProperty = 4,
    kDataBrowserContainerIsOpenableProperty = 5,
    kDataBrowserContainerIsClosableProperty = 6,
    kDataBrowserContainerIsSortableProperty = 7,
    kDataBrowserItemSelfIdentityProperty = 8,
    kDataBrowserContainerAliasIDProperty = 9,
    kDataBrowserColumnViewPreviewProperty = 10,
    kDataBrowserItemParentContainerProperty = 11,
};

typedef OSType DataBrowserPropertyType;

enum {
    kDataBrowserCustomType = 0x3F3F3F3F,
    kDataBrowserIconType = 'icnr',
    kDataBrowserTextType = 'text',
    kDataBrowserDateTimeType = 'date',
    kDataBrowserSliderType = 'sldr',
    kDataBrowserCheckboxType = 'chbx',
    kDataBrowserProgressBarType = 'prog',
    kDataBrowserRelevanceRankType = 'rank',
    kDataBrowserPopupMenuType = 'menu',
    kDataBrowserIconAndTextType = 'ticn',
};

typedef OSType DataBrowserPropertyPart;

enum {
    kDataBrowserPropertyEnclosingPart = 0,
    kDataBrowserPropertyContentPart = '----',
    kDataBrowserPropertyDisclosurePart = 'disc',
    kDataBrowserPropertyTextPart = kDataBrowserTextType,
    kDataBrowserPropertyIconPart = kDataBrowserIconType,
    kDataBrowserPropertySliderPart = kDataBrowserSliderType,
    kDataBrowserPropertyCheckboxPart = kDataBrowserCheckboxType,
    kDataBrowserPropertyProgressBarPart = kDataBrowserProgressBarType,
    kDataBrowserPropertyRelevanceRankPart = kDataBrowserRelevanceRankType,
};

typedef UInt32 DataBrowserPropertyFlags;

enum {
    kDataBrowserUniversalPropertyFlagsMask = 0xFF,
    kDataBrowserPropertyIsMutable = 1 << 0,
    kDataBrowserDefaultPropertyFlags = 0,
    kDataBrowserUniversalPropertyFlags = 0xFF,
    kDataBrowserPropertyIsEditable = 1 << 0,
    kDataBrowserPropertyFlagsOffset = 8,
    kDataBrowserPropertyFlagsMask = 0xFF << 8,
    kDataBrowserCheckboxTriState = 1 << 8,
    kDataBrowserDateTimeRelative = 1 << 8,
    kDataBrowserDateTimeDateOnly = 1 << 9,
    kDataBrowserDateTimeTimeOnly = 1 << 10,
    kDataBrowserDateTimeSecondsToo = 1 << 11,
    kDataBrowserSliderPlainThumb = 0,
    kDataBrowserSliderUpwardThumb = 1 << 8,
    kDataBrowserSliderDownwardThumb = 2 << 8,
    kDataBrowserDoNotTruncateText = 3 << 8,
    kDataBrowserTruncateTextAtEnd = 2 << 8,
    kDataBrowserTruncateTextMiddle = 0,
    kDataBrowserTruncateTextAtStart = 1 << 8,
    kDataBrowserPopupMenuButtonless = 1 << 8,
    kDataBrowserRelativeDateTime = 1 << 8,
    kDataBrowserViewSpecificFlagsOffset = 16,
    kDataBrowserViewSpecificFlagsMask = 0xFF << 16,
    kDataBrowserViewSpecificPropertyFlags = 0xFF << 16,
    kDataBrowserTableViewSelectionColumn = 1 << 16,
    kDataBrowserListViewSelectionColumn = 1 << 16,
    kDataBrowserListViewMovableColumn = 1 << 17,
    kDataBrowserListViewSortableColumn = 1 << 18,
    kDataBrowserListViewTypeSelectColumn = 1 << 16,
    kDataBrowserListViewNoGapForIconInHeaderButton = 1 << 19,
    kDataBrowserListViewDefaultColumnFlags = (1 << 17) | (1 << 18),
};

typedef UInt32 DataBrowserMetric;

enum {
    kDataBrowserMetricCellContentInset = 1,
    kDataBrowserMetricIconAndTextGap = 2,
    kDataBrowserMetricDisclosureColumnEdgeInset = 3,
    kDataBrowserMetricDisclosureTriangleAndContentGap = 4,
    kDataBrowserMetricDisclosureColumnPerDepthGap = 5,
    kDataBrowserMetricLast = 5,
};

enum {
    kDataBrowserAttributeNone = 0,
    kDataBrowserAttributeColumnViewResizeWindow = 1 << 0,
    kDataBrowserAttributeListViewAlternatingRowColors = 1 << 1,
    kDataBrowserAttributeListViewDrawColumnDividers = 1 << 2,
};

typedef UInt32 DataBrowserTableViewHiliteStyle;

enum {
    kDataBrowserTableViewMinimalHilite = 0,
    kDataBrowserTableViewFillHilite = 1,
};

typedef UInt32 DataBrowserTableViewRowIndex;

typedef UInt32 DataBrowserTableViewColumnIndex;

typedef DataBrowserPropertyID DataBrowserTableViewColumnID;

typedef void *DataBrowserItemDataRef;

typedef UInt32 DataBrowserDragFlags;

typedef SInt16 DataBrowserTrackingResult;

enum {
    kDataBrowserContentHit = 1,
    kDataBrowserNothingHit = 0,
    kDataBrowserStopTracking = -1,
};

struct DataBrowserPropertyDesc {
    DataBrowserPropertyID propertyID;
    DataBrowserPropertyType propertyType;
    DataBrowserPropertyFlags propertyFlags;
};

typedef DataBrowserPropertyDesc DataBrowserTableViewColumnDesc;

enum {
    kDataBrowserListViewLatestHeaderDesc = 0,
};

struct DataBrowserListViewHeaderDesc {
    UInt32 version;
    UInt16 minimumWidth;
    UInt16 maximumWidth;
    SInt16 titleOffset;
    CFStringRef titleString;
    DataBrowserSortOrder initialOrder;
    ControlFontStyleRec btnFontStyle;
    ControlButtonContentInfo btnContentInfo;
};

struct DataBrowserListViewColumnDesc {
    DataBrowserTableViewColumnDesc propertyDesc;
    DataBrowserListViewHeaderDesc headerBtnDesc;
};

typedef OSStatus (*DataBrowserItemDataProcPtr)(ControlRef browser, DataBrowserItemID item, DataBrowserPropertyID property, DataBrowserItemDataRef itemData, Boolean setValue);
typedef DataBrowserItemDataProcPtr DataBrowserItemDataUPP;
extern DataBrowserItemDataUPP NewDataBrowserItemDataUPP(DataBrowserItemDataProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserItemDataUPP(DataBrowserItemDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSStatus InvokeDataBrowserItemDataUPP(ControlRef browser, DataBrowserItemID item, DataBrowserPropertyID property, DataBrowserItemDataRef itemData, Boolean setValue, DataBrowserItemDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*DataBrowserItemCompareProcPtr)(ControlRef browser, DataBrowserItemID itemOne, DataBrowserItemID itemTwo, DataBrowserPropertyID sortProperty);
typedef DataBrowserItemCompareProcPtr DataBrowserItemCompareUPP;
extern DataBrowserItemCompareUPP NewDataBrowserItemCompareUPP(DataBrowserItemCompareProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserItemCompareUPP(DataBrowserItemCompareUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeDataBrowserItemCompareUPP(ControlRef browser, DataBrowserItemID itemOne, DataBrowserItemID itemTwo, DataBrowserPropertyID sortProperty, DataBrowserItemCompareUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*DataBrowserItemNotificationWithItemProcPtr)(ControlRef browser, DataBrowserItemID item, DataBrowserItemNotification message, DataBrowserItemDataRef itemData);
typedef DataBrowserItemNotificationWithItemProcPtr DataBrowserItemNotificationWithItemUPP;
extern DataBrowserItemNotificationWithItemUPP NewDataBrowserItemNotificationWithItemUPP(DataBrowserItemNotificationWithItemProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern void DisposeDataBrowserItemNotificationWithItemUPP(DataBrowserItemNotificationWithItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern void InvokeDataBrowserItemNotificationWithItemUPP(ControlRef browser, DataBrowserItemID item, DataBrowserItemNotification message, DataBrowserItemDataRef itemData, DataBrowserItemNotificationWithItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

typedef void (*DataBrowserItemNotificationProcPtr)(ControlRef browser, DataBrowserItemID item, DataBrowserItemNotification message);
typedef DataBrowserItemNotificationProcPtr DataBrowserItemNotificationUPP;
extern DataBrowserItemNotificationUPP NewDataBrowserItemNotificationUPP(DataBrowserItemNotificationProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserItemNotificationUPP(DataBrowserItemNotificationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDataBrowserItemNotificationUPP(ControlRef browser, DataBrowserItemID item, DataBrowserItemNotification message, DataBrowserItemNotificationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*DataBrowserAddDragItemProcPtr)(ControlRef browser, DragReference theDrag, DataBrowserItemID item, ItemReference *itemRef);
typedef DataBrowserAddDragItemProcPtr DataBrowserAddDragItemUPP;
extern DataBrowserAddDragItemUPP NewDataBrowserAddDragItemUPP(DataBrowserAddDragItemProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserAddDragItemUPP(DataBrowserAddDragItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeDataBrowserAddDragItemUPP(ControlRef browser, DragReference theDrag, DataBrowserItemID item, ItemReference *itemRef, DataBrowserAddDragItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*DataBrowserAcceptDragProcPtr)(ControlRef browser, DragReference theDrag, DataBrowserItemID item);
typedef DataBrowserAcceptDragProcPtr DataBrowserAcceptDragUPP;
extern DataBrowserAcceptDragUPP NewDataBrowserAcceptDragUPP(DataBrowserAcceptDragProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserAcceptDragUPP(DataBrowserAcceptDragUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeDataBrowserAcceptDragUPP(ControlRef browser, DragReference theDrag, DataBrowserItemID item, DataBrowserAcceptDragUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*DataBrowserReceiveDragProcPtr)(ControlRef browser, DragReference theDrag, DataBrowserItemID item);
typedef DataBrowserReceiveDragProcPtr DataBrowserReceiveDragUPP;
extern DataBrowserReceiveDragUPP NewDataBrowserReceiveDragUPP(DataBrowserReceiveDragProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserReceiveDragUPP(DataBrowserReceiveDragUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeDataBrowserReceiveDragUPP(ControlRef browser, DragReference theDrag, DataBrowserItemID item, DataBrowserReceiveDragUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*DataBrowserPostProcessDragProcPtr)(ControlRef browser, DragReference theDrag, OSStatus trackDragResult);
typedef DataBrowserPostProcessDragProcPtr DataBrowserPostProcessDragUPP;
extern DataBrowserPostProcessDragUPP NewDataBrowserPostProcessDragUPP(DataBrowserPostProcessDragProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserPostProcessDragUPP(DataBrowserPostProcessDragUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDataBrowserPostProcessDragUPP(ControlRef browser, DragReference theDrag, OSStatus trackDragResult, DataBrowserPostProcessDragUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*DataBrowserGetContextualMenuProcPtr)(ControlRef browser, MenuRef *menu, UInt32 *helpType, CFStringRef *helpItemString, AEDesc *selection);
typedef DataBrowserGetContextualMenuProcPtr DataBrowserGetContextualMenuUPP;
extern DataBrowserGetContextualMenuUPP NewDataBrowserGetContextualMenuUPP(DataBrowserGetContextualMenuProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserGetContextualMenuUPP(DataBrowserGetContextualMenuUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDataBrowserGetContextualMenuUPP(ControlRef browser, MenuRef *menu, UInt32 *helpType, CFStringRef *helpItemString, AEDesc *selection, DataBrowserGetContextualMenuUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*DataBrowserSelectContextualMenuProcPtr)(ControlRef browser, MenuRef menu, UInt32 selectionType, SInt16 menuID, MenuItemIndex menuItem);
typedef DataBrowserSelectContextualMenuProcPtr DataBrowserSelectContextualMenuUPP;
extern DataBrowserSelectContextualMenuUPP NewDataBrowserSelectContextualMenuUPP(DataBrowserSelectContextualMenuProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserSelectContextualMenuUPP(DataBrowserSelectContextualMenuUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDataBrowserSelectContextualMenuUPP(ControlRef browser, MenuRef menu, UInt32 selectionType, SInt16 menuID, MenuItemIndex menuItem, DataBrowserSelectContextualMenuUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*DataBrowserItemHelpContentProcPtr)(ControlRef browser, DataBrowserItemID item, DataBrowserPropertyID property, HMContentRequest inRequest, HMContentProvidedType *outContentProvided, HMHelpContentPtr ioHelpContent);
typedef DataBrowserItemHelpContentProcPtr DataBrowserItemHelpContentUPP;
extern DataBrowserItemHelpContentUPP NewDataBrowserItemHelpContentUPP(DataBrowserItemHelpContentProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserItemHelpContentUPP(DataBrowserItemHelpContentUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDataBrowserItemHelpContentUPP(ControlRef browser, DataBrowserItemID item, DataBrowserPropertyID property, HMContentRequest inRequest, HMContentProvidedType *outContentProvided, HMHelpContentPtr ioHelpContent, DataBrowserItemHelpContentUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*DataBrowserDrawItemProcPtr)(ControlRef browser, DataBrowserItemID item, DataBrowserPropertyID property, DataBrowserItemState itemState, const Rect *theRect, SInt16 gdDepth, Boolean colorDevice);
typedef DataBrowserDrawItemProcPtr DataBrowserDrawItemUPP;
extern DataBrowserDrawItemUPP NewDataBrowserDrawItemUPP(DataBrowserDrawItemProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserDrawItemUPP(DataBrowserDrawItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDataBrowserDrawItemUPP(ControlRef browser, DataBrowserItemID item, DataBrowserPropertyID property, DataBrowserItemState itemState, const Rect *theRect, SInt16 gdDepth, Boolean colorDevice, DataBrowserDrawItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*DataBrowserEditItemProcPtr)(ControlRef browser, DataBrowserItemID item, DataBrowserPropertyID property, CFStringRef theString, Rect *maxEditTextRect, Boolean *shrinkToFit);
typedef DataBrowserEditItemProcPtr DataBrowserEditItemUPP;
extern DataBrowserEditItemUPP NewDataBrowserEditItemUPP(DataBrowserEditItemProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserEditItemUPP(DataBrowserEditItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeDataBrowserEditItemUPP(ControlRef browser, DataBrowserItemID item, DataBrowserPropertyID property, CFStringRef theString, Rect *maxEditTextRect, Boolean *shrinkToFit, DataBrowserEditItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*DataBrowserHitTestProcPtr)(ControlRef browser, DataBrowserItemID itemID, DataBrowserPropertyID property, const Rect *theRect, const Rect *mouseRect);
typedef DataBrowserHitTestProcPtr DataBrowserHitTestUPP;
extern DataBrowserHitTestUPP NewDataBrowserHitTestUPP(DataBrowserHitTestProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserHitTestUPP(DataBrowserHitTestUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeDataBrowserHitTestUPP(ControlRef browser, DataBrowserItemID itemID, DataBrowserPropertyID property, const Rect *theRect, const Rect *mouseRect, DataBrowserHitTestUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef DataBrowserTrackingResult (*DataBrowserTrackingProcPtr)(ControlRef browser, DataBrowserItemID itemID, DataBrowserPropertyID property, const Rect *theRect, Point startPt, EventModifiers modifiers);
typedef DataBrowserTrackingProcPtr DataBrowserTrackingUPP;
extern DataBrowserTrackingUPP NewDataBrowserTrackingUPP(DataBrowserTrackingProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserTrackingUPP(DataBrowserTrackingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern DataBrowserTrackingResult InvokeDataBrowserTrackingUPP(ControlRef browser, DataBrowserItemID itemID, DataBrowserPropertyID property, const Rect *theRect, Point startPt, EventModifiers modifiers, DataBrowserTrackingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*DataBrowserItemDragRgnProcPtr)(ControlRef browser, DataBrowserItemID itemID, DataBrowserPropertyID property, const Rect *theRect, RgnHandle dragRgn);
typedef DataBrowserItemDragRgnProcPtr DataBrowserItemDragRgnUPP;
extern DataBrowserItemDragRgnUPP NewDataBrowserItemDragRgnUPP(DataBrowserItemDragRgnProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserItemDragRgnUPP(DataBrowserItemDragRgnUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDataBrowserItemDragRgnUPP(ControlRef browser, DataBrowserItemID itemID, DataBrowserPropertyID property, const Rect *theRect, RgnHandle dragRgn, DataBrowserItemDragRgnUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef DataBrowserDragFlags (*DataBrowserItemAcceptDragProcPtr)(ControlRef browser, DataBrowserItemID itemID, DataBrowserPropertyID property, const Rect *theRect, DragReference theDrag);
typedef DataBrowserItemAcceptDragProcPtr DataBrowserItemAcceptDragUPP;
extern DataBrowserItemAcceptDragUPP NewDataBrowserItemAcceptDragUPP(DataBrowserItemAcceptDragProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserItemAcceptDragUPP(DataBrowserItemAcceptDragUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern DataBrowserDragFlags InvokeDataBrowserItemAcceptDragUPP(ControlRef browser, DataBrowserItemID itemID, DataBrowserPropertyID property, const Rect *theRect, DragReference theDrag, DataBrowserItemAcceptDragUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*DataBrowserItemReceiveDragProcPtr)(ControlRef browser, DataBrowserItemID itemID, DataBrowserPropertyID property, DataBrowserDragFlags dragFlags, DragReference theDrag);
typedef DataBrowserItemReceiveDragProcPtr DataBrowserItemReceiveDragUPP;
extern DataBrowserItemReceiveDragUPP NewDataBrowserItemReceiveDragUPP(DataBrowserItemReceiveDragProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserItemReceiveDragUPP(DataBrowserItemReceiveDragUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeDataBrowserItemReceiveDragUPP(ControlRef browser, DataBrowserItemID itemID, DataBrowserPropertyID property, DataBrowserDragFlags dragFlags, DragReference theDrag, DataBrowserItemReceiveDragUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*DataBrowserItemProcPtr)(DataBrowserItemID item, DataBrowserItemState state, void *clientData);
typedef DataBrowserItemProcPtr DataBrowserItemUPP;
extern DataBrowserItemUPP NewDataBrowserItemUPP(DataBrowserItemProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDataBrowserItemUPP(DataBrowserItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDataBrowserItemUPP(DataBrowserItemID item, DataBrowserItemState state, void *clientData, DataBrowserItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kDataBrowserLatestCallbacks = 0,
    kDataBrowserLatestCustomCallbacks = 0,
};

struct DataBrowserCallbacks {
    UInt32 version;
    union {
        struct {
            DataBrowserItemDataUPP itemDataCallback;
            DataBrowserItemCompareUPP itemCompareCallback;
            DataBrowserItemNotificationUPP itemNotificationCallback;
            DataBrowserAddDragItemUPP addDragItemCallback;
            DataBrowserAcceptDragUPP acceptDragCallback;
            DataBrowserReceiveDragUPP receiveDragCallback;
            DataBrowserPostProcessDragUPP postProcessDragCallback;
            DataBrowserItemHelpContentUPP itemHelpContentCallback;
            DataBrowserGetContextualMenuUPP getContextualMenuCallback;
            DataBrowserSelectContextualMenuUPP selectContextualMenuCallback;
        } v1;
    } u;
};

struct DataBrowserCustomCallbacks {
    UInt32 version;
    union {
        struct {
            DataBrowserDrawItemUPP drawItemCallback;
            DataBrowserEditItemUPP editTextCallback;
            DataBrowserHitTestUPP hitTestCallback;
            DataBrowserTrackingUPP trackingCallback;
            DataBrowserItemDragRgnUPP dragRegionCallback;
            DataBrowserItemAcceptDragUPP acceptDragCallback;
            DataBrowserItemReceiveDragUPP receiveDragCallback;
        } v1;
    } u;
};

extern DataBrowserItemCompareUPP NewDataBrowserCompareUPP(DataBrowserItemCompareProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeDataBrowserCompareUPP(DataBrowserItemCompareUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean InvokeDataBrowserCompareUPP(ControlRef browser, DataBrowserItemID itemOne, DataBrowserItemID itemTwo, DataBrowserPropertyID sortProperty, DataBrowserItemCompareUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DataBrowserItemDataUPP NewDataBrowserGetSetItemDataUPP(DataBrowserItemDataProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeDataBrowserGetSetItemDataUPP(DataBrowserItemDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus InvokeDataBrowserGetSetItemDataUPP(ControlRef browser, DataBrowserItemID item, DataBrowserPropertyID property, DataBrowserItemDataRef itemData, Boolean setValue, DataBrowserItemDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DataBrowserItemHelpContentUPP NewDataBrowserGetHelpContentUPP(DataBrowserItemHelpContentProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeDataBrowserGetHelpContentUPP(DataBrowserItemHelpContentUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InvokeDataBrowserGetHelpContentUPP(ControlRef browser, DataBrowserItemID item, DataBrowserPropertyID property, HMContentRequest inRequest, HMContentProvidedType *outContentProvided, HMHelpContentPtr ioHelpContent, DataBrowserItemHelpContentUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DataBrowserDrawItemUPP NewDataBrowserCustomDrawUPP(DataBrowserDrawItemProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeDataBrowserCustomDrawUPP(DataBrowserDrawItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InvokeDataBrowserCustomDrawUPP(ControlRef browser, DataBrowserItemID item, DataBrowserPropertyID property, DataBrowserItemState itemState, const Rect *theRect, SInt16 gdDepth, Boolean colorDevice, DataBrowserDrawItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DataBrowserEditItemUPP NewDataBrowserCustomEditUPP(DataBrowserEditItemProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeDataBrowserCustomEditUPP(DataBrowserEditItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean InvokeDataBrowserCustomEditUPP(ControlRef browser, DataBrowserItemID item, DataBrowserPropertyID property, CFStringRef theString, Rect *maxEditTextRect, Boolean *shrinkToFit, DataBrowserEditItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DataBrowserHitTestUPP NewDataBrowserCustomHitTestUPP(DataBrowserHitTestProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeDataBrowserCustomHitTestUPP(DataBrowserHitTestUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean InvokeDataBrowserCustomHitTestUPP(ControlRef browser, DataBrowserItemID itemID, DataBrowserPropertyID property, const Rect *theRect, const Rect *mouseRect, DataBrowserHitTestUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DataBrowserTrackingUPP NewDataBrowserCustomTrackingUPP(DataBrowserTrackingProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeDataBrowserCustomTrackingUPP(DataBrowserTrackingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DataBrowserTrackingResult InvokeDataBrowserCustomTrackingUPP(ControlRef browser, DataBrowserItemID itemID, DataBrowserPropertyID property, const Rect *theRect, Point startPt, EventModifiers modifiers, DataBrowserTrackingUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DataBrowserItemDragRgnUPP NewDataBrowserCustomDragRgnUPP(DataBrowserItemDragRgnProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeDataBrowserCustomDragRgnUPP(DataBrowserItemDragRgnUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void InvokeDataBrowserCustomDragRgnUPP(ControlRef browser, DataBrowserItemID itemID, DataBrowserPropertyID property, const Rect *theRect, RgnHandle dragRgn, DataBrowserItemDragRgnUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DataBrowserItemAcceptDragUPP NewDataBrowserCustomAcceptDragUPP(DataBrowserItemAcceptDragProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeDataBrowserCustomAcceptDragUPP(DataBrowserItemAcceptDragUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DataBrowserDragFlags InvokeDataBrowserCustomAcceptDragUPP(ControlRef browser, DataBrowserItemID itemID, DataBrowserPropertyID property, const Rect *theRect, DragReference theDrag, DataBrowserItemAcceptDragUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DataBrowserItemReceiveDragUPP NewDataBrowserCustomReceiveDragUPP(DataBrowserItemReceiveDragProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeDataBrowserCustomReceiveDragUPP(DataBrowserItemReceiveDragUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean InvokeDataBrowserCustomReceiveDragUPP(ControlRef browser, DataBrowserItemID itemID, DataBrowserPropertyID property, DataBrowserDragFlags dragFlags, DragReference theDrag, DataBrowserItemReceiveDragUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern DataBrowserItemNotificationUPP New_DataBrowserItemNotificationUPP(DataBrowserItemNotificationProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void Dispose_DataBrowserItemNotificationUPP(DataBrowserItemNotificationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void Invoke_DataBrowserItemNotificationUPP(ControlRef browser, DataBrowserItemID item, DataBrowserItemNotification message, DataBrowserItemNotificationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateDataBrowserControl(WindowRef window, const Rect *boundsRect, DataBrowserViewStyle style, ControlRef *outControl) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserViewStyle(ControlRef browser, DataBrowserViewStyle *style) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserViewStyle(ControlRef browser, DataBrowserViewStyle style) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus DataBrowserChangeAttributes(ControlRef inDataBrowser, OptionBits inAttributesToSet, OptionBits inAttributesToClear) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus DataBrowserGetAttributes(ControlRef inDataBrowser, OptionBits *outAttributes) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus DataBrowserSetMetric(ControlRef inDataBrowser, DataBrowserMetric inMetric, Boolean inUseDefaultValue, float inValue) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus DataBrowserGetMetric(ControlRef inDataBrowser, DataBrowserMetric inMetric, Boolean *outUsingDefaultValue, float *outValue) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus AddDataBrowserItems(ControlRef browser, DataBrowserItemID container, UInt32 numItems, const DataBrowserItemID *items, DataBrowserPropertyID preSortProperty) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RemoveDataBrowserItems(ControlRef browser, DataBrowserItemID container, UInt32 numItems, const DataBrowserItemID *items, DataBrowserPropertyID preSortProperty) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus UpdateDataBrowserItems(ControlRef browser, DataBrowserItemID container, UInt32 numItems, const DataBrowserItemID *items, DataBrowserPropertyID preSortProperty, DataBrowserPropertyID propertyID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean EnableDataBrowserEditCommand(ControlRef browser, DataBrowserEditCommand command) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ExecuteDataBrowserEditCommand(ControlRef browser, DataBrowserEditCommand command) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserSelectionAnchor(ControlRef browser, DataBrowserItemID *first, DataBrowserItemID *last) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus MoveDataBrowserSelectionAnchor(ControlRef browser, DataBrowserSelectionAnchorDirection direction, Boolean extendSelection) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus OpenDataBrowserContainer(ControlRef browser, DataBrowserItemID container) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CloseDataBrowserContainer(ControlRef browser, DataBrowserItemID container) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SortDataBrowserContainer(ControlRef browser, DataBrowserItemID container, Boolean sortChildren) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItems(ControlRef browser, DataBrowserItemID container, Boolean recurse, DataBrowserItemState state, Handle items) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemCount(ControlRef browser, DataBrowserItemID container, Boolean recurse, DataBrowserItemState state, UInt32 *numItems) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus ForEachDataBrowserItem(ControlRef browser, DataBrowserItemID container, Boolean recurse, DataBrowserItemState state, DataBrowserItemUPP callback, void *clientData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsDataBrowserItemSelected(ControlRef browser, DataBrowserItemID item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemState(ControlRef browser, DataBrowserItemID item, DataBrowserItemState *state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RevealDataBrowserItem(ControlRef browser, DataBrowserItemID item, DataBrowserPropertyID propertyID, DataBrowserRevealOptions options) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserSelectedItems(ControlRef browser, UInt32 numItems, const DataBrowserItemID *items, DataBrowserSetOption operation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserUserState(ControlRef browser, CFDataRef stateInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserUserState(ControlRef browser, CFDataRef *stateInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserActiveItems(ControlRef browser, Boolean active) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserActiveItems(ControlRef browser, Boolean *active) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserScrollBarInset(ControlRef browser, Rect *insetRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserScrollBarInset(ControlRef browser, Rect *insetRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserTarget(ControlRef browser, DataBrowserItemID target) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserTarget(ControlRef browser, DataBrowserItemID *target) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserSortOrder(ControlRef browser, DataBrowserSortOrder order) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserSortOrder(ControlRef browser, DataBrowserSortOrder *order) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserScrollPosition(ControlRef browser, UInt32 top, UInt32 left) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserScrollPosition(ControlRef browser, UInt32 *top, UInt32 *left) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserHasScrollBars(ControlRef browser, Boolean horiz, Boolean vert) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserHasScrollBars(ControlRef browser, Boolean *horiz, Boolean *vert) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserSortProperty(ControlRef browser, DataBrowserPropertyID property) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserSortProperty(ControlRef browser, DataBrowserPropertyID *property) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserSelectionFlags(ControlRef browser, DataBrowserSelectionFlags selectionFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserSelectionFlags(ControlRef browser, DataBrowserSelectionFlags *selectionFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserPropertyFlags(ControlRef browser, DataBrowserPropertyID property, DataBrowserPropertyFlags flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserPropertyFlags(ControlRef browser, DataBrowserPropertyID property, DataBrowserPropertyFlags *flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserEditItem(ControlRef browser, DataBrowserItemID item, DataBrowserPropertyID property) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserEditItem(ControlRef browser, DataBrowserItemID *item, DataBrowserPropertyID *property) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserTableViewHiliteStyle(ControlRef browser, DataBrowserTableViewHiliteStyle hiliteStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserTableViewHiliteStyle(ControlRef browser, DataBrowserTableViewHiliteStyle *hiliteStyle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserTableViewRowHeight(ControlRef browser, UInt16 height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserTableViewRowHeight(ControlRef browser, UInt16 *height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserTableViewColumnWidth(ControlRef browser, UInt16 width) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserTableViewColumnWidth(ControlRef browser, UInt16 *width) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserTableViewItemRowHeight(ControlRef browser, DataBrowserItemID item, UInt16 height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserTableViewItemRowHeight(ControlRef browser, DataBrowserItemID item, UInt16 *height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserTableViewNamedColumnWidth(ControlRef browser, DataBrowserTableViewColumnID column, UInt16 width) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserTableViewNamedColumnWidth(ControlRef browser, DataBrowserTableViewColumnID column, UInt16 *width) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserTableViewGeometry(ControlRef browser, Boolean variableWidthColumns, Boolean variableHeightRows) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserTableViewGeometry(ControlRef browser, Boolean *variableWidthColumns, Boolean *variableHeightRows) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserTableViewItemRow(ControlRef browser, DataBrowserItemID item, DataBrowserTableViewRowIndex row) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserTableViewItemRow(ControlRef browser, DataBrowserItemID item, DataBrowserTableViewRowIndex *row) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserTableViewColumnPosition(ControlRef browser, DataBrowserTableViewColumnID column, DataBrowserTableViewColumnIndex position) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserTableViewColumnPosition(ControlRef browser, DataBrowserTableViewColumnID column, DataBrowserTableViewColumnIndex *position) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserListViewHeaderBtnHeight(ControlRef browser, UInt16 height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserListViewHeaderBtnHeight(ControlRef browser, UInt16 *height) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserListViewUsePlainBackground(ControlRef browser, Boolean usePlainBackground) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserListViewUsePlainBackground(ControlRef browser, Boolean *usePlainBackground) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserListViewDisclosureColumn(ControlRef browser, DataBrowserTableViewColumnID column, Boolean expandableRows) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserListViewDisclosureColumn(ControlRef browser, DataBrowserTableViewColumnID *column, Boolean *expandableRows) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserListViewHeaderDesc(ControlRef browser, DataBrowserTableViewColumnID column, DataBrowserListViewHeaderDesc *desc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus GetDataBrowserListViewHeaderDesc(ControlRef browser, DataBrowserTableViewColumnID column, DataBrowserListViewHeaderDesc *desc) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus SetDataBrowserColumnViewDisplayType(ControlRef browser, DataBrowserPropertyType propertyType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserColumnViewDisplayType(ControlRef browser, DataBrowserPropertyType *propertyType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserCallbacks(ControlRef browser, const DataBrowserCallbacks *callbacks) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserCallbacks(ControlRef browser, DataBrowserCallbacks *callbacks) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserCustomCallbacks(ControlRef browser, const DataBrowserCustomCallbacks *callbacks) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserCustomCallbacks(ControlRef browser, DataBrowserCustomCallbacks *callbacks) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserEditText(ControlRef browser, CFStringRef text) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CopyDataBrowserEditText(ControlRef browser, CFStringRef *text) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserEditText(ControlRef browser, CFMutableStringRef text) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemPartBounds(ControlRef browser, DataBrowserItemID item, DataBrowserPropertyID property, DataBrowserPropertyPart part, Rect *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus InitDataBrowserCallbacks(DataBrowserCallbacks *callbacks) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus InitDataBrowserCustomCallbacks(DataBrowserCustomCallbacks *callbacks) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RemoveDataBrowserTableViewColumn(ControlRef browser, DataBrowserTableViewColumnID column) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserTableViewColumnCount(ControlRef browser, UInt32 *numColumns) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserTableViewItemID(ControlRef browser, DataBrowserTableViewRowIndex row, DataBrowserItemID *item) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserTableViewColumnProperty(ControlRef browser, DataBrowserTableViewColumnIndex column, DataBrowserTableViewColumnID *property) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AutoSizeDataBrowserListViewColumns(ControlRef browser) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus AddDataBrowserListViewColumn(ControlRef browser, DataBrowserListViewColumnDesc *columnDesc, DataBrowserTableViewColumnIndex position) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserColumnViewPath(ControlRef browser, Handle path) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserColumnViewPathLength(ControlRef browser, UInt32 *pathLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserColumnViewPath(ControlRef browser, UInt32 length, const DataBrowserItemID *path) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserItemDataIcon(DataBrowserItemDataRef itemData, IconRef theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemDataIcon(DataBrowserItemDataRef itemData, IconRef *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserItemDataText(DataBrowserItemDataRef itemData, CFStringRef theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemDataText(DataBrowserItemDataRef itemData, CFStringRef *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserItemDataValue(DataBrowserItemDataRef itemData, SInt32 theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemDataValue(DataBrowserItemDataRef itemData, SInt32 *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserItemDataMinimum(DataBrowserItemDataRef itemData, SInt32 theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemDataMinimum(DataBrowserItemDataRef itemData, SInt32 *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserItemDataMaximum(DataBrowserItemDataRef itemData, SInt32 theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemDataMaximum(DataBrowserItemDataRef itemData, SInt32 *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserItemDataBooleanValue(DataBrowserItemDataRef itemData, Boolean theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemDataBooleanValue(DataBrowserItemDataRef itemData, Boolean *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserItemDataMenuRef(DataBrowserItemDataRef itemData, MenuRef theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemDataMenuRef(DataBrowserItemDataRef itemData, MenuRef *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserItemDataRGBColor(DataBrowserItemDataRef itemData, const RGBColor *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemDataRGBColor(DataBrowserItemDataRef itemData, RGBColor *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserItemDataDrawState(DataBrowserItemDataRef itemData, ThemeDrawState theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemDataDrawState(DataBrowserItemDataRef itemData, ThemeDrawState *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserItemDataButtonValue(DataBrowserItemDataRef itemData, ThemeButtonValue theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemDataButtonValue(DataBrowserItemDataRef itemData, ThemeButtonValue *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserItemDataIconTransform(DataBrowserItemDataRef itemData, IconTransformType theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemDataIconTransform(DataBrowserItemDataRef itemData, IconTransformType *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserItemDataDateTime(DataBrowserItemDataRef itemData, long theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemDataDateTime(DataBrowserItemDataRef itemData, long *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserItemDataLongDateTime(DataBrowserItemDataRef itemData, const LongDateTime *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemDataLongDateTime(DataBrowserItemDataRef itemData, LongDateTime *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus SetDataBrowserItemDataItemID(DataBrowserItemDataRef itemData, DataBrowserItemID theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemDataItemID(DataBrowserItemDataRef itemData, DataBrowserItemID *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus GetDataBrowserItemDataProperty(DataBrowserItemDataRef itemData, DataBrowserPropertyID *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct DataBrowserAccessibilityItemInfoV0 {
    DataBrowserItemID container;
    DataBrowserPropertyID columnProperty;
    DataBrowserItemID item;
    DataBrowserPropertyID itemProperty;
};

struct DataBrowserAccessibilityItemInfoV1 {
    DataBrowserItemID container;
    DataBrowserPropertyID columnProperty;
    DataBrowserItemID item;
    DataBrowserPropertyID itemProperty;
    DataBrowserTableViewRowIndex rowIndex;
    DataBrowserTableViewColumnIndex columnIndex;
};

struct DataBrowserAccessibilityItemInfo {
    UInt32 version;
    union {
        DataBrowserAccessibilityItemInfoV0 v0;
        DataBrowserAccessibilityItemInfoV1 v1;
    } u;
};

extern AXUIElementRef AXUIElementCreateWithDataBrowserAndItemInfo(ControlRef inDataBrowser, const DataBrowserAccessibilityItemInfo *inInfo) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

extern OSStatus AXUIElementGetDataBrowserItemInfo(AXUIElementRef inElement, ControlRef inDataBrowser, UInt32 inDesiredInfoVersion, DataBrowserAccessibilityItemInfo *outInfo) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1010
extern OSStatus SetDataBrowserItemDataMenu(DataBrowserItemDataRef itemData, MenuRef theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1010
extern OSStatus GetDataBrowserItemDataMenu(DataBrowserItemDataRef itemData, MenuRef *theData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __DATABROWSER__ */
