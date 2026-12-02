/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/MacMemory*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __MACMEMORY__
#define __MACMEMORY__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct block_header_t block_header_t;
typedef struct Zone Zone;
typedef struct MemoryBlock MemoryBlock;
typedef struct LogicalToPhysicalTable LogicalToPhysicalTable;

typedef void (*PurgeProcPtr)(Handle blockToPurge);
typedef PurgeProcPtr PurgeUPP;
extern PurgeUPP NewPurgeUPP(PurgeProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposePurgeUPP(PurgeUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokePurgeUPP(Handle blockToPurge, PurgeUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsHeapValid(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsHandleValid(Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean IsPointerValid(Ptr p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean CheckAllHeaps(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long PurgeSpaceTotal(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern long PurgeSpaceContiguous(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MoreMasterPointers(UInt32 inCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt32 (*GrowZoneProcPtr)(Size);
typedef GrowZoneProcPtr GrowZoneUPP;
extern GrowZoneUPP NewGrowZoneUPP(GrowZoneProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeGrowZoneUPP(GrowZoneUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern SInt32 InvokeGrowZoneUPP(Size, GrowZoneUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern GrowZoneUPP GetGrowZone(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct Zone {
    Ptr bkLim;
    Ptr purgePtr;
    Ptr hFstFree;
    SInt32 zcbFree;
    GrowZoneUPP gzProc;
    SInt16 moreMast;
    SInt16 flags;
    SInt16 cntRel;
    SInt16 maxRel;
    SInt16 cntNRel;
    SInt16 maxNRel;
    SInt16 cntEmpty;
    SInt16 cntHandles;
    SInt32 minCBFree;
    ProcPtr purgeProc;
    Ptr sparePtr;
    block_header_t *allocPtr;
    SInt16 heapData;
};
#endif

typedef Zone *THz;

extern Handle NewEmptyHandle(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle NewHandle(Size size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle NewHandleClear(Size size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle RecoverHandle(Ptr p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr NewPtr(Size size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr NewPtrClear(Size size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 FreeMem(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Size MaxMem(Size *growp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Size CompactMem(Size sizeneeded) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ReserveMem(Size needed) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PurgeMem(Size needed) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Size MaxBlock(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PurgeSpace(Size *totalp, Size *contigp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr MemError(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SignedByte HGetState(Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HSetState(Handle h, SignedByte flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HLock(Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HUnlock(Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HPurge(Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HNoPurge(Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HSetRBit(Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HClrRBit(Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MoreMasters(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeHandle(Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Size GetHandleSize(Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetHandleSize(Handle h, Size newsize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ReallocateHandle(Handle h, Size size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposePtr(Ptr p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Size GetPtrSize(Ptr p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetPtrSize(Ptr p, Size newsize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void BlockMove(const void *src, void *dst, Size cnt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void BlockMoveData(const void *src, void *dst, Size cnt) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void MoveHHi(Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetGrowZone(GrowZoneUPP newgz) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void EmptyHandle(Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void HLockHi(Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Size StackSpace(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr TopMem(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle GZSaveHnd(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 TempFreeMem(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Size TempMaxMem(Size *grow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr TempTopMem(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle TempNewHandle(Size logical_size, OSErr *result_code) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TempHLock(Handle h, OSErr *result_code) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TempHUnlock(Handle h, OSErr *result_code) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void TempDisposeHandle(Handle h, OSErr *result_code) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr HoldMemory(void *address, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UnholdMemory(void *address, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt16 PageState;

enum {
    kPageInMemory = 0,
    kPageOnDisk = 1,
    kNotPaged = 2,
};

extern void BlockZero(void *destPtr, Size byteCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void BlockZeroUncached(void *destPtr, Size byteCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void BlockMoveUncached(const void *srcPtr, void *destPtr, Size byteCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void BlockMoveDataUncached(const void *srcPtr, void *destPtr, Size byteCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct MemoryBlock {
    void *address;
    UInt32 count;
};
#endif

typedef MemoryBlock *MemoryBlockPtr;

enum {
    defaultPhysicalEntryCount = 8,
};

#if !__LP64__
struct LogicalToPhysicalTable {
    MemoryBlock logical;
    MemoryBlock physical[8];
};
#endif

extern OSErr MakeMemoryResident(void *address, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ReleaseMemoryData(void *address, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr MakeMemoryNonResident(void *address, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FlushMemory(void *address, UInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __MACMEMORY__ */
