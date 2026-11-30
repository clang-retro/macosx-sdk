/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/Resources*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __RESOURCES__
#define __RESOURCES__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/Files.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef void (*ResErrProcPtr)(OSErr thErr);
typedef ResErrProcPtr ResErrUPP;
extern ResErrUPP NewResErrUPP(ResErrProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeResErrUPP(ResErrUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeResErrUPP(OSErr thErr, ResErrUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef SInt16 RsrcChainLocation;

enum {
    kRsrcChainBelowSystemMap = 0,
    kRsrcChainBelowApplicationMap = 1,
    kRsrcChainAboveApplicationMap = 2,
    kRsrcChainAboveAllMaps = 4,
};

extern OSErr InsertResourceFile(SInt16 refNum, RsrcChainLocation where) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DetachResourceFile(SInt16 refNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSpOpenOrphanResFile(const FSSpec *spec, SignedByte permission, SInt16 *refNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetTopResourceFile(SInt16 *refNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetNextResourceFile(SInt16 curRefNum, SInt16 *nextRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSCreateResourceFork(const FSRef *ref, UniCharCount forkNameLength, const UniChar *forkName, UInt32 flags) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

typedef SInt16 ResFileRefNum;

extern OSErr FSOpenOrphanResFile(const FSRef *ref, SignedByte permission, ResFileRefNum *refNum) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

enum {
    resSysHeap = 64,
    resPurgeable = 32,
    resLocked = 16,
    resProtected = 8,
    resPreload = 4,
    resChanged = 2,
};

enum {
    resCompressed = 1,
};

enum {
    mapReadOnly = 128,
    mapCompact = 64,
    mapChanged = 32,
};

extern void SetResLoad(Boolean load) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 CountResources(ResType typ) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 Count1Resources(ResType typ) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle GetIndResource(ResType typ, SInt16 indx) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle Get1IndResource(ResType typ, SInt16 i) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle GetResource(ResType typ, SInt16 id) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle Get1Resource(ResType typ, SInt16 id) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle GetNamedResource(ResType typ, ConstStringPtr nam) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle Get1NamedResource(ResType typ, ConstStringPtr s) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LoadResource(Handle res) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ReleaseResource(Handle res) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DetachResource(Handle res) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 UniqueID(ResType typ) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 Unique1ID(ResType typ) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetResInfo(Handle res, SInt16 *id1, ResType *typ, StringPtr name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetResAttrs(Handle res) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetResourceSizeOnDisk(Handle res) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 CountTypes(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 Count1Types(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void GetIndType(ResType *typ, SInt16 indx) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void Get1IndType(ResType *typ, SInt16 indx) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetMaxResourceSize(Handle h) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 ResError(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 GetResFileAttrs(SInt16 rn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetResFileAttrs(SInt16 rn, SInt16 attrs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetResInfo(Handle res, SInt16 id, ConstStringPtr name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetResAttrs(Handle res, SInt16 attrs) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ChangedResource(Handle res) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void AddResource(Handle data, ResType typ, SInt16 id, ConstStringPtr name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void RemoveResource(Handle res) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void UpdateResFile(SInt16 rn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void WriteResource(Handle res) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetResPurge(Boolean install) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 OpenRFPerm(ConstStringPtr fn, SInt16 vref, Byte perm) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void CloseResFile(SInt16 rn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 CurResFile(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 HomeResFile(Handle res) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void UseResFile(SInt16 rn) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void ReadPartialResource(Handle resource, SInt32 offset, Ptr buffer, SInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void WritePartialResource(Handle resource, SInt32 offset, Ptr buffer, SInt32 count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetResourceSize(Handle resource, SInt32 size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle GetNextFOND(Handle fondHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 FSOpenResFile(const FSRef *ref, SInt8 permission) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FSCreateResFile(const FSRef *parentRef, UniCharCount nameLength, const UniChar *name, FSCatalogInfoBitmap whichInfo, const FSCatalogInfo *catalogInfo, FSRef *newRef, FSSpec *newSpec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSCreateResourceFile(const FSRef *parentRef, UniCharCount nameLength, const UniChar *name, FSCatalogInfoBitmap whichInfo, const FSCatalogInfo *catalogInfo, UniCharCount forkNameLength, const UniChar *forkName, FSRef *newRef, FSSpec *newSpec) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FSOpenResourceFile(const FSRef *ref, UniCharCount forkNameLength, const UniChar *forkName, SInt8 permissions, SInt16 *refNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean FSpResourceFileAlreadyOpen(const FSSpec *resourceFile, Boolean *inChain, SInt16 *refNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean FSResourceFileAlreadyOpen(const FSRef *resourceFileRef, Boolean *inChain, SInt16 *refNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __RESOURCES__ */
