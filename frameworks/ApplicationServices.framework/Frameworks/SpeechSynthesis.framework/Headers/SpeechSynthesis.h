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

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct VoiceSpec VoiceSpec;
typedef struct VoiceFileInfo VoiceFileInfo;
typedef struct SpeechStatusInfo SpeechStatusInfo;
typedef struct VoiceDescription VoiceDescription;
typedef struct SpeechChannelRecord SpeechChannelRecord;
typedef struct PhonemeInfo PhonemeInfo;
typedef struct PhonemeDescriptor PhonemeDescriptor;
typedef struct SpeechXtndData SpeechXtndData;
typedef struct DelimiterInfo DelimiterInfo;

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

typedef SpeechChannelRecord *SpeechChannel;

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
