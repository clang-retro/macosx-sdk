/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/Components*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __COMPONENTS__
#define __COMPONENTS__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/Files.h>
#include <CarbonCore/MixedMode.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct ComponentRecord ComponentRecord;
typedef struct ComponentInstanceRecord ComponentInstanceRecord;
typedef struct ComponentDescription ComponentDescription;
typedef struct ResourceSpec ResourceSpec;
typedef struct ComponentResource ComponentResource;
typedef struct ComponentParameters ComponentParameters;

typedef UniversalProcPtr ComponentFunctionUPP;

extern ComponentFunctionUPP NewComponentFunctionUPP(ProcPtr userRoutine, ProcInfoType procInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeComponentFunctionUPP(ComponentFunctionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RegisterComponentFile(const FSSpec *spec, short global) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RegisterComponentFileEntries(const FSSpec *spec, short global, const ComponentDescription *toRegister, UInt32 registerCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RegisterComponentFileRef(const FSRef *ref, short global) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RegisterComponentFileRefEntries(const FSRef *ref, short global, const ComponentDescription *toRegister, UInt32 registerCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt32 ComponentResult;

extern ComponentResult CallComponentDispatch(ComponentParameters *cp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt32 CSComponentsThreadMode;

enum {
    kCSAcceptAllComponentsMode = 0,
    kCSAcceptThreadSafeComponentsOnlyMode = 1,
};

extern void CSSetComponentsThreadMode(CSComponentsThreadMode mode) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern CSComponentsThreadMode CSGetComponentsThreadMode(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

struct ComponentRecord {
#if __LP64__
    long data[1];
#else
    SInt32 data[1];
#endif
};

typedef ComponentRecord *Component;

struct ComponentInstanceRecord {
#if __LP64__
    long data[1];
#else
    SInt32 data[1];
#endif
};

typedef ComponentInstanceRecord *ComponentInstance;

enum {
    kAppleManufacturer = 'appl',
    kComponentResourceType = 'thng',
    kComponentAliasResourceType = 'thga',
};

enum {
    kAnyComponentType = 0,
    kAnyComponentSubType = 0,
    kAnyComponentManufacturer = 0,
    kAnyComponentFlagsMask = 0,
};

enum {
    cmpIsMissing = 536870912,
};
#define cmpWantsRegisterMessage 0x80000000U

enum {
    kComponentOpenSelect = -1,
    kComponentCloseSelect = -2,
    kComponentCanDoSelect = -3,
    kComponentVersionSelect = -4,
    kComponentRegisterSelect = -5,
    kComponentTargetSelect = -6,
    kComponentUnregisterSelect = -7,
    kComponentGetMPWorkFunctionSelect = -8,
    kComponentExecuteWiredActionSelect = -9,
    kComponentGetPublicResourceSelect = -10,
};

enum {
    componentDoAutoVersion = 1,
    componentWantsUnregister = 2,
    componentAutoVersionIncludeFlags = 4,
    componentHasMultiplePlatforms = 8,
    componentLoadResident = 16,
};

enum {
    defaultComponentIdentical = 0,
    defaultComponentAnyFlags = 1,
    defaultComponentAnyManufacturer = 2,
    defaultComponentAnySubType = 4,
    defaultComponentAnyFlagsAnyManufacturer = 3,
    defaultComponentAnyFlagsAnyManufacturerAnySubType = 7,
};

enum {
    registerComponentGlobal = 1,
    registerComponentNoDuplicates = 2,
    registerComponentAfterExisting = 4,
    registerComponentAliasesOnly = 8,
};

struct ComponentDescription {
    OSType componentType;
    OSType componentSubType;
    OSType componentManufacturer;
    UInt32 componentFlags;
    UInt32 componentFlagsMask;
};

struct ResourceSpec {
    OSType resType;
    SInt16 resID;
};

struct ComponentResource {
    ComponentDescription cd;
    ResourceSpec component;
    ResourceSpec componentName;
    ResourceSpec componentInfo;
    ResourceSpec componentIcon;
};

typedef ComponentResource *ComponentResourcePtr;

typedef ComponentResourcePtr *ComponentResourceHandle;

struct ComponentParameters {
    UInt8 flags;
    UInt8 paramSize;
    SInt16 what;
#if __LP64__
    UInt32 padding;
#endif
#if __LP64__
    long params[1];
#else
    SInt32 params[1];
#endif
};

typedef ComponentResult (*ComponentRoutineProcPtr)(ComponentParameters *cp, Handle componentStorage);
typedef ComponentRoutineProcPtr ComponentRoutineUPP;
extern ComponentRoutineUPP NewComponentRoutineUPP(ComponentRoutineProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeComponentRoutineUPP(ComponentRoutineUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeComponentRoutineUPP(ComponentParameters *cp, Handle componentStorage, ComponentRoutineUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*GetMissingComponentResourceProcPtr)(Component c, OSType resType, SInt16 resID, void *refCon, Handle *resource);
typedef GetMissingComponentResourceProcPtr GetMissingComponentResourceUPP;
extern GetMissingComponentResourceUPP NewGetMissingComponentResourceUPP(GetMissingComponentResourceProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeGetMissingComponentResourceUPP(GetMissingComponentResourceUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeGetMissingComponentResourceUPP(Component c, OSType resType, SInt16 resID, void *refCon, Handle *resource, GetMissingComponentResourceUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*ComponentMPWorkFunctionProcPtr)(void *globalRefCon, void *header);
typedef ComponentMPWorkFunctionProcPtr ComponentMPWorkFunctionUPP;
extern ComponentMPWorkFunctionUPP NewComponentMPWorkFunctionUPP(ComponentMPWorkFunctionProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeComponentMPWorkFunctionUPP(ComponentMPWorkFunctionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeComponentMPWorkFunctionUPP(void *globalRefCon, void *header, ComponentMPWorkFunctionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Component RegisterComponentResource(ComponentResourceHandle cr, SInt16 global) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UnregisterComponent(Component aComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Component FindNextComponent(Component aComponent, ComponentDescription *looking) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 CountComponents(ComponentDescription *looking) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetComponentInfo(Component aComponent, ComponentDescription *cd, Handle componentName, Handle componentInfo, Handle componentIcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetComponentListModSeed(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetComponentTypeModSeed(OSType componentType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr OpenAComponent(Component aComponent, ComponentInstance *ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentInstance OpenComponent(Component aComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CloseComponent(ComponentInstance aComponentInstance) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetComponentInstanceError(ComponentInstance aComponentInstance) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Component ResolveComponentAlias(Component aComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetComponentPublicResource(Component aComponent, OSType resourceType, SInt16 resourceID, Handle *theResource) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetComponentPublicResourceList(OSType resourceType, SInt16 resourceID, SInt32 flags, ComponentDescription *cd, GetMissingComponentResourceUPP missingProc, void *refCon, void *atomContainerPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetComponentPublicIndString(Component aComponent, Str255 theString, SInt16 strListID, SInt16 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetComponentInstanceError(ComponentInstance aComponentInstance, OSErr theError) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetComponentRefcon(Component aComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetComponentRefcon(Component aComponent, SInt32 theRefcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 OpenComponentResFile(Component aComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr OpenAComponentResFile(Component aComponent, SInt16 *resRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CloseComponentResFile(SInt16 refnum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetComponentResource(Component aComponent, OSType resType, SInt16 resID, Handle *theResource) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetComponentIndString(Component aComponent, Str255 theString, SInt16 strListID, SInt16 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle GetComponentInstanceStorage(ComponentInstance aComponentInstance) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetComponentInstanceStorage(ComponentInstance aComponentInstance, Handle theStorage) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetComponentInstanceA5(ComponentInstance aComponentInstance) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 CountComponentInstances(Component aComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 CallComponentFunction(ComponentParameters *params, ComponentFunctionUPP func) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 CallComponentFunctionWithStorage(Handle storage, ComponentParameters *params, ComponentFunctionUPP func) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 CallComponentFunctionWithStorageProcInfo(Handle storage, ComponentParameters *params, ProcPtr func, SInt32 funcProcInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 DelegateComponentCall(ComponentParameters *originalParams, ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDefaultComponent(Component aComponent, SInt16 flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentInstance OpenDefaultComponent(OSType componentType, OSType componentSubType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr OpenADefaultComponent(OSType componentType, OSType componentSubType, ComponentInstance *ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Component CaptureComponent(Component capturedComponent, Component capturingComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UncaptureComponent(Component aComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 RegisterComponentResourceFile(SInt16 resRefNum, SInt16 global) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetComponentIconSuite(Component aComponent, Handle *iconSuite) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 ComponentFunctionImplemented(ComponentInstance ci, SInt16 ftnNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetComponentVersion(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 ComponentSetTarget(ComponentInstance ci, ComponentInstance target) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CallComponentOpen(ComponentInstance ci, ComponentInstance self) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CallComponentClose(ComponentInstance ci, ComponentInstance self) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CallComponentCanDo(ComponentInstance ci, SInt16 ftnNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CallComponentVersion(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CallComponentRegister(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CallComponentTarget(ComponentInstance ci, ComponentInstance target) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CallComponentUnregister(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CallComponentGetMPWorkFunction(ComponentInstance ci, ComponentMPWorkFunctionUPP *workFunction, Ptr *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult CallComponentGetPublicResource(ComponentInstance ci, OSType resourceType, SInt16 resourceID, Handle *resource) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Component RegisterComponent(ComponentDescription *cd, ComponentRoutineUPP componentEntryPoint, SInt16 global, Handle componentName, Handle componentInfo, Handle componentIcon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentRoutineProcPtr ComponentRoutine;

typedef ComponentFunctionUPP ComponentFunction;

enum {
    gestaltComponentMgr = 'cpnt',
};

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __COMPONENTS__ */
