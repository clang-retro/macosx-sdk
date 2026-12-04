/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QD/Displays*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __DISPLAYS__
#define __DISPLAYS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#if !defined(__has_include) || __has_include(<AE/AE.h>)
#include <AE/AE.h>
#else
#include <CoreServices/CoreServices.h>
#endif
#include <QD/Quickdraw.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct DMComponentListEntryRec DMComponentListEntryRec;
typedef struct DMDisplayModeListEntryRec DMDisplayModeListEntryRec;
typedef struct DMProfileListEntryRec DMProfileListEntryRec;
typedef struct DisplayListEntryRec DisplayListEntryRec;
typedef struct VDSwitchInfoRec VDSwitchInfoRec;
typedef struct VDPowerStateRec VDPowerStateRec;
typedef struct AVLocationRec AVLocationRec;

typedef DMComponentListEntryRec *DMComponentListEntryPtr;

typedef DMDisplayModeListEntryRec *DMDisplayModeListEntryPtr;

typedef DMProfileListEntryRec *DMProfileListEntryPtr;

typedef DisplayListEntryRec *DisplayListEntryPtr;

typedef UInt32 DMListIndexType;

typedef void (*DMComponentListIteratorProcPtr)(void *userData, DMListIndexType itemIndex, DMComponentListEntryPtr componentInfo);
typedef DMComponentListIteratorProcPtr DMComponentListIteratorUPP;
extern DMComponentListIteratorUPP NewDMComponentListIteratorUPP(DMComponentListIteratorProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDMComponentListIteratorUPP(DMComponentListIteratorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDMComponentListIteratorUPP(void *userData, DMListIndexType itemIndex, DMComponentListEntryPtr componentInfo, DMComponentListIteratorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*DMDisplayModeListIteratorProcPtr)(void *userData, DMListIndexType itemIndex, DMDisplayModeListEntryPtr displaymodeInfo);
typedef DMDisplayModeListIteratorProcPtr DMDisplayModeListIteratorUPP;
extern DMDisplayModeListIteratorUPP NewDMDisplayModeListIteratorUPP(DMDisplayModeListIteratorProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDMDisplayModeListIteratorUPP(DMDisplayModeListIteratorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDMDisplayModeListIteratorUPP(void *userData, DMListIndexType itemIndex, DMDisplayModeListEntryPtr displaymodeInfo, DMDisplayModeListIteratorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*DMProfileListIteratorProcPtr)(void *userData, DMListIndexType itemIndex, DMProfileListEntryPtr profileInfo);
typedef DMProfileListIteratorProcPtr DMProfileListIteratorUPP;
extern DMProfileListIteratorUPP NewDMProfileListIteratorUPP(DMProfileListIteratorProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDMProfileListIteratorUPP(DMProfileListIteratorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDMProfileListIteratorUPP(void *userData, DMListIndexType itemIndex, DMProfileListEntryPtr profileInfo, DMProfileListIteratorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*DMDisplayListIteratorProcPtr)(void *userData, DMListIndexType itemIndex, DisplayListEntryPtr displaymodeInfo);
typedef DMDisplayListIteratorProcPtr DMDisplayListIteratorUPP;
extern DMDisplayListIteratorUPP NewDMDisplayListIteratorUPP(DMDisplayListIteratorProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDMDisplayListIteratorUPP(DMDisplayListIteratorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDMDisplayListIteratorUPP(void *userData, DMListIndexType itemIndex, DisplayListEntryPtr displaymodeInfo, DMDisplayListIteratorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void *DMListType;

extern OSErr DMGetIndexedDisplayModeFromList(DMListType panelListID, DMListIndexType itemIndex, UInt32 reserved, DMDisplayModeListIteratorUPP listIterator, void *userData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMGetIndexedComponentFromList(DMListType panelListID, DMListIndexType itemIndex, UInt32 reserved, DMComponentListIteratorUPP listIterator, void *userData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef VDSwitchInfoRec *VDSwitchInfoPtr;

typedef VDPowerStateRec *AVPowerStatePtr;

struct AVLocationRec {
    unsigned long locationConstant;
};

typedef void *DMModalFilterUPP;

typedef UInt32 AVIDType;

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
extern OSErr DMGetGraphicInfoByAVID(AVIDType theID, PicHandle *theAVPcit, Handle *theAVIconSuite, AVLocationRec *theAVLocation) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
extern OSErr DMGetAVPowerState(AVIDType theID, AVPowerStatePtr getPowerState, unsigned long reserved1) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
extern OSErr DMSetAVPowerState(AVIDType theID, AVPowerStatePtr setPowerState, unsigned long powerFlags, Handle displayState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
extern OSErr DMGetDisplayMode(GDHandle theDevice, VDSwitchInfoPtr switchInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070
extern OSErr DMConfirmConfiguration(DMModalFilterUPP filterProc, UInt32 confirmFlags, UInt32 reserved, Handle displayState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
#endif

typedef void (*DMNotificationProcPtr)(AppleEvent *theEvent);
typedef DMNotificationProcPtr DMNotificationUPP;
extern DMNotificationUPP NewDMNotificationUPP(DMNotificationProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDMNotificationUPP(DMNotificationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDMNotificationUPP(AppleEvent *theEvent, DMNotificationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMRegisterNotifyProc(DMNotificationUPP proc, ProcessSerialNumber *psn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt32 DisplayIDType;

typedef ProcessSerialNumber *DMProcessInfoPtr;

enum {
    kDMNotifyInstalled = 1,
    kDMNotifyEvent = 2,
    kDMNotifyRemoved = 3,
    kDMNotifyPrep = 4,
    kDMNotifyExtendEvent = 5,
    kDMNotifyDependents = 6,
    kDMNotifySuspendConfigure = 7,
    kDMNotifyResumeConfigure = 8,
    kDMNotifyDisplayWillSleep = 9,
    kDMNotifyDisplayDidWake = 10,
};

enum {
    kNoSwitchConfirmBit = 0,
    kDepthNotAvailableBit = 1,
    kShowModeBit = 3,
    kModeNotResizeBit = 4,
    kNeverShowModeBit = 5,
    kDisplayModeListNotPreferredBit = 0,
    kDMDontFailToMain = 0,
    kDMFailToMain = 1,
};

extern GDHandle DMGetFirstScreenDevice(Boolean activeOnly) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern GDHandle DMGetNextScreenDevice(GDHandle theDevice, Boolean activeOnly) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DMDrawDesktopRect(Rect *globalRect) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DMDrawDesktopRegion(RgnHandle globalRgn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMBeginConfigureDisplays(Handle *displayState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMEndConfigureDisplays(Handle displayState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMAddDisplay(GDHandle newDevice, SInt16 driver, UInt32 mode, UInt32 reserved, UInt32 displayID, Component displayComponent, Handle displayState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMMoveDisplay(GDHandle moveDevice, SInt16 x, SInt16 y, Handle displayState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMDisableDisplay(GDHandle disableDevice, Handle displayState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMEnableDisplay(GDHandle enableDevice, Handle displayState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMRemoveDisplay(GDHandle removeDevice, Handle displayState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMSetMainDisplay(GDHandle newMainDevice, Handle displayState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMSetDisplayMode(GDHandle theDevice, UInt32 mode, UInt32 *depthMode, UInt32 reserved, Handle displayState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMCheckDisplayMode(GDHandle theDevice, UInt32 mode, UInt32 depthMode, UInt32 *switchFlags, UInt32 reserved, Boolean *modeOk) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMGetDeskRegion(RgnHandle *desktopRegion) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMRemoveNotifyProc(DMNotificationUPP notificationProc, DMProcessInfoPtr whichPSN) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMQDIsMirroringCapable(Boolean *qdIsMirroringCapable) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMCanMirrorNow(Boolean *canMirrorNow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMIsMirroringOn(Boolean *isMirroringOn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMMirrorDevices(GDHandle gD1, GDHandle gD2, Handle displayState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMUnmirrorDevice(GDHandle gDevice, Handle displayState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMGetNextMirroredDevice(GDHandle gDevice, GDHandle *mirroredDevice) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMBlockMirroring(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMUnblockMirroring(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMGetDisplayIDByGDevice(GDHandle displayDevice, DisplayIDType *displayID, Boolean failToMain) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMGetGDeviceByDisplayID(DisplayIDType displayID, GDHandle *displayDevice, Boolean failToMain) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMSetDisplayComponent(GDHandle theDevice, Component displayComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMGetDisplayComponent(GDHandle theDevice, Component *displayComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMNewDisplay(GDHandle *newDevice, SInt16 driverRefNum, UInt32 mode, UInt32 reserved, DisplayIDType displayID, Component displayComponent, Handle displayState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMDisposeDisplay(GDHandle disposeDevice, Handle displayState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMResolveDisplayComponents(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt32 DMFidelityType;

typedef void (*DMExtendedNotificationProcPtr)(void *userData, short theMessage, void *notifyData);
typedef DMExtendedNotificationProcPtr DMExtendedNotificationUPP;
extern DMExtendedNotificationUPP NewDMExtendedNotificationUPP(DMExtendedNotificationProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeDMExtendedNotificationUPP(DMExtendedNotificationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeDMExtendedNotificationUPP(void *userData, short theMessage, void *notifyData, DMExtendedNotificationUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kDMNotifyRequestConnectionProbe = 0,
    kDMBlankWhileProbing = 1,
    kDMAllowDisplayMenuOnly = 2,
    kNoFidelity = 0,
    kMinimumFidelity = 1,
    kDefaultFidelity = 500,
    kDefaultManufacturerFidelity = 1000,
    kAnyPanelType = 0,
    kAnyEngineType = 0,
    kAnyDeviceType = 0,
    kAnyPortType = 0,
    kDMNotifyRequestDisplayProbe = 9,
    kExtendedNotificationProc = 65536,
};

extern OSErr DMRegisterExtendedNotifyProc(DMExtendedNotificationUPP notifyProc, void *notifyUserData, UInt16 nofificationFlags, ProcessSerialNumber *whichPSN) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMRemoveExtendedNotifyProc(DMExtendedNotificationUPP notifyProc, void *notifyUserData, ProcessSerialNumber *whichPSN, UInt16 removeFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMNewAVPanelList(DisplayIDType displayID, ResType panelType, DMFidelityType minimumFidelity, UInt32 panelListFlags, UInt32 reserved, ItemCount *thePanelCount, DMListType *thePanelList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMNewAVEngineList(DisplayIDType displayID, ResType engineType, DMFidelityType minimumFidelity, UInt32 engineListFlags, UInt32 reserved, ItemCount *engineCount, DMListType *engineList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMNewAVDeviceList(ResType deviceType, UInt32 deviceListFlags, UInt32 reserved, ItemCount *deviceCount, DMListType *deviceList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMNewAVPortListByPortType(ResType subType, UInt32 portListFlags, UInt32 reserved, ItemCount *devicePortCount, DMListType *theDevicePortList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMNewAVPortListByDeviceAVID(AVIDType theID, DMFidelityType minimumFidelity, UInt32 portListFlags, UInt32 reserved, ItemCount *devicePortCount, DMListType *theDevicePortList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMNewDisplayModeList(DisplayIDType displayID, UInt32 modeListFlags, UInt32 reserved, ItemCount *thePanelCount, DMListType *thePanelList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMDisposeList(DMListType panelList) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMGetNameByAVID(AVIDType theID, UInt32 nameFlags, Str255 name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMNewAVIDByPortComponent(Component thePortComponent, ResType portKind, UInt32 reserved, AVIDType *newID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMNewAVIDByDeviceComponent(Component theDeviceComponent, ResType portKind, UInt32 reserved, DisplayIDType *newID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMGetPortComponentByAVID(DisplayIDType thePortID, Component *thePortComponent, ComponentDescription *theDesciption, ResType *thePortKind) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMGetDeviceComponentByAVID(AVIDType theDeviceID, Component *theDeviceComponent, ComponentDescription *theDesciption, ResType *theDeviceKind) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMSendDependentNotification(ResType notifyType, ResType notifyClass, AVIDType displayID, ComponentInstance notifyComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMDisposeAVComponent(Component theAVComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMSaveScreenPrefs(UInt32 reserved1, UInt32 saveFlags, UInt32 reserved2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMGetDeviceAVIDByPortAVID(AVIDType portAVID, AVIDType *deviceAVID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMGetEnableByAVID(AVIDType theAVID, Boolean *isAVIDEnabledNow, Boolean *canChangeEnableNow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DMSetEnableByAVID(AVIDType theAVID, Boolean doEnable, Handle displayState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __DISPLAYS__ */
