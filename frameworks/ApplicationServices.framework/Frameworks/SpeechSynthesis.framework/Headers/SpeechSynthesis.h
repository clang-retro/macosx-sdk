/*
 * SPDX-License-Identifier: MIT AND Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/SpeechSynthesis/SpeechSynthesis*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 * Parts of the definitions come from Multiversal Interfaces
 * (LICENSES/COPYING.multiversal).
 */

#ifndef __SPEECHSYNTHESIS__
#define __SPEECHSYNTHESIS__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct SpeechErrorInfo SpeechErrorInfo;
typedef struct SpeechVersionInfo SpeechVersionInfo;
typedef struct VoiceSpec VoiceSpec;
typedef struct VoiceFileInfo VoiceFileInfo;
typedef struct SpeechStatusInfo SpeechStatusInfo;
typedef struct VoiceDescription VoiceDescription;
typedef struct SpeechChannelRecord SpeechChannelRecord;
typedef struct PhonemeInfo PhonemeInfo;
typedef struct PhonemeDescriptor PhonemeDescriptor;
typedef struct SpeechXtndData SpeechXtndData;
typedef struct DelimiterInfo DelimiterInfo;

enum {
    kTextToSpeechSynthType = 'ttsc',
    kTextToSpeechVoiceType = 'ttvd',
    kTextToSpeechVoiceFileType = 'ttvf',
    kTextToSpeechVoiceBundleType = 'ttvb',
};

enum {
    kNoEndingProsody = 1,
    kNoSpeechInterrupt = 2,
    kPreflightThenPause = 4,
};

enum {
    kImmediate = 0,
    kEndOfWord = 1,
    kEndOfSentence = 2,
};

enum {
    soStatus = 'stat',
    soErrors = 'erro',
    soInputMode = 'inpt',
    soCharacterMode = 'char',
    soNumberMode = 'nmbr',
    soRate = 'rate',
    soPitchBase = 'pbas',
    soPitchMod = 'pmod',
    soVolume = 'volm',
    soSynthType = 'vers',
    soRecentSync = 'sync',
    soPhonemeSymbols = 'phsy',
    soCurrentVoice = 'cvox',
    soCommandDelimiter = 'dlim',
    soReset = 'rset',
    soCurrentA5 = 'myA5',
    soRefCon = 'refc',
    soTextDoneCallBack = 'tdcb',
    soSpeechDoneCallBack = 'sdcb',
    soSyncCallBack = 'sycb',
    soErrorCallBack = 'ercb',
    soPhonemeCallBack = 'phcb',
    soWordCallBack = 'wdcb',
    soSynthExtension = 'xtnd',
    soSoundOutput = 'sndo',
    soOutputToFileWithCFURL = 'opaf',
};

enum {
    modeText = 'TEXT',
    modePhonemes = 'PHON',
    modeNormal = 'NORM',
    modeLiteral = 'LTRL',
};

enum {
    soVoiceDescription = 'info',
    soVoiceFile = 'fref',
};

enum {
    kNeuter = 0,
    kMale = 1,
    kFemale = 2,
};

struct SpeechErrorInfo {
    SInt16 count;
    OSErr oldest;
#if __LP64__
    long oldPos;
#else
    SInt32 oldPos;
#endif
    OSErr newest;
#if __LP64__
    long newPos;
#else
    SInt32 newPos;
#endif
};

struct SpeechVersionInfo {
    OSType synthType;
    OSType synthSubType;
    OSType synthManufacturer;
    SInt32 synthFlags;
    NumVersion synthVersion;
};

typedef SpeechChannelRecord *SpeechChannel;

