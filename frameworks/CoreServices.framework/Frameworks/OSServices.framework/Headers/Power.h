/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/OSServices/Power*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __POWER__
#define __POWER__

#include <CarbonCore/CarbonCore.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct SleepQRec SleepQRec;
typedef struct BatteryInfo BatteryInfo;
typedef struct BatteryTimeRec BatteryTimeRec;
typedef struct WakeupTime WakeupTime;
typedef struct StartupTime StartupTime;
typedef struct ActivityInfo ActivityInfo;
typedef struct HDQueueElement HDQueueElement;
typedef struct PMgrQueueElement PMgrQueueElement;

extern short MinimumProcessorSpeed(void) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

typedef SleepQRec *SleepQRecPtr;

typedef long (*SleepQProcPtr)(long message, SleepQRecPtr qRecPtr);
typedef SleepQProcPtr SleepQUPP;
extern SleepQUPP NewSleepQUPP(SleepQProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSleepQUPP(SleepQUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern long InvokeSleepQUPP(long message, SleepQRecPtr qRecPtr, SleepQUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct SleepQRec {
    SleepQRec *sleepQLink;
    SInt16 sleepQType;
    SleepQUPP sleepQProc;
    SInt16 sleepQFlags;
};

enum {
    sleepQType = 16,
    noCalls = 1,
    noRequest = 2,
    slpQType = 16,
    sleepRequest = 1,
    sleepDemand = 2,
    sleepWakeUp = 3,
    sleepRevoke = 4,
    sleepUnlock = 4,
    sleepDeny = 5,
    sleepNow = 6,
    dozeDemand = 7,
    dozeWakeUp = 8,
    dozeRequest = 9,
    enterStandby = 10,
    enterRun = 11,
    suspendRequest = 12,
    suspendDemand = 13,
    suspendRevoke = 14,
    suspendWakeUp = 15,
    getPowerLevel = 16,
    setPowerLevel = 17,
    deviceInitiatedWake = 18,
    wakeToDoze = 19,
    dozeToFullWakeUp = 20,
    getPowerInfo = 21,
    getWakeOnNetInfo = 22,
    suspendWakeToDoze = 23,
    enterIdle = 24,
    exitIdle = 25,
};

extern void AOn(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AOnIgnoreModem(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void BOn(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AOff(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void BOff(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetCPUSpeed(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 IdleUpdate(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void EnableIdle(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisableIdle(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SleepQInstall(SleepQRecPtr qRecPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SleepQRemove(SleepQRecPtr qRecPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr BatteryStatus(Byte *status, Byte *power) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ModemStatus(Byte *status) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetWUTime(SInt32 *wTime, Byte *wFlag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetWUTime(SInt32 wTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DisableWUTime(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct BatteryInfo {
    UInt8 flags;
    UInt8 warningLevel;
    UInt8 reserved;
    UInt8 batteryLevel;
};
#endif

#if !__LP64__
struct BatteryTimeRec {
    UInt32 expectedBatteryTime;
    UInt32 minimumBatteryTime;
    UInt32 maximumBatteryTime;
    UInt32 timeUntilCharged;
};
#endif

#if !__LP64__
struct WakeupTime {
    UInt32 wakeTime;
    Boolean wakeEnabled;
    SInt8 filler;
};
#endif

#if !__LP64__
struct StartupTime {
    UInt32 startTime;
    Boolean startEnabled;
    SInt8 filler;
};
#endif

#if !__LP64__
struct ActivityInfo {
    SInt16 ActivityType;
    UInt32 ActivityTime;
};
#endif

typedef SInt8 SoundMixerByte;

typedef void (*HDSpindownProcPtr)(HDQueueElement *theElement);
typedef HDSpindownProcPtr HDSpindownUPP;
extern HDSpindownUPP NewHDSpindownUPP(HDSpindownProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeHDSpindownUPP(HDSpindownUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeHDSpindownUPP(HDQueueElement *theElement, HDSpindownUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct HDQueueElement {
    HDQueueElement *hdQLink;
    SInt16 hdQType;
    SInt16 hdFlags;
    HDSpindownUPP hdProc;
    SInt32 hdUser;
};
#endif

typedef void (*PMgrStateChangeProcPtr)(PMgrQueueElement *theElement, SInt32 stateBits);
typedef PMgrStateChangeProcPtr PMgrStateChangeUPP;
extern PMgrStateChangeUPP NewPMgrStateChangeUPP(PMgrStateChangeProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposePMgrStateChangeUPP(PMgrStateChangeUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokePMgrStateChangeUPP(PMgrQueueElement *theElement, SInt32 stateBits, PMgrStateChangeUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct PMgrQueueElement {
    PMgrQueueElement *pmQLink;
    SInt16 pmQType;
    SInt16 pmFlags;
    SInt32 pmNotifyBits;
    PMgrStateChangeUPP pmProc;
    SInt32 pmUser;
};
#endif

enum {
    hasWakeupTimer = 0,
    hasSharedModemPort = 1,
    hasProcessorCycling = 2,
    mustProcessorCycle = 3,
    hasReducedSpeed = 4,
    dynamicSpeedChange = 5,
    hasSCSIDiskMode = 6,
    canGetBatteryTime = 7,
    canWakeupOnRing = 8,
    hasDimmingSupport = 9,
    hasStartupTimer = 10,
    hasChargeNotification = 11,
    hasDimSuspendSupport = 12,
    hasWakeOnNetActivity = 13,
    hasWakeOnLid = 14,
    canPowerOffPCIGraphicsCard = 15,
    hasDeepSleep = 16,
    OverallAct = 0,
    UsrActivity = 1,
    NetActivity = 2,
    HDActivity = 3,
    kHDQueuePostBit = 0,
    kHDQueuePostMask = 1,
    batteryInstalled = 7,
    batteryCharging = 6,
    chargerConnected = 5,
};

extern SInt16 PMSelectorCount(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 PMFeatures(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 GetSleepTimeout(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 GetHardDiskTimeout(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean HardDiskPowered(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SpinDownHardDisk(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsSpindownDisabled(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HardDiskQInstall(HDQueueElement *theElement) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HardDiskQRemove(HDQueueElement *theElement) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt32 GetIntModemInfo(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 MaximumProcessorSpeed(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 CurrentProcessorSpeed(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean FullProcessorSpeed(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetSCSIDiskModeAddress(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetWakeupTimer(WakeupTime *theTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetWakeupTimer(WakeupTime *theTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsProcessorCyclingEnabled(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 BatteryCount(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 GetDimmingTimeout(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsDimmingControlDisabled(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsAutoSlpControlDisabled(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PMgrStateQInstall(PMgrQueueElement *theElement) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PMgrStateQRemove(PMgrQueueElement *theElement) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DelaySystemIdle(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetStartupTimer(StartupTime *theTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetStartupTimer(StartupTime *theTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetLastActivity(ActivityInfo *theActivity) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetSoundMixerState(SoundMixerByte *theSoundMixerByte) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetSoundMixerState(SoundMixerByte *theSoundMixerByte) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean GetDimSuspendState(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetSleepTimeout(UInt8 timeout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetHardDiskTimeout(UInt8 timeout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetSpindownDisable(Boolean setDisable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AutoSleepControl(Boolean enableSleep) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetIntModemState(SInt16 theState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean SetProcessorSpeed(Boolean fullSpeed) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetSCSIDiskModeAddress(SInt16 scsiAddress) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void EnableProcessorCycling(Boolean enable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetDimmingTimeout(UInt8 timeout) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DimmingControl(Boolean enableSleep) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UpdateSystemActivity(UInt8 activity) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetDimSuspendState(Boolean dimSuspendState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetScaledBatteryInfo(SInt16 whichBattery, BatteryInfo *theInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Fixed GetBatteryVoltage(SInt16 whichBattery) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetBatteryTimes(SInt16 whichBattery, BatteryTimeRec *theTimes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __POWER__ */
