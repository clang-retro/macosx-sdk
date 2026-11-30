/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/HIToolbox/Events*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __EVENTS__
#define __EVENTS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<QD/QD.h>)
#include <QD/QD.h>
#else
#include <ApplicationServices/ApplicationServices.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct EvQEl EvQEl;
typedef struct SIZEResource SIZEResource;
typedef struct EventRecord EventRecord;

struct EvQEl {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 evtQWhat;
#if __LP64__
    long evtQMessage;
#else
    SInt32 evtQMessage;
#endif
    SInt32 evtQWhen;
    Point evtQWhere;
    SInt16 evtQModifiers;
};

typedef EvQEl *EvQElPtr;

enum {
    osEvt = 15,
    SUSPENDRESUMEBITS = 16777216,
    SUSPEND = 0 << 0,
    RESUME = 1 << 0,
    CONVERTCLIPBOARD = 1 << 1,
    mouseMovedMessage = 250,
    suspendResumeMessage = 1,
    resumeFlag = 1,
    convertClipboardFlag = 2,
};

typedef enum {
    SZreserved0 = 1 << 15,
    SZacceptSuspendResumeEvents = 1 << 14,
    SZreserved1 = 1 << 13,
    SZcanBackground = 1 << 12,
    SZdoesActivateOnFGSwitch = 1 << 11,
    SZonlyBackground = 1 << 10,
    SZgetFrontClicks = 1 << 9,
    SZAcceptAppDiedEvents = 1 << 8,
    SZis32BitCompatible = 1 << 7,
    SZisHighLevelEventAware = 1 << 6,
    SZlocalAndRemoveHLEvents = 1 << 5,
    SZisStationeryAware = 1 << 4,
    SZuseTextEditServices = 1 << 3,
    SZreserved2 = 1 << 2,
    SZreserved3 = 1 << 1,
    SZreserved4 = 1 << 0,
} SZ_t;

struct SIZEResource {
    SInt16 size_flags;
    SInt32 preferred_size;
    SInt32 minimum_size;
};

extern void FlushEvents(SInt16 evmask, SInt16 stopmask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetEventMask(SInt16 evmask) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PostEvent(SInt16 eventNum, UInt32 eventMsg) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 KeyTranslate(Ptr mapp, UInt16 code, UInt32 *state) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean GetNextEvent(SInt16 em, EventRecord *evt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean WaitNextEvent(SInt16 mask, EventRecord *evp, SInt32 sleep, RgnHandle mousergn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean EventAvail(SInt16 em, EventRecord *evt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetMouse(Point *p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean Button(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean StillDown(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean WaitMouseUp(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetKeys(UInt8 *keys) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetDblTime(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetCaretTime(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsCmdChar(const EventRecord *event, short test) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetKbdLast(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetKbdLast(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetKbdType(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetKbdType(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetKeyRepThresh(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetKeyRepThresh(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetKeyThresh(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetKeyThresh(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetTheMenu(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetWordRedraw(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetWordRedraw(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 TickCount(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    nullEvent = 0,
    mouseDown = 1,
    mouseUp = 2,
    keyDown = 3,
    keyUp = 4,
    autoKey = 5,
    updateEvt = 6,
    diskEvt = 7,
    activateEvt = 8,
    networkEvt = 10,
    driverEvt = 11,
    app1Evt = 12,
    app2Evt = 13,
    app3Evt = 14,
    app4Evt = 15,
    kHighLevelEvent = 23,
};

enum {
    charCodeMask = 255,
    keyCodeMask = 65280,
};

enum {
    mDownMask = 2,
    mUpMask = 4,
    keyDownMask = 8,
    keyUpMask = 16,
    autoKeyMask = 32,
    updateMask = 64,
    diskMask = 128,
    activMask = 256,
};

enum {
    highLevelEventMask = 1024,
    driverMask = 2048,
    app1Mask = 4096,
    app2Mask = 8192,
    app3Mask = 16384,
    app4Mask = -32768,
    everyEvent = -1,
};

enum {
    activeFlag = 1,
    changeFlag = 2,
    btnState = 128,
    cmdKey = 256,
    shiftKey = 512,
    alphaLock = 1024,
    optionKey = 2048,
    ControlKey = 4096,
};

enum {
    rightShiftKey = 8192,
    rightOptionKey = 16384,
    rightControlKey = 32768,
};

struct EventRecord {
    SInt16 what;
#if __LP64__
    unsigned long message;
#else
    SInt32 message;
#endif
    SInt32 when;
    Point where;
    SInt16 modifiers;
};

typedef UInt16 EventMask;

enum {
    kNullCharCode = 0,
    kHomeCharCode = 1,
    kEnterCharCode = 3,
    kEndCharCode = 4,
    kHelpCharCode = 5,
    kBellCharCode = 7,
    kBackspaceCharCode = 8,
    kTabCharCode = 9,
    kLineFeedCharCode = 10,
    kPageUpCharCode = 11,
    kPageDownCharCode = 12,
    kReturnCharCode = 13,
    kFunctionKeyCharCode = 16,
    kEscapeCharCode = 27,
    kClearCharCode = 27,
    kLeftArrowCharCode = 28,
    kRightArrowCharCode = 29,
    kUpArrowCharCode = 30,
    kDownArrowCharCode = 31,
    kSpaceCharCode = 32,
    kDeleteCharCode = 127,
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __EVENTS__ */
