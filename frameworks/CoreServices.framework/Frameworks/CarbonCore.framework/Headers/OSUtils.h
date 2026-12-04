/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/OSUtils*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __OSUTILS__
#define __OSUTILS__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CoreFoundation/CFString.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct SysParmType SysParmType;
typedef struct QElem QElem;
typedef struct QHdr QHdr;
typedef struct DateTimeRec DateTimeRec;
typedef struct SysEnvRec SysEnvRec;
typedef union MachineLocationDelta MachineLocationDelta;
typedef struct MachineLocation MachineLocation;
typedef struct DeferredTask DeferredTask;

extern CFStringRef CSCopyUserName(Boolean useShortName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CFStringRef CSCopyMachineName(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 TickCount(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef DeferredTask *DeferredTaskPtr;

extern OSErr DTUninstall(DeferredTaskPtr dtTaskPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    macXLMachine = 0,
    macMachine = 1,
    UNIXMachine = 1127,
};

#if !__LP64__
struct SysParmType {
    Byte valid;
    Byte aTalkA;
    Byte aTalkB;
    Byte config;
    SInt16 portA;
    SInt16 portB;
    SInt32 alarm;
    SInt16 font;
    SInt16 kbdPrint;
    SInt16 volClik;
    SInt16 misc;
};
#endif

typedef SysParmType *SysPPtr;

typedef enum {
    dummyType,
    vType,
    ioQType,
    drvQType,
    evType,
    fsQType,
} QTypes;

struct QElem {
    struct QElem *qLink;
    short qType;
    short qData[1];
};

typedef QElem *QElemPtr;

struct QHdr {
    volatile short qFlags;
    volatile QElemPtr qHead;
    volatile QElemPtr qTail;
};

typedef QHdr *QHdrPtr;

struct DateTimeRec {
    SInt16 year;
    SInt16 month;
    SInt16 day;
    SInt16 hour;
    SInt16 minute;
    SInt16 second;
    SInt16 dayOfWeek;
};

#if !__LP64__
struct SysEnvRec {
    SInt16 environsVersion;
    SInt16 machineType;
    SInt16 systemVersion;
    SInt16 processor;
    Boolean hasFPU;
    Boolean hasColorQD;
    SInt16 keyBoardType;
    SInt16 atDrvrVersNum;
    SInt16 sysVRefNum;
};
#endif

typedef SysEnvRec *SysEnvRecPtr;

enum {
    curSysEnvVers = 2,
};

enum {
    envMachUnknown = 0,
    env512KE = 1,
    envMacPlus = 2,
    envSE = 3,
    envMacII = 4,
    envMac = -1,
    envXL = -2,
};

enum {
    envCPUUnknown = 0,
    env68000 = 1,
    env68020 = 3,
    env68030 = 4,
    env68040 = 5,
};

enum {
    envUnknownKbd = 0,
    envMacKbd = 1,
    envMacAndPad = 2,
    envMacPlusKbd = 3,
    envAExtendKbd = 4,
    envStandADBKbd = 5,
};

typedef SignedByte TrapType;

enum {
    kOSTrapType,
    kToolboxTrapType,
};

extern OSErr HandToHand(Handle *h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PtrToHand(const void *p, Handle *h, SInt32 s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PtrToXHand(const void *p, Handle h, SInt32 s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HandAndHand(Handle h1, Handle h2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PtrAndHand(const void *p, Handle h, SInt32 s1) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 RelString(ConstStringPtr s1, ConstStringPtr s2, Boolean casesig, Boolean diacsig) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean EqualString(ConstStringPtr s1, ConstStringPtr s2, Boolean casesig, Boolean diacsig) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void UpperString(StringPtr s, Boolean diac) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetDateTime(UInt32 *mactimepointer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ReadDateTime(UInt32 *secs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDateTime(UInt32 mactime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DateToSeconds(DateTimeRec *d, UInt32 *s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SecondsToDate(UInt32 mactime, DateTimeRec *d) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetTime(DateTimeRec *d) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetTime(DateTimeRec *d) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr InitUtil(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SysPPtr GetSysPPtr(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr WriteParam(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void Enqueue(QElemPtr e, QHdrPtr h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr Dequeue(QElemPtr e, QHdrPtr h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    _Unimplemented = 43167,
};

extern void Delay(SInt32 n, SInt32 *ftp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DebugStr(ConstStringPtr p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void Debugger(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MakeDataExecutable(void *ptr, UInt32 sz) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 SetCurrentA5(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 SetA5(SInt32 a5) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void c2pstrcpy(Str255 dst, const char *src) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void p2cstrcpy(char *dst, ConstStr255Param src) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CopyCStringToPascal(const char *src, Str255 dst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CopyPascalStringToC(ConstStr255Param src, char *dst) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

union MachineLocationDelta {
    SInt8 dlsDelta;
#if __LP64__
    long gmtDelta;
#else
    SInt32 gmtDelta;
#endif
};

struct MachineLocation {
    Fixed latitude;
    Fixed longitude;
    MachineLocationDelta u;
};

typedef void (*DeferredTaskProcPtr)(long dtParam);
typedef DeferredTaskProcPtr DeferredTaskUPP;
extern DeferredTaskUPP NewDeferredTaskUPP(DeferredTaskProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDeferredTaskUPP(DeferredTaskUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDeferredTaskUPP(long dtParam, DeferredTaskUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct DeferredTask {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 dtFlags;
    DeferredTaskUPP dtAddr;
#if __LP64__
    long dtParam;
#else
    SInt32 dtParam;
#endif
#if __LP64__
    long dtReserved;
#else
    SInt32 dtReserved;
#endif
};

typedef void (*UserFnProcPtr)(void *parameter);
typedef UserFnProcPtr UserFnUPP;
extern UserFnUPP NewUserFnUPP(UserFnProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeUserFnUPP(UserFnUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeUserFnUPP(void *parameter, UserFnUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt16 StatusRegisterContents;

extern void ReadLocation(MachineLocation *loc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void WriteLocation(const MachineLocation *loc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DTInstall(DeferredTaskPtr dtTaskPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SysBreak(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SysBreakStr(ConstStr255Param debuggerMsg) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SysBreakFunc(ConstStr255Param debuggerMsg) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __OSUTILS__ */
