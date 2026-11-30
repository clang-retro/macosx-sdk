/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/DriverServices*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __DRIVERSERVICES__
#define __DRIVERSERVICES__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct OpaqueRef OpaqueRef;
typedef struct Nanoseconds Nanoseconds;
typedef struct InterruptSetMember InterruptSetMember;
typedef struct AddressRange AddressRange;
typedef struct MultipleAddressRange MultipleAddressRange;
typedef struct IOPreparationTable IOPreparationTable;
typedef struct DriverType DriverType;
typedef struct DriverOSRuntime DriverOSRuntime;
typedef struct DriverServiceInfo DriverServiceInfo;
typedef struct DriverOSService DriverOSService;
typedef struct DriverDescription DriverDescription;

#pragma options align=power
struct Nanoseconds {
    UInt32 hi;
    UInt32 lo;
};
#pragma options align=reset

extern Nanoseconds AbsoluteToNanoseconds(AbsoluteTime absoluteTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Nanoseconds AbsoluteDeltaToNanoseconds(AbsoluteTime leftAbsoluteTime, AbsoluteTime rightAbsoluteTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern AbsoluteTime AddAbsoluteToAbsolute(AbsoluteTime absoluteTime1, AbsoluteTime absoluteTime2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern AbsoluteTime AddNanosecondsToAbsolute(Nanoseconds nanoseconds, AbsoluteTime absoluteTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern AbsoluteTime SubAbsoluteFromAbsolute(AbsoluteTime leftAbsoluteTime, AbsoluteTime rightAbsoluteTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern AbsoluteTime SubNanosecondsFromAbsolute(Nanoseconds nanoseconds, AbsoluteTime absoluteTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern AbsoluteTime SubDurationFromAbsolute(Duration duration, AbsoluteTime absoluteTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern AbsoluteTime NanosecondsToAbsolute(Nanoseconds nanoseconds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Nanoseconds DurationToNanoseconds(Duration theDuration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Duration NanosecondsToDuration(Nanoseconds theNanoseconds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MakeExecutable(void *address, ByteCount count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OpaqueRef *KernelID;

typedef KernelID AddressSpaceID;

enum {
    kCurrentAddressSpaceID = 0,
};

typedef UInt32 ExecutionLevel;

enum {
    kTaskLevel = 0,
    kSecondaryInterruptLevel = 5,
    kHardwareInterruptLevel = 6,
};

enum {
    durationMicrosecond = -1,
    durationMillisecond = 1,
    durationSecond = 1000,
    durationMinute = 1000 * 60,
    durationHour = 1000 * 60 * 60,
    durationDay = 1000 * 60 * 60 * 24,
    durationForever = 2147483647,
    durationImmediate = 0,
};

extern AbsoluteTime UpTime(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Duration AbsoluteDeltaToDuration(AbsoluteTime leftAbsoluteTime, AbsoluteTime rightAbsoluteTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern AbsoluteTime DurationToAbsolute(Duration duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern AbsoluteTime AddDurationToAbsolute(Duration duration, AbsoluteTime absoluteTime) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef KernelID TimerID;

typedef OSStatus (*SecondaryInterruptHandler2)(void *p1, void *p2);

typedef KernelID InterruptSetID;

typedef SInt32 InterruptMemberNumber;

#pragma options align=power
struct InterruptSetMember {
    InterruptSetID setID;
    InterruptMemberNumber member;
};
#pragma options align=reset

enum {
    kReturnToParentWhenComplete = 1,
    kReturnToParentWhenNotComplete = 2,
};

enum {
    kISTChipInterruptSource = 0,
    kISTOutputDMAInterruptSource = 1,
    kISTInputDMAInterruptSource = 2,
    kISTPropertyMemberCount = 3,
};

typedef InterruptSetMember ISTProperty[kISTPropertyMemberCount];

#define kISTPropertyName "driver-ist"

typedef SInt32 InterruptReturnValue;

enum {
    kFirstMemberNumber = 1,
    kIsrIsComplete = 0,
    kIsrIsNotComplete = -1,
    kMemberNumberParent = -2,
};

typedef Boolean InterruptSourceState;

enum {
    kSourceWasEnabled = 1,
    kSourceWasDisabled = 0,
};

typedef InterruptMemberNumber (*InterruptHandler)(InterruptSetMember ISTmember, void *refCon, UInt32 theIntCount);

typedef void (*InterruptEnabler)(InterruptSetMember ISTmember, void *refCon);

typedef InterruptSourceState (*InterruptDisabler)(InterruptSetMember ISTmember, void *refCon);

#if !__LP64__
#pragma options align=power
struct AddressRange {
    void *base;
    ByteCount length;
};
#pragma options align=reset
#endif

typedef AddressRange *AddressRangeTablePtr;

#if !__LP64__
#pragma options align=power
struct MultipleAddressRange {
    ItemCount entryCount;
    AddressRangeTablePtr rangeTable;
};
#pragma options align=reset
#endif

typedef LogicalAddress *LogicalMappingTablePtr;

typedef PhysicalAddress *PhysicalMappingTablePtr;

typedef KernelID IOPreparationID;

typedef OptionBits IOPreparationOptions;

enum {
    kIOMultipleRanges = 1,
    kIOLogicalRanges = 2,
    kIOMinimalLogicalMapping = 4,
    kIOShareMappingTables = 8,
    kIOIsInput = 16,
    kIOIsOutput = 32,
    kIOCoherentDataPath = 64,
    kIOClientIsUserMode = 128,
};

typedef OptionBits IOPreparationState;

enum {
    kIOStateDone = 1,
};

#if !__LP64__
#pragma options align=power
struct IOPreparationTable {
    IOPreparationOptions options;
    IOPreparationState state;
    IOPreparationID preparationID;
    AddressSpaceID addressSpace;
    ByteCount granularity;
    ByteCount firstPrepared;
    ByteCount lengthPrepared;
    ItemCount mappingEntryCount;
    LogicalMappingTablePtr logicalMapping;
    PhysicalMappingTablePtr physicalMapping;
    union {
        AddressRange range;
        MultipleAddressRange multipleRanges;
    } rangeInfo;
};
#pragma options align=reset
#endif

typedef OptionBits IOCheckpointOptions;

enum {
    kNextIOIsInput = 1,
    kNextIOIsOutput = 2,
    kMoreIOTransfers = 4,
};

typedef UInt32 DriverDescVersion;

enum {
    kTheDescriptionSignature = 'mtej',
    kInitialDriverDescriptor = 0,
};

#if !__LP64__
#pragma options align=power
struct DriverType {
    Str31 nameInfoStr;
    NumVersion version;
};
#pragma options align=reset
#endif

typedef DriverType *DriverTypePtr;

typedef OptionBits RuntimeOptions;

enum {
    kDriverIsLoadedUponDiscovery = 1,
    kDriverIsOpenedUponLoad = 2,
    kDriverIsUnderExpertControl = 4,
    kDriverIsConcurrent = 8,
    kDriverQueuesIOPB = 16,
};

#if !__LP64__
#pragma options align=power
struct DriverOSRuntime {
    RuntimeOptions driverRuntime;
    Str31 driverName;
    UInt32 driverDescReserved[8];
};
#pragma options align=reset
#endif

typedef DriverOSRuntime *DriverOSRuntimePtr;

#if !__LP64__
#pragma options align=power
struct DriverServiceInfo {
    OSType serviceCategory;
    OSType serviceType;
    NumVersion serviceVersion;
};
#pragma options align=reset
#endif

typedef DriverServiceInfo *DriverServiceInfoPtr;

enum {
    kServiceCategoryDisplay = 'disp',
    kServiceCategoryOpentransport = 'otan',
    kServiceCategoryBlockstorage = 'blok',
    kServiceCategorySCSISim = 'scsi',
    kServiceCategoryNdrvDriver = 'ndrv',
};

typedef UInt32 ServiceCount;

#if !__LP64__
#pragma options align=power
struct DriverOSService {
    ServiceCount nServices;
    DriverServiceInfo service[1];
};
#pragma options align=reset
#endif

typedef DriverOSService *DriverOSServicePtr;

#if !__LP64__
#pragma options align=power
struct DriverDescription {
    OSType driverDescSignature;
    DriverDescVersion driverDescVersion;
    DriverType driverType;
    DriverOSRuntime driverOSRuntimeInfo;
    DriverOSService driverServices;
};
#pragma options align=reset
#endif

typedef DriverDescription *DriverDescriptionPtr;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __DRIVERSERVICES__ */
