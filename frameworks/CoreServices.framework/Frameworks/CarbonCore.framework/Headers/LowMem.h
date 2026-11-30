/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonCore/LowMem*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __LOWMEM__
#define __LOWMEM__

#include <CarbonCore/ConditionalMacros.h>
#include <CarbonCore/MacTypes.h>
#include <CarbonCore/MacErrors.h>
#include <AvailabilityMacros.h>
#include <CarbonCore/MacMemory.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


extern SInt16 LMGetApFontID(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetApFontID(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern THz LMGetApplZone(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetApplZone(THz value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetBootDrive(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetBootDrive(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetBufPtr(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetBufPtr(Ptr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 LMGetBufTgDate(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetBufTgDate(SInt32 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetBufTgFBkNum(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetBufTgFBkNum(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetBufTgFFlg(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetBufTgFFlg(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 LMGetBufTgFNum(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetBufTgFNum(SInt32 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetCPUFlag(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetCPUFlag(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetCurApRefNum(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetCurApRefNum(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetCurPageOption(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetCurPageOption(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetCurPitch(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetCurPitch(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetCurStackBase(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetCurStackBase(Ptr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 LMGetDefltStack(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetDefltStack(SInt32 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle LMGetGZMoveHnd(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetGZMoveHnd(Handle value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle LMGetGZRootHnd(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetGZRootHnd(Handle value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetHeapEnd(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetHeapEnd(Ptr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetHighHeapMark(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetHighHeapMark(Ptr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetIntlSpec(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetIntlSpec(Ptr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetKeyCache(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetKeyCache(Ptr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetMemErr(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetMemErr(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetMemTop(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetMemTop(Ptr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 LMGetMinStack(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetMinStack(SInt32 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 LMGetMinusOne(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetMinusOne(SInt32 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 LMGetOneOne(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetOneOne(SInt32 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetPrintErr(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetPrintErr(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetQDExist(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetQDExist(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetResErr(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetResErr(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetResLoad(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetResLoad(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetResOneDeep(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetResOneDeep(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt32 LMGetRndSeed(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetRndSeed(SInt32 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetSEvtEnb(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetSEvtEnb(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetScrDmpEnb(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetScrDmpEnb(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetSdVolume(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetSdVolume(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetSoundActive(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetSoundActive(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetSoundBase(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetSoundBase(Ptr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetSoundLevel(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetSoundLevel(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetSoundPtr(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetSoundPtr(Ptr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetSysFontFam(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetSysFontFam(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetSysFontSize(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetSysFontSize(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetSysMap(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetSysMap(SInt16 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern THz LMGetSysZone(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetSysZone(THz value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetTmpResLoad(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetTmpResLoad(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UniversalProcPtr LMGetToExtFS(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetToExtFS(UniversalProcPtr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UniversalProcPtr LMGetJStash(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetJStash(UniversalProcPtr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UniversalProcPtr LMGetDskSwtchHook(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetDskSwtchHook(UniversalProcPtr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UInt8 LMGetWWExist(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern StringPtr LMGetCurApName(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetCurApName(ConstStr31Param curApNameValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern StringPtr LMGetFinderName(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetFinderName(ConstStr15Param finderNameValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern StringPtr LMGetSysResName(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetSysResName(ConstStr15Param sysResNameValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetToolScratch(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetToolScratch(const void *toolScratchValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern UniversalProcPtr LMGetLvl2DT(short vectorNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetLvl2DT(UniversalProcPtr lvl2DTValue, short vectorNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 LMGetApFontIDNoInit(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern SInt16 LMGetSysFontFamNoInit(void) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern UInt8 LMGetBrianBits(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetBrianBits(UInt8 value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetDiskFormatingHFSDefaults(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetDiskFormatingHFSDefaults(Ptr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle LMGetHSCHndl(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetHSCHndl(Handle value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetItlSysCachePtr(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetItlSysCachePtr(Ptr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetLangMapPtr(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetLangMapPtr(Ptr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Handle LMGetROMMapHndl(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetROMMapHndl(Handle value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetScriptMapPtr(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetScriptMapPtr(Ptr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Ptr LMGetStackLowPoint(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void LMSetStackLowPoint(Ptr value) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __LOWMEM__ */
