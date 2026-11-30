/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/Finder*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __FINDER__
#define __FINDER__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/OSUtils.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct DTPBRec DTPBRec;

#if !__LP64__
struct DTPBRec {
    QElemPtr qLink;
    SInt16 qType;
    SInt16 ioTrap;
    Ptr ioCmdAddr;
    ProcPtr ioCompletion;
    OSErr ioResult;
    StringPtr ioNamePtr;
    SInt16 ioVRefNum;
    SInt16 ioDTRefNum;
    SInt16 ioIndex;
    SInt32 ioTagInfo;
    Ptr ioDTBuffer;
    SInt32 ioDTReqCount;
    SInt32 ioDTActCount;
    SignedByte filler1;
    SignedByte ioIconType;
    SInt16 filler2;
    SInt32 ioDirID;
    OSType ioFileCreator;
    OSType ioFileType;
    SInt32 ioFiller3;
    SInt32 ioDTLgLen;
    SInt32 ioDTPyLen;
    SInt16 ioFiller4[14];
    SInt32 ioAPPLParID;
};
#endif

typedef DTPBRec *DTPBRecPtr;

typedef DTPBRec *DTPBPtr;

extern OSErr PBDTGetPath(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTCloseDown(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTAddIconSync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTAddIconAsync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTGetIconSync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTGetIconAsync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTGetIconInfoSync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTGetIconInfoAsync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTAddAPPLSync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTAddAPPLAsync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTRemoveAPPLSync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTRemoveAPPLAsync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTGetAPPLSync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTGetAPPLAsync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTSetCommentSync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTSetCommentAsync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTRemoveCommentSync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTRemoveCommentAsync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTGetCommentSync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTGetCommentAsync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTFlushSync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTFlushAsync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTResetSync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTResetAsync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTGetInfoSync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTGetInfoAsync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTOpenInform(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTDeleteSync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PBDTDeleteAsync(DTPBPtr dtp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __FINDER__ */
