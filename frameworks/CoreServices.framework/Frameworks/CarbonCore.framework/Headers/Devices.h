/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/Devices*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __DEVICES__
#define __DEVICES__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/Files.h>
#include <CarbonCore/OSUtils.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct DCtlEntry DCtlEntry;
typedef struct umacdriver umacdriver;
typedef struct ramdriver ramdriver;
typedef struct DRVRHeader DRVRHeader;

extern OSErr PBWaitIOComplete(ParmBlkPtr paramBlock, Duration timeout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef DCtlEntry *DCtlPtr;

typedef DCtlPtr *DCtlHandle;

typedef DCtlHandle *DCtlHandlePtr;

typedef OSErr (*DriverProcPtr)(ParmBlkPtr, DCtlPtr);
typedef DriverProcPtr DriverUPP;

struct umacdriver {
    DriverUPP udrvrOpen;
    DriverUPP udrvrPrime;
    DriverUPP udrvrCtl;
    DriverUPP udrvrStatus;
    DriverUPP udrvrClose;
    Str255 udrvrName;
};

typedef umacdriver *umacdriverptr;

#if !__LP64__
struct ramdriver {
    SInt16 drvrFlags;
    SInt16 drvrDelay;
    SInt16 drvrEMask;
    SInt16 drvrMenu;
    SInt16 drvrOpen;
    SInt16 drvrPrime;
    SInt16 drvrCtl;
    SInt16 drvrStatus;
    SInt16 drvrClose;
    char drvrName;
};
#endif

typedef ramdriver *ramdriverptr;

typedef ramdriverptr *ramdriverhand;

typedef enum {
    Open,
    Prime,
    Ctl,
    Stat,
    Close,
} DriverRoutineType;

#if !__LP64__
struct DCtlEntry {
    umacdriverptr dCtlDriver;
    SInt16 dCtlFlags;
    QHdr dCtlQHdr;
    SInt32 dCtlPosition;
    Handle dCtlStorage;
    SInt16 dCtlRefNum;
    SInt32 dCtlCurTicks;
    Ptr dCtlWindow;
    SInt16 dCtlDelay;
    SInt16 dCtlEMask;
    SInt16 dCtlMenu;
};
#endif

enum {
    asyncTrpBit = 1 << 10,
    noQueueBit = 1 << 9,
};

enum {
    NEEDTIMEBIT = 1 << 13,
};

enum {
    aRdCmd = 2,
    aWrCmd = 3,
};

enum {
    killCode = 1,
};

enum {
    NDEVICES = 48,
};

extern DCtlHandle GetDCtlEntry(SInt16 rn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct DRVRHeader {
    SInt16 drvrFlags;
    SInt16 drvrDelay;
    SInt16 drvrEMask;
    SInt16 drvrMenu;
    SInt16 drvrOpen;
    SInt16 drvrPrime;
    SInt16 drvrCtl;
    SInt16 drvrStatus;
    SInt16 drvrClose;
    Str255 drvrName;
};
#endif

typedef DRVRHeader *DRVRHeaderPtr;

typedef DRVRHeaderPtr *DRVRHeaderHandle;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __DEVICES__ */