typedef void (*SpeechTextDoneProcPtr)(SpeechChannel chan, long refCon, const void **nextBuf, unsigned long *byteLen, long *controlFlags);
typedef SpeechTextDoneProcPtr SpeechTextDoneUPP;
extern SpeechTextDoneUPP NewSpeechTextDoneUPP(SpeechTextDoneProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSpeechTextDoneUPP(SpeechTextDoneUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeSpeechTextDoneUPP(SpeechChannel chan, long refCon, const void **nextBuf, unsigned long *byteLen, long *controlFlags, SpeechTextDoneUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*SpeechDoneProcPtr)(SpeechChannel chan, long refCon);
typedef SpeechDoneProcPtr SpeechDoneUPP;
extern SpeechDoneUPP NewSpeechDoneUPP(SpeechDoneProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSpeechDoneUPP(SpeechDoneUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeSpeechDoneUPP(SpeechChannel chan, long refCon, SpeechDoneUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*SpeechSyncProcPtr)(SpeechChannel chan, long refCon, OSType syncMessage);
typedef SpeechSyncProcPtr SpeechSyncUPP;
extern SpeechSyncUPP NewSpeechSyncUPP(SpeechSyncProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSpeechSyncUPP(SpeechSyncUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeSpeechSyncUPP(SpeechChannel chan, long refCon, OSType syncMessage, SpeechSyncUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*SpeechErrorProcPtr)(SpeechChannel chan, long refCon, OSErr theError, long bytePos);
typedef SpeechErrorProcPtr SpeechErrorUPP;
extern SpeechErrorUPP NewSpeechErrorUPP(SpeechErrorProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSpeechErrorUPP(SpeechErrorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeSpeechErrorUPP(SpeechChannel chan, long refCon, OSErr theError, long bytePos, SpeechErrorUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*SpeechPhonemeProcPtr)(SpeechChannel chan, long refCon, short phonemeOpcode);
typedef SpeechPhonemeProcPtr SpeechPhonemeUPP;
extern SpeechPhonemeUPP NewSpeechPhonemeUPP(SpeechPhonemeProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSpeechPhonemeUPP(SpeechPhonemeUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeSpeechPhonemeUPP(SpeechChannel chan, long refCon, short phonemeOpcode, SpeechPhonemeUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*SpeechWordProcPtr)(SpeechChannel chan, long refCon, unsigned long wordPos, unsigned short wordLen);
typedef SpeechWordProcPtr SpeechWordUPP;
extern SpeechWordUPP NewSpeechWordUPP(SpeechWordProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSpeechWordUPP(SpeechWordUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeSpeechWordUPP(SpeechChannel chan, long refCon, unsigned long wordPos, unsigned short wordLen, SpeechWordUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*SpeechWordCFProcPtr)(SpeechChannel chan, long refCon, CFStringRef aString, CFRange wordRange);
typedef SpeechWordCFProcPtr SpeechWordCFUPP;

extern OSErr SpeakCFString(SpeechChannel chan, CFStringRef aString, CFDictionaryRef options) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSErr UseSpeechDictionary(SpeechChannel chan, CFDictionaryRef speechDictionary) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSErr CopyPhonemesFromText(SpeechChannel chan, CFStringRef text, CFStringRef *phonemes) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSErr CopySpeechProperty(SpeechChannel chan, CFStringRef property, CFTypeRef *object) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern OSErr SetSpeechProperty(SpeechChannel chan, CFStringRef property, CFTypeRef object) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechStatusProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechErrorsProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechInputModeProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechCharacterModeProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechNumberModeProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechRateProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechPitchBaseProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechPitchModProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechVolumeProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechSynthesizerInfoProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechRecentSyncProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechPhonemeSymbolsProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechCurrentVoiceProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechCommandDelimiterProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechResetProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechOutputToFileURLProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechRefConProperty AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechTextDoneCallBack AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechSpeechDoneCallBack AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechSyncCallBack AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechPhonemeCallBack AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechErrorCallBack AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechWordCallBack AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechErrorCFCallBack AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechWordCFCallBack AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechModeText AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechModePhoneme AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechModeNormal AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechModeLiteral AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechNoEndingProsody AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechNoSpeechInterrupt AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechPreflightThenPause AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechStatusOutputBusy AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechStatusOutputPaused AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechStatusNumberOfCharactersLeft AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechStatusPhonemeCode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechErrorCount AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechErrorOldest AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechErrorOldestCharacterOffset AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechErrorNewest AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechErrorNewestCharacterOffset AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechSynthesizerInfoIdentifier AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechSynthesizerInfoVersion AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechPhonemeInfoOpcode AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechPhonemeInfoSymbol AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechPhonemeInfoExample AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechPhonemeInfoHiliteStart AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechPhonemeInfoHiliteEnd AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechVoiceCreator AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechVoiceID AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechCommandPrefix AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechCommandSuffix AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechDictionaryLocaleIdentifier AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechDictionaryModificationDate AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechDictionaryPronunciations AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechDictionaryAbbreviations AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechDictionaryEntrySpelling AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechDictionaryEntryPhonemes AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechErrorCallbackSpokenString AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern const CFStringRef kSpeechErrorCallbackCharacterOffset AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern OSErr SpeechSynthesisRegisterModuleURL(CFURLRef url) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
extern OSErr SpeechSynthesisUnregisterModuleURL(CFURLRef url) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
extern const CFStringRef kSpeechOutputToExtAudioFileProperty AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
extern const CFStringRef kSpeechOutputToAudioDeviceProperty AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
extern const CFStringRef kSpeechPhonemeOptionsProperty AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
extern const CFStringRef kSpeechAudioUnitProperty AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
extern const CFStringRef kSpeechAudioGraphProperty AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
extern const CFStringRef kSpeechModeTune AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

struct VoiceSpec {
    OSType creator;
    OSType id;
};

typedef VoiceSpec *VoiceSpecPtr;

struct VoiceFileInfo {
    FSSpec fileSpec;
    UInt16 resID;
};

struct SpeechStatusInfo {
    Boolean outputBusy;
    Boolean outputPaused;
    SInt32 inputBytesLeft;
    SInt16 phonemeCode;
};

struct VoiceDescription {
    SInt32 length;
    VoiceSpec voice;
    SInt32 version;
    Str63 name;
    Str255 comment;
    SInt16 gender;
    SInt16 age;
    SInt16 script;
    SInt16 language;
    SInt16 region;
    SInt32 reserved[4];
};

struct SpeechChannelRecord {
    SInt32 data[1];
};

struct PhonemeInfo {
    SInt16 opcode;
    Str15 phStr;
    Str31 exampleStr;
    SInt16 hiliteStart;
    SInt16 hiliteEnd;
};

struct PhonemeDescriptor {
    SInt16 phonemeCount;
    PhonemeInfo thePhonemes[1];
};

struct SpeechXtndData {
    OSType synthCreator;
    Byte synthData[2];
};

struct DelimiterInfo {
    Byte startDelimiter[2];
    Byte endDelimiter[2];
};

extern NumVersion SpeechManagerVersion(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 SpeechBusy(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern SInt16 SpeechBusySystemWide(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CountVoices(SInt16 *numVoices) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr DisposeSpeechChannel(SpeechChannel chan) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SpeakString(ConstStringPtr textToBeSpoken) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr StopSpeech(SpeechChannel chan) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ContinueSpeech(SpeechChannel chan) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetIndVoice(SInt16 index, VoiceSpec *voice) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr NewSpeechChannel(VoiceSpec *voice, SpeechChannel *chan) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr StopSpeechAt(SpeechChannel chan, SInt32 whereToStop) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr PauseSpeechAt(SpeechChannel chan, SInt32 whereToPause) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetSpeechRate(SpeechChannel chan, Fixed rate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetSpeechRate(SpeechChannel chan, Fixed *rate) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetSpeechPitch(SpeechChannel chan, Fixed pitch) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetSpeechPitch(SpeechChannel chan, Fixed *pitch) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr UseDictionary(SpeechChannel chan, Handle dictionary) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr MakeVoiceSpec(OSType creator, OSType id, VoiceSpec *voice) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetVoiceDescription(const VoiceSpec *voice, VoiceDescription *info, SInt32 infoLength) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetVoiceInfo(const VoiceSpec *voice, OSType selector, void *voiceInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SpeakText(SpeechChannel chan, const void *textBuf, UInt32 textBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetSpeechInfo(SpeechChannel chan, OSType selector, const void *speechInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetSpeechInfo(SpeechChannel chan, OSType selector, void *speechInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SpeakBuffer(SpeechChannel chan, const void *textBuf, UInt32 textBytes, SInt32 controlFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr TextToPhonemes(SpeechChannel chan, const void *textBuf, UInt32 textBytes, Handle phonemeBuf, SInt32 *phonemeBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __SPEECHSYNTHESIS__ */
