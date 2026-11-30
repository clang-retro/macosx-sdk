/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/SpeechRecognition/SpeechRecognition*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __SPEECHRECOGNITION__
#define __SPEECHRECOGNITION__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct SRCallBackStruct SRCallBackStruct;
typedef struct SRCallBackParam SRCallBackParam;

enum {
    kSRDefaultRecognitionSystemID = 0,
};

enum {
    kSRDefaultSpeechSource = 0,
    kSRLiveDesktopSpeechSource = 'dklv',
    kSRCanned22kHzSpeechSource = 'ca22',
};

enum {
    kSRNotifyRecognitionBeginning = 1L << 0,
    kSRNotifyRecognitionDone = 1L << 1,
};

enum {
    kAESpeechSuite = 'sprc',
    kAESpeechDone = 'srsd',
    kAESpeechDetected = 'srbd',
    keySRRecognizer = 'krec',
    keySRSpeechResult = 'kspr',
    keySRSpeechStatus = 'ksst',
    typeSRRecognizer = 'trec',
    typeSRSpeechResult = 'tspr',
};

enum {
    kSRNotificationParam = 'noti',
    kSRCallBackParam = 'call',
    kSRSearchStatusParam = 'stat',
    kSRAutoFinishingParam = 'afin',
    kSRForegroundOnly = 'fgon',
    kSRBlockBackground = 'blbg',
    kSRBlockModally = 'blmd',
    kSRWantsResultTextDrawn = 'txfb',
    kSRWantsAutoFBGestures = 'dfbr',
    kSRSoundInVolume = 'volu',
    kSRReadAudioFSSpec = 'aurd',
    kSRCancelOnSoundOut = 'caso',
    kSRSpeedVsAccuracyParam = 'sped',
};

enum {
    kSRUseToggleListen = 0,
    kSRUsePushToTalk = 1,
};

enum {
    kSRListenKeyMode = 'lkmd',
    kSRListenKeyCombo = 'lkey',
    kSRListenKeyName = 'lnam',
    kSRKeyWord = 'kwrd',
    kSRKeyExpected = 'kexp',
};

enum {
    kSRIdleRecognizer = 1L << 0,
    kSRSearchInProgress = 1L << 1,
    kSRSearchWaitForAllClients = 1L << 2,
    kSRMustCancelSearch = 1L << 3,
    kSRPendingSearch = 1L << 4,
};

enum {
    kSRTEXTFormat = 'TEXT',
    kSRPhraseFormat = 'lmph',
    kSRPathFormat = 'lmpt',
    kSRLanguageModelFormat = 'lmfm',
};

enum {
    kSRSpelling = 'spel',
    kSRLMObjType = 'lmtp',
    kSRRefCon = 'refc',
    kSROptional = 'optl',
    kSREnabled = 'enbl',
    kSRRepeatable = 'rptb',
    kSRRejectable = 'rjbl',
    kSRRejectionLevel = 'rjct',
};

enum {
    kSRLanguageModelType = 'lmob',
    kSRPathType = 'path',
    kSRPhraseType = 'phra',
    kSRWordType = 'word',
};

enum {
    kSRDefaultRejectionLevel = 50,
};

typedef struct OpaqueSRSpeechObject *SRObject;

typedef SRObject SRRecognitionSystem;

typedef SRObject SRRecognizer;

typedef SRObject SRSpeechSource;

typedef SRSpeechSource SRRecognitionResult;

typedef SRObject SRLanguageObject;

typedef SRLanguageObject SRLanguageModel;

typedef SRLanguageObject SRPath;

typedef SRLanguageObject SRPhrase;

typedef SRLanguageObject SRWord;

typedef unsigned short SRSpeedSetting;

typedef unsigned short SRRejectionLevel;

struct SRCallBackStruct {
#if __LP64__
    SInt32 what;
#else
    long what;
#endif
    long message;
    SRRecognizer instance;
    OSErr status;
    short flags;
    long refCon;
};

typedef void (*SRCallBackProcPtr)(SRCallBackStruct *param);
typedef SRCallBackProcPtr SRCallBackUPP;
extern SRCallBackUPP NewSRCallBackUPP(SRCallBackProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSRCallBackUPP(SRCallBackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeSRCallBackUPP(SRCallBackStruct *param, SRCallBackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

struct SRCallBackParam {
    SRCallBackUPP callBack;
    long refCon;
};

extern OSErr SROpenRecognitionSystem(SRRecognitionSystem *system, OSType systemID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRCloseRecognitionSystem(SRRecognitionSystem system) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRSetProperty(SRObject srObject, OSType selector, const void *property, Size propertyLen) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRGetProperty(SRObject srObject, OSType selector, void *property, Size *propertyLen) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRReleaseObject(SRObject srObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRGetReference(SRObject srObject, SRObject *newObjectRef) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRNewRecognizer(SRRecognitionSystem system, SRRecognizer *recognizer, OSType sourceID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRStartListening(SRRecognizer recognizer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRStopListening(SRRecognizer recognizer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRSetLanguageModel(SRRecognizer recognizer, SRLanguageModel languageModel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRGetLanguageModel(SRRecognizer recognizer, SRLanguageModel *languageModel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRContinueRecognition(SRRecognizer recognizer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRCancelRecognition(SRRecognizer recognizer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRIdle(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRNewLanguageModel(SRRecognitionSystem system, SRLanguageModel *model, const void *name, Size nameLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRNewPath(SRRecognitionSystem system, SRPath *path) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRNewPhrase(SRRecognitionSystem system, SRPhrase *phrase, const void *text, Size textLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRNewWord(SRRecognitionSystem system, SRWord *word, const void *text, Size textLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRPutLanguageObjectIntoHandle(SRLanguageObject languageObject, Handle lobjHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRPutLanguageObjectIntoDataFile(SRLanguageObject languageObject, short fRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRNewLanguageObjectFromHandle(SRRecognitionSystem system, SRLanguageObject *languageObject, Handle lObjHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRNewLanguageObjectFromDataFile(SRRecognitionSystem system, SRLanguageObject *languageObject, short fRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SREmptyLanguageObject(SRLanguageObject languageObject) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRChangeLanguageObject(SRLanguageObject languageObject, const void *text, Size textLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRAddLanguageObject(SRLanguageObject base, SRLanguageObject addon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRAddText(SRLanguageObject base, const void *text, Size textLength, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRRemoveLanguageObject(SRLanguageObject base, SRLanguageObject toRemove) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRCountItems(SRObject container, long *count) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRGetIndexedItem(SRObject container, SRObject *item, long index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRSetIndexedItem(SRObject container, SRObject item, long index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRRemoveIndexedItem(SRObject container, long index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRDrawText(SRRecognizer recognizer, const void *dispText, Size dispLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRDrawRecognizedText(SRRecognizer recognizer, const void *dispText, Size dispLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRSpeakText(SRRecognizer recognizer, const void *speakText, Size speakLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRSpeakAndDrawText(SRRecognizer recognizer, const void *text, Size textLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRStopSpeech(SRRecognizer recognizer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern Boolean SRSpeechBusy(SRRecognizer recognizer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRProcessBegin(SRRecognizer recognizer, Boolean failed) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SRProcessEnd(SRRecognizer recognizer, Boolean failed) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __SPEECHRECOGNITION__ */
