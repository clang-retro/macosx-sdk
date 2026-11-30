/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/AVLTree*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __AVLTREE__
#define __AVLTREE__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


enum {
    errItemAlreadyInTree = -960,
    errNotValidTree = -961,
    errItemNotFoundInTree = -962,
    errCanNotInsertWhileWalkProcInProgress = -963,
    errTreeIsLocked = -964,
};

typedef struct OpaqueAVLTreeStruct *AVLTreePtr;

enum {
    kAVLPreOrder = 0,
    kAVLInOrder = 1,
    kAVLPostOrder = 2,
};

typedef UInt16 AVLVisitStage;

enum {
    kLeftToRight = 0,
    kRightToLeft = 1,
};

typedef UInt16 AVLOrder;

enum {
    kAVLIsTree = 0,
    kAVLIsLeftBranch = 1,
    kAVLIsRightBranch = 2,
    kAVLIsLeaf = 3,
    kAVLNullNode = 4,
};

typedef UInt16 AVLNodeType;

typedef SInt32 (*AVLCompareItemsProcPtr)(AVLTreePtr tree, const void *i1, const void *i2, AVLNodeType nd_typ);
typedef AVLCompareItemsProcPtr AVLCompareItemsUPP;
extern AVLCompareItemsUPP NewAVLCompareItemsUPP(AVLCompareItemsProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeAVLCompareItemsUPP(AVLCompareItemsUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern SInt32 InvokeAVLCompareItemsUPP(AVLTreePtr tree, const void *i1, const void *i2, AVLNodeType nd_typ, AVLCompareItemsUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef UInt32 (*AVLItemSizeProcPtr)(AVLTreePtr tree, const void *itemPtr);
typedef AVLItemSizeProcPtr AVLItemSizeUPP;
extern AVLItemSizeUPP NewAVLItemSizeUPP(AVLItemSizeProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeAVLItemSizeUPP(AVLItemSizeUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern UInt32 InvokeAVLItemSizeUPP(AVLTreePtr tree, const void *itemPtr, AVLItemSizeUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*AVLDisposeItemProcPtr)(AVLTreePtr tree, const void *dataP);
typedef AVLDisposeItemProcPtr AVLDisposeItemUPP;
extern AVLDisposeItemUPP NewAVLDisposeItemUPP(AVLDisposeItemProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeAVLDisposeItemUPP(AVLDisposeItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeAVLDisposeItemUPP(AVLTreePtr tree, const void *dataP, AVLDisposeItemUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef OSErr (*AVLWalkProcPtr)(AVLTreePtr tree, const void *dataP, AVLVisitStage visitStage, AVLNodeType node, UInt32 level, SInt32 balance, void *refCon);
typedef AVLWalkProcPtr AVLWalkUPP;
extern AVLWalkUPP NewAVLWalkUPP(AVLWalkProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeAVLWalkUPP(AVLWalkUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern OSErr InvokeAVLWalkUPP(AVLTreePtr tree, const void *dataP, AVLVisitStage visitStage, AVLNodeType node, UInt32 level, SInt32 balance, void *refCon, AVLWalkUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AVLInit(UInt32 flags, AVLCompareItemsUPP compareItemsProc, AVLItemSizeUPP sizeItemProc, AVLDisposeItemUPP disposeItemProc, void *refCon, AVLTreePtr *tree) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AVLDispose(AVLTreePtr *tree, AVLOrder order) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AVLWalk(AVLTreePtr tree, AVLWalkUPP walkProc, AVLOrder order, void *walkRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AVLCount(AVLTreePtr tree, UInt32 *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AVLGetIndItem(AVLTreePtr tree, UInt32 index, void *dataPtr, UInt32 *itemSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AVLInsert(AVLTreePtr tree, const void *data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AVLRemove(AVLTreePtr tree, const void *key, void *dataPtr, UInt32 *itemSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AVLFind(AVLTreePtr tree, const void *key, void *dataPtr, UInt32 *itemSize) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr AVLGetRefcon(AVLTreePtr tree, void **refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __AVLTREE__ */
