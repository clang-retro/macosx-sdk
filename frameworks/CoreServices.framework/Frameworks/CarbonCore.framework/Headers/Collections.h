/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/Collections*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __COLLECTIONS__
#define __COLLECTIONS__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef struct OpaqueCollection *Collection;

extern OSStatus RetainCollection(Collection c) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern OSStatus ReleaseCollection(Collection c) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

extern ItemCount GetCollectionRetainCount(Collection c) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

typedef OSType CollectionTag;

enum {
    kCollectionDontWantTag = 0,
    kCollectionDontWantId = 0,
    kCollectionDontWantSize = 0,
    kCollectionDontWantAttributes = 0,
    kCollectionDontWantIndex = 0,
    kCollectionDontWantData = 0,
    kCollectionNoAttributes = 0,
    kCollectionUserAttributes = 65535,
    kCollectionDefaultAttributes = 1073741824,
    kCollectionUser0Bit = 0,
    kCollectionPersistenceBit = 30,
    kCollectionLockBit = 31,
    kCollectionPersistenceMask = 1073741824,
    gestaltCollectionMgrVersion = 'cltn',
};
#define kCollectionAllAttributes 0xFFFFFFFFU
#define kCollectionLockMask 0x80000000U

typedef OSErr (*CollectionFlattenProcPtr)(SInt32 size, void *data, void *refCon);
typedef CollectionFlattenProcPtr CollectionFlattenUPP;
extern CollectionFlattenUPP NewCollectionFlattenUPP(CollectionFlattenProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeCollectionFlattenUPP(CollectionFlattenUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeCollectionFlattenUPP(SInt32 size, void *data, void *refCon, CollectionFlattenUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*CollectionExceptionProcPtr)(Collection c, OSErr status);
typedef CollectionExceptionProcPtr CollectionExceptionUPP;
extern CollectionExceptionUPP NewCollectionExceptionUPP(CollectionExceptionProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeCollectionExceptionUPP(CollectionExceptionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeCollectionExceptionUPP(Collection c, OSErr status, CollectionExceptionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Collection NewCollection(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void DisposeCollection(Collection c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Collection CloneCollection(Collection c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 CountCollectionOwners(Collection c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Collection CopyCollection(Collection srcCollection, Collection dstCollection) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 GetCollectionDefaultAttributes(Collection c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetCollectionDefaultAttributes(Collection c, SInt32 whichAttributes, SInt32 newAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 CountCollectionItems(Collection c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddCollectionItem(Collection c, CollectionTag tag, SInt32 id, SInt32 itemSize, void *itemData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCollectionItem(Collection c, CollectionTag tag, SInt32 id, SInt32 *itemSize, void *itemData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RemoveCollectionItem(Collection c, CollectionTag tag, SInt32 id) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetCollectionItemInfo(Collection c, CollectionTag tag, SInt32 id, SInt32 whichAttributes, SInt32 newAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCollectionItemInfo(Collection c, CollectionTag tag, SInt32 id, SInt32 *index, SInt32 *itemSize, SInt32 *attributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ReplaceIndexedCollectionItem(Collection c, SInt32 index, SInt32 itemSize, void *itemData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIndexedCollectionItem(Collection c, SInt32 index, SInt32 *itemSize, void *itemData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr RemoveIndexedCollectionItem(Collection c, SInt32 index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetIndexedCollectionItemInfo(Collection c, SInt32 index, SInt32 whichAttributes, SInt32 newAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIndexedCollectionItemInfo(Collection c, SInt32 index, CollectionTag *tag, SInt32 *id, SInt32 *itemSize, SInt32 *attributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean CollectionTagExists(Collection c, CollectionTag tag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 CountCollectionTags(Collection c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIndexedCollectionTag(Collection c, SInt32 tagIndex, CollectionTag *tag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 CountTaggedCollectionItems(Collection c, CollectionTag tag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetTaggedCollectionItem(Collection c, CollectionTag tag, SInt32 whichItem, SInt32 *itemSize, void *itemData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetTaggedCollectionItemInfo(Collection c, CollectionTag tag, SInt32 whichItem, SInt32 *id, SInt32 *index, SInt32 *itemSize, SInt32 *attributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PurgeCollection(Collection c, SInt32 whichAttributes, SInt32 matchingAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void PurgeCollectionTag(Collection c, CollectionTag tag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void EmptyCollection(Collection c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FlattenCollection(Collection c, CollectionFlattenUPP flattenProc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FlattenPartialCollection(Collection c, CollectionFlattenUPP flattenProc, void *refCon, SInt32 whichAttributes, SInt32 matchingAttributes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UnflattenCollection(Collection c, CollectionFlattenUPP flattenProc, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern CollectionExceptionUPP GetCollectionExceptionProc(Collection c) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SetCollectionExceptionProc(Collection c, CollectionExceptionUPP exceptionProc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Collection GetNewCollection(SInt16 collectionID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AddCollectionItemHdl(Collection aCollection, CollectionTag tag, SInt32 id, Handle itemData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCollectionItemHdl(Collection aCollection, CollectionTag tag, SInt32 id, Handle itemData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ReplaceIndexedCollectionItemHdl(Collection aCollection, SInt32 index, Handle itemData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIndexedCollectionItemHdl(Collection aCollection, SInt32 index, Handle itemData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FlattenCollectionToHdl(Collection aCollection, Handle flattened) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UnflattenCollectionFromHdl(Collection aCollection, Handle flattened) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __COLLECTIONS__ */
