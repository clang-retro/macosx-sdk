/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/FindByContent/FindByContent*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __FINDBYCONTENT__
#define __FINDBYCONTENT__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k


typedef struct OpaqueFBCSearchSession *FBCSearchSession;

typedef struct OpaqueFBCSummaryRef *FBCSummaryRef;

typedef char *FBCWordItem;

typedef FBCWordItem *FBCWordList;

enum {
    kFBCphIndexing = 0,
    kFBCphFlushing = 1,
    kFBCphMerging = 2,
    kFBCphMakingIndexAccessor = 3,
    kFBCphCompacting = 4,
    kFBCphIndexWaiting = 5,
    kFBCphSearching = 6,
    kFBCphMakingAccessAccessor = 7,
    kFBCphAccessWaiting = 8,
    kFBCphSummarizing = 9,
    kFBCphIdle = 10,
    kFBCphCanceling = 11,
};

typedef Boolean (*FBCCallbackProcPtr)(UInt16 phase, float percentDone, void *data);
typedef FBCCallbackProcPtr FBCCallbackUPP;
extern FBCCallbackUPP NewFBCCallbackUPP(FBCCallbackProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeFBCCallbackUPP(FBCCallbackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeFBCCallbackUPP(UInt16 phase, float percentDone, void *data, FBCCallbackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef Boolean (*FBCHitTestProcPtr)(const FSRef *theFile, void *data);
typedef FBCHitTestProcPtr FBCHitTestUPP;
extern FBCHitTestUPP NewFBCHitTestUPP(FBCHitTestProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern void DisposeFBCHitTestUPP(FBCHitTestUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern Boolean InvokeFBCHitTestUPP(const FSRef *theFile, void *data, FBCHitTestUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern void FBCSetCallback(FBCCallbackUPP fn, void *data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void FBCSetHeapReservation(UInt32 bytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean FBCVolumeIsIndexed(SInt16 theVRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean FBCVolumeIsRemote(SInt16 theVRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCVolumeIndexTimeStamp(SInt16 theVRefNum, UInt32 *timeStamp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCVolumeIndexPhysicalSize(SInt16 theVRefNum, UInt32 *size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCCreateSearchSession(FBCSearchSession *searchSession) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCAddAllVolumesToSession(FBCSearchSession theSession, Boolean includeRemote) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCSetSessionVolumes(FBCSearchSession theSession, const SInt16 vRefNums[], UInt16 numVolumes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCAddVolumeToSession(FBCSearchSession theSession, SInt16 vRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCRemoveVolumeFromSession(FBCSearchSession theSession, SInt16 vRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCGetSessionVolumeCount(FBCSearchSession theSession, UInt16 *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCGetSessionVolumes(FBCSearchSession theSession, SInt16 vRefNums[], UInt16 *numVolumes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCCloneSearchSession(FBCSearchSession original, FBCSearchSession *clone) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCDestroySearchSession(FBCSearchSession theSession) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCSetSessionCallback(FBCSearchSession searchSession, FBCCallbackUPP fn, void *data) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr FBCSetSessionHitTest(FBCSearchSession theSession, FBCHitTestUPP fn, void *data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCDoQuerySearch(FBCSearchSession theSession, char *queryText, const FSSpec targetDirs[], UInt32 numTargets, UInt32 maxHits, UInt32 maxHitWords) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCDoCFStringSearch(FBCSearchSession theSession, CFStringRef queryString, const FSSpec targetDirs[], UInt32 numTargets, UInt32 maxHits, UInt32 maxHitWords) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCDoExampleSearch(FBCSearchSession theSession, const UInt32 *exampleHitNums, UInt32 numExamples, const FSSpec targetDirs[], UInt32 numTargets, UInt32 maxHits, UInt32 maxHitWords) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCBlindExampleSearch(const FSSpec examples[], UInt32 numExamples, const FSSpec targetDirs[], UInt32 numTargets, UInt32 maxHits, UInt32 maxHitWords, Boolean allIndexes, Boolean includeRemote, FBCSearchSession *theSession) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCGetHitCount(FBCSearchSession theSession, UInt32 *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCGetHitDocument(FBCSearchSession theSession, UInt32 hitNumber, FSSpec *theDocument) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCGetHitDocumentRef(FBCSearchSession theSession, UInt32 hitNumber, FSRef *theDocument) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCGetHitScore(FBCSearchSession theSession, UInt32 hitNumber, float *score) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCGetMatchedWords(FBCSearchSession theSession, UInt32 hitNumber, UInt32 *wordCount, FBCWordList *list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCGetTopicWords(FBCSearchSession theSession, UInt32 hitNumber, UInt32 *wordCount, FBCWordList *list) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCDestroyWordList(FBCWordList theList, UInt32 wordCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCReleaseSessionHits(FBCSearchSession theSession) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCSummarize(const void *inBuf, UInt32 inLength, void *outBuf, UInt32 *outLength, UInt32 *numSentences) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSStatus FBCGetSummaryOfCFString(CFStringRef inString, UInt32 inNumSentences, FBCSummaryRef *outSummary) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FBCGetSummarySentenceCount(FBCSummaryRef inSummary, UInt32 *outNumSentences) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus FBCDisposeSummary(FBCSummaryRef inSummary) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSErr FBCIndexItems(FSSpecArrayPtr theItems, UInt32 itemCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCIndexItemsInLanguages(FSSpecArrayPtr theItems, UInt32 itemCount, UInt32 languageHighBits, UInt32 languageLowBits) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCFindIndexFileFolderForFolder(const FSRef *inFolder, FSRef *outFolder) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr FBCDeleteIndexFileForFolder(const FSRef *folder) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020 && MAC_OS_X_VERSION_MAX_ALLOWED < 1040
extern OSErr FBCBlindExampleSearchWithCallback(const FSSpec examples[], UInt32 numExamples, const FSSpec targetDirs[], UInt32 numTargets, UInt32 maxHits, UInt32 maxHitWords, Boolean allIndexes, Boolean includeRemote, FBCSearchSession *theSession, FBCCallbackUPP callback, void *callbackData, FBCHitTestUPP userHitTest, void *userHitTestData) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020 && MAC_OS_X_VERSION_MAX_ALLOWED < 1040
extern OSStatus FBCSummarizeCFString(CFStringRef inString, CFStringRef *outString, UInt32 *numSentences) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020 && MAC_OS_X_VERSION_MAX_ALLOWED < 1040
extern OSStatus FBCGetSummarySentences(FBCSummaryRef summary, CFStringRef *outString, UInt32 *numSentences, Boolean paragraphs) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#endif

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __FINDBYCONTENT__ */
