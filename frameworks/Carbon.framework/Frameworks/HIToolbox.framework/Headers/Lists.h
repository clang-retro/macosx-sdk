/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/Lists*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __LISTS__
#define __LISTS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/Controls.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct ListDefSpec ListDefSpec;
typedef struct ListRec ListRec;

typedef ListRec *ListPtr;

typedef ListPtr *ListHandle;

typedef ListHandle ListRef;

typedef Rect ListBounds;

typedef UInt32 ListDefType;

enum {
    kListDefProcPtr = 0,
    kListDefUserProcType = 0,
    kListDefStandardTextType = 1,
    kListDefStandardIconType = 2,
};

typedef Point Cell;

typedef void (*ListDefProcPtr)(SInt16 lMessage, Boolean lSelect, Rect *lRect, Cell lCell, SInt16 lDataOffset, SInt16 lDataLen, ListHandle lHandle);
typedef ListDefProcPtr ListDefUPP;
extern ListDefUPP NewListDefUPP(ListDefProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeListDefUPP(ListDefUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeListDefUPP(SInt16 lMessage, Boolean lSelect, Rect *lRect, Cell lCell, SInt16 lDataOffset, SInt16 lDataLen, ListHandle lHandle, ListDefUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct ListDefSpec {
    ListDefType defType;
    union {
        ListDefUPP userProc;
    } u;
};

typedef ListDefSpec *ListDefSpecPtr;

typedef short (*ListSearchProcPtr)(Ptr aPtr, Ptr bPtr, short aLen, short bLen);
typedef ListSearchProcPtr ListSearchUPP;
extern ListSearchUPP NewListSearchUPP(ListSearchProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeListSearchUPP(ListSearchUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern short InvokeListSearchUPP(Ptr aPtr, Ptr bPtr, short aLen, short bLen, ListSearchUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus CreateCustomList(const Rect *rView, const ListBounds *dataBounds, Point cellSize, const ListDefSpec *theSpec, WindowRef theWindow, Boolean drawIt, Boolean hasGrow, Boolean scrollHoriz, Boolean scrollVert, ListHandle *outList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus RegisterListDefinition(SInt16 inResID, ListDefSpecPtr inDefSpec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Rect * GetListViewBounds(ListHandle list, Rect *view) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CGrafPtr GetListPort(ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Point * GetListCellIndent(ListHandle list, Point *indent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Point * GetListCellSize(ListHandle list, Point *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ListBounds * GetListVisibleCells(ListHandle list, ListBounds *visible) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ControlRef GetListVerticalScrollBar(ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ControlRef GetListHorizontalScrollBar(ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean GetListActive(ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetListClickTime(ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Point * GetListClickLocation(ListHandle list, Point *click) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Point * GetListMouseLocation(ListHandle list, Point *mouse) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*ListClickLoopProcPtr)(void);
typedef ListClickLoopProcPtr ListClickLoopUPP;
extern ListClickLoopUPP NewListClickLoopUPP(ListClickLoopProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeListClickLoopUPP(ListClickLoopUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeListClickLoopUPP(ListClickLoopUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ListClickLoopUPP GetListClickLoop(ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetListRefCon(ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle GetListDefinition(ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle GetListUserHandle(ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ListBounds * GetListDataBounds(ListHandle list, ListBounds *bounds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Byte DataArray[32001];

typedef DataArray *DataPtr;

typedef DataPtr *DataHandle;

extern DataHandle GetListDataHandle(ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OptionBits GetListFlags(ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OptionBits GetListSelectionFlags(ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetListViewBounds(ListHandle list, const Rect *view) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetListPort(ListHandle list, CGrafPtr port) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetListCellIndent(ListHandle list, Point *indent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetListClickTime(ListHandle list, SInt32 time) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetListClickLoop(ListHandle list, ListClickLoopUPP clickLoop) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetListLastClick(ListHandle list, Cell *lastClick) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetListRefCon(ListHandle list, SInt32 refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetListUserHandle(ListHandle list, Handle userHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetListFlags(ListHandle list, OptionBits listFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetListSelectionFlags(ListHandle list, OptionBits selectionFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct ListRec {
    Rect rView;
    GrafPtr port;
    Point indent;
    Point cellSize;
    Rect visible;
    ControlHandle vScroll;
    ControlHandle hScroll;
    SignedByte selFlags;
    Boolean lActive;
    SignedByte lReserved;
    SignedByte listFlags;
#if __LP64__
    long clikTime;
#else
    SInt32 clikTime;
#endif
    Point clikLoc;
    Point mouseLoc;
    ListClickLoopUPP lClikLoop;
    Cell lastClick;
#if __LP64__
    long refCon;
#else
    SInt32 refCon;
#endif
    Handle listDefProc;
    Handle userHandle;
    Rect dataBounds;
    DataHandle cells;
    SInt16 maxIndex;
    SInt16 cellArray[1];
};

enum {
    lGrowBox = 32,
    lMysteryFlags = 20,
    lDrawingModeOff = 8,
    lDoVAutoscroll = 2,
    lDoHAutoscroll = 1,
};

enum {
    lOnlyOne = -128,
    lExtendDrag = 64,
    lNoDisjoint = 32,
};

enum {
    lNoExtend = 16,
    lNoRect = 8,
    lUseSense = 4,
    lNoNilHilite = 2,
};

enum {
    lInitMsg = 0,
    lDrawMsg = 1,
    lHiliteMsg = 2,
    lCloseMsg = 3,
};

extern void LGetCellDataLocation(SInt16 *offsetp, SInt16 *lenp, Cell cell, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean LNextCell(Boolean hnext, Boolean vnext, Cell *cellp, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LRect(Rect *cellrect, Cell cell, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean LSearch(Ptr dp, SInt16 dl, Ptr proc, Cell *cellp, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LSize(SInt16 width, SInt16 height, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LAddColumn(SInt16 count, SInt16 coln, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LAddRow(SInt16 count, SInt16 rown, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LDelColumn(SInt16 count, SInt16 coln, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LDelRow(SInt16 count, SInt16 rown, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ListHandle LNew(const Rect *rview, const Rect *bounds, Point csize, SInt16 proc, WindowPtr wind, Boolean draw, Boolean grow, Boolean scrollh, Boolean scrollv) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LDispose(ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LDraw(Cell cell, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LSetDrawingMode(Boolean draw, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LScroll(SInt16 ncol, SInt16 nrow, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LAutoScroll(ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LUpdate(RgnHandle rgn, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LActivate(Boolean act, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean LClick(Point pt, SInt16 mods, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 LLastClick(ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LSetSelect(Boolean setit, Cell cell, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LAddToCell(Ptr dp, SInt16 dl, Cell cell, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LClrCell(Cell cell, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LGetCell(Ptr dp, SInt16 *dlp, Cell cell, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LSetCell(Ptr dp, SInt16 dl, Cell cell, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LCellSize(Point csize, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean LGetSelect(Boolean next, Cell *cellp, ListHandle list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __LISTS__ */
