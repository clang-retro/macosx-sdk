/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/QuickTime/QuickTimeMusic*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __QUICKTIMEMUSIC__
#define __QUICKTIMEMUSIC__

#include <CoreServices/CoreServices.h>
#include <ApplicationServices/ApplicationServices.h>
#include <AvailabilityMacros.h>
#include <Carbon/Carbon.h>
#include <QuickTime/ImageCompression.h>
#include <QuickTime/Movies.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct ToneDescription ToneDescription;
typedef struct NoteRequestInfo NoteRequestInfo;
typedef struct NoteRequest NoteRequest;
typedef struct SynthesizerConnections SynthesizerConnections;
typedef struct SynthesizerDescription SynthesizerDescription;
typedef struct KnobDescription KnobDescription;
typedef struct InstrumentAboutInfo InstrumentAboutInfo;
typedef struct InstrumentInfoRecord InstrumentInfoRecord;
typedef struct InstrumentInfoList InstrumentInfoList;
typedef struct MusicMIDIPacket MusicMIDIPacket;
typedef struct QTMIDIPort QTMIDIPort;
typedef struct QTMIDIPortList QTMIDIPortList;
typedef struct TuneStatus TuneStatus;
typedef struct GCInstrumentData GCInstrumentData;
typedef struct GCPart GCPart;
typedef struct GenericKnobDescription GenericKnobDescription;
typedef struct GenericKnobDescriptionList GenericKnobDescriptionList;

enum {
    kMusicComponentType = 'musi',
    kInstrumentComponentType = 'inst',
    kNoteAllocatorComponentType = 'nota',
    kTunePlayerComponentType = 'tune',
    kQTMIDIComponentType = 'midi',
};

enum {
    kSoftSynthComponentSubType = 'ss  ',
    kGMSynthComponentSubType = 'gm  ',
    kOMSComponentSubType = 'OMS ',
    kFMSComponentSubType = 'FMS ',
    kMIDIManagerComponentSubType = 'mmgr',
    kOSXMIDIComponentSubType = 'osxm',
};

typedef ComponentInstance MusicComponent;

typedef ComponentInstance NoteAllocator;

typedef ComponentInstance TunePlayer;

typedef ComponentInstance QTMIDIComponent;

typedef struct OpaqueNoteChannel *NoteChannel;

typedef long MusicController;

typedef Handle AtomicInstrument;

typedef Ptr AtomicInstrumentPtr;

#if !__LP64__
struct ToneDescription {
    OSType synthesizerType;
    Str31 synthesizerName;
    Str31 instrumentName;
    long instrumentNumber;
    long gmNumber;
};
#endif

#if !__LP64__
struct NoteRequestInfo {
    UInt8 flags;
    UInt8 midiChannelAssignment;
    BigEndianShort polyphony;
    BigEndianFixed typicalPolyphony;
};
#endif

#if !__LP64__
struct NoteRequest {
    NoteRequestInfo info;
    ToneDescription tone;
};
#endif

enum {
    kNoteRequestNoGM = 1,
    kNoteRequestNoSynthType = 2,
    kNoteRequestSynthMustMatch = 4,
};

#if !__LP64__
struct SynthesizerConnections {
    OSType clientID;
    OSType inputPortID;
    OSType outputPortID;
    long midiChannel;
    long flags;
    long unique;
    long reserved1;
    long reserved2;
};
#endif

#if !__LP64__
struct SynthesizerDescription {
    OSType synthesizerType;
    Str31 name;
    unsigned long flags;
    unsigned long voiceCount;
    unsigned long partCount;
    unsigned long instrumentCount;
    unsigned long modifiableInstrumentCount;
    unsigned long channelMask;
    unsigned long drumPartCount;
    unsigned long drumCount;
    unsigned long modifiableDrumCount;
    unsigned long drumChannelMask;
    unsigned long outputCount;
    unsigned long latency;
    unsigned long controllers[4];
    unsigned long gmInstruments[4];
    unsigned long gmDrums[4];
};
#endif

enum {
    kSynthesizerDynamicVoice = 1,
    kSynthesizerUsesMIDIPort = 2,
    kSynthesizerMicrotone = 4,
    kSynthesizerHasSamples = 8,
    kSynthesizerMixedDrums = 16,
    kSynthesizerSoftware = 32,
    kSynthesizerHardware = 64,
    kSynthesizerDynamicChannel = 128,
    kSynthesizerHogsSystemChannel = 256,
    kSynthesizerHasSystemChannel = 512,
    kSynthesizerSlowSetPart = 1024,
    kSynthesizerOffline = 2048,
    kSynthesizerGM = 16384,
    kSynthesizerDLS = 32768,
    kSynthesizerSoundLocalization = 65536,
};

#if !__LP64__
struct KnobDescription {
    Str63 name;
    long lowValue;
    long highValue;
    long defaultValue;
    long flags;
    long knobID;
};
#endif

#if !__LP64__
struct InstrumentAboutInfo {
    PicHandle smallPict;
    PicHandle largePict;
    Handle text;
    StScrpHandle styleText;
};
#endif

#if !__LP64__
struct InstrumentInfoRecord {
    long instrumentNumber;
    long flags;
    long toneNameIndex;
    long itxtNameAtomID;
};
#endif

typedef InstrumentInfoRecord *InstrumentInfoRecordPtr;

#if !__LP64__
struct InstrumentInfoList {
    long recordCount;
    Handle toneNames;
    QTAtomContainer itxtNames;
    InstrumentInfoRecord info[1];
};
#endif

typedef InstrumentInfoList *InstrumentInfoListPtr;

typedef InstrumentInfoListPtr *InstrumentInfoListHandle;

#if !__LP64__
struct MusicMIDIPacket {
    unsigned short length;
    unsigned long reserved;
    UInt8 data[249];
};
#endif

#if !__LP64__
struct QTMIDIPort {
    SynthesizerConnections portConnections;
    Str63 portName;
};
#endif

#if !__LP64__
struct QTMIDIPortList {
    short portCount;
    QTMIDIPort port[1];
};
#endif

typedef QTMIDIPortList *QTMIDIPortListPtr;

typedef QTMIDIPortListPtr *QTMIDIPortListHandle;

#if !__LP64__
struct TuneStatus {
    unsigned long *tune;
    unsigned long *tunePtr;
    TimeValue time;
    short queueCount;
    short queueSpots;
    TimeValue queueTime;
    long reserved[3];
};
#endif

typedef ComponentResult (*MusicMIDISendProcPtr)(ComponentInstance ci, long refCon, MusicMIDIPacket *mmp);
typedef MusicMIDISendProcPtr MusicMIDISendUPP;
extern MusicMIDISendUPP NewMusicMIDISendUPP(MusicMIDISendProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMusicMIDISendUPP(MusicMIDISendUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeMusicMIDISendUPP(ComponentInstance ci, long refCon, MusicMIDIPacket *mmp, MusicMIDISendUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*MusicMIDIReadHookProcPtr)(MusicMIDIPacket *mp, long myRefCon);
typedef MusicMIDIReadHookProcPtr MusicMIDIReadHookUPP;
extern MusicMIDIReadHookUPP NewMusicMIDIReadHookUPP(MusicMIDIReadHookProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMusicMIDIReadHookUPP(MusicMIDIReadHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeMusicMIDIReadHookUPP(MusicMIDIPacket *mp, long myRefCon, MusicMIDIReadHookUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef ComponentResult (*MusicOfflineDataProcPtr)(Ptr SoundData, long numBytes, long myRefCon);
typedef MusicOfflineDataProcPtr MusicOfflineDataUPP;
extern MusicOfflineDataUPP NewMusicOfflineDataUPP(MusicOfflineDataProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeMusicOfflineDataUPP(MusicOfflineDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern ComponentResult InvokeMusicOfflineDataUPP(Ptr SoundData, long numBytes, long myRefCon, MusicOfflineDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*TuneCallBackProcPtr)(const TuneStatus *status, long refCon);
typedef TuneCallBackProcPtr TuneCallBackUPP;
extern TuneCallBackUPP NewTuneCallBackUPP(TuneCallBackProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeTuneCallBackUPP(TuneCallBackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeTuneCallBackUPP(const TuneStatus *status, long refCon, TuneCallBackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*TunePlayCallBackProcPtr)(unsigned long *event, long seed, long refCon);
typedef TunePlayCallBackProcPtr TunePlayCallBackUPP;
extern TunePlayCallBackUPP NewTunePlayCallBackUPP(TunePlayCallBackProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeTunePlayCallBackUPP(TunePlayCallBackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeTunePlayCallBackUPP(unsigned long *event, long seed, long refCon, TunePlayCallBackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

enum {
    kControllerModulationWheel = 1,
    kControllerBreath = 2,
    kControllerFoot = 4,
    kControllerPortamentoTime = 5,
    kControllerVolume = 7,
    kControllerBalance = 8,
    kControllerPan = 10,
    kControllerExpression = 11,
    kControllerPitchBend = 32,
    kControllerAfterTouch = 33,
    kControllerPartTranspose = 40,
    kControllerTuneTranspose = 41,
    kControllerPartVolume = 42,
    kControllerTuneVolume = 43,
    kControllerSustain = 64,
    kControllerPortamento = 65,
    kControllerSostenuto = 66,
    kControllerSoftPedal = 67,
    kControllerReverb = 91,
    kControllerTremolo = 92,
    kControllerChorus = 93,
    kControllerCeleste = 94,
    kControllerPhaser = 95,
};

enum {
    kTuneStartNow = 1,
    kTuneDontClipNotes = 2,
    kTuneExcludeEdgeNotes = 4,
    kTuneQuickStart = 8,
    kTuneLoopUntil = 16,
    kTunePlayDifference = 32,
    kTunePlayConcurrent = 64,
    kTuneStartNewMaster = 16384,
};

enum {
    kTuneStopFade = 1,
    kTuneStopSustain = 2,
    kTuneStopInstant = 4,
    kTuneStopReleaseChannels = 8,
};

extern ComponentResult MusicGetDescription(MusicComponent mc, SynthesizerDescription *sd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetPart(MusicComponent mc, long part, long *midiChannel, long *polyphony) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicSetPart(MusicComponent mc, long part, long midiChannel, long polyphony) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicSetPartInstrumentNumber(MusicComponent mc, long part, long instrumentNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicSetPartInstrumentNumberInterruptSafe(MusicComponent mc, long part, long instrumentNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetPartInstrumentNumber(MusicComponent mc, long part) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicStorePartInstrument(MusicComponent mc, long part, long instrumentNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetPartAtomicInstrument(MusicComponent mc, long part, AtomicInstrument *ai, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicSetPartAtomicInstrument(MusicComponent mc, long part, AtomicInstrumentPtr aiP, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetPartKnob(MusicComponent mc, long knobID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicSetPartKnob(MusicComponent mc, long knobID, long knobValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetKnob(MusicComponent mc, long knobID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicSetKnob(MusicComponent mc, long knobID, long knobValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetPartName(MusicComponent mc, long part, StringPtr name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicSetPartName(MusicComponent mc, long part, StringPtr name) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicFindTone(MusicComponent mc, ToneDescription *td, long *libraryIndexOut, unsigned long *fit) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicPlayNote(MusicComponent mc, long part, long pitch, long velocity) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicResetPart(MusicComponent mc, long part) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicSetPartController(MusicComponent mc, long part, MusicController controllerNumber, long controllerValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetPartController(MusicComponent mc, long part, MusicController controllerNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetMIDIProc(MusicComponent mc, MusicMIDISendUPP *midiSendProc, long *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicSetMIDIProc(MusicComponent mc, MusicMIDISendUPP midiSendProc, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetInstrumentNames(MusicComponent mc, long modifiableInstruments, Handle *instrumentNames, Handle *instrumentCategoryLasts, Handle *instrumentCategoryNames) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetDrumNames(MusicComponent mc, long modifiableInstruments, Handle *instrumentNumbers, Handle *instrumentNames) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetMasterTune(MusicComponent mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicSetMasterTune(MusicComponent mc, long masterTune) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetInstrumentAboutInfo(MusicComponent mc, long part, InstrumentAboutInfo *iai) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetDeviceConnection(MusicComponent mc, long index, long *id1, long *id2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicUseDeviceConnection(MusicComponent mc, long id1, long id2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetKnobSettingStrings(MusicComponent mc, long knobIndex, long isGlobal, Handle *settingsNames, Handle *settingsCategoryLasts, Handle *settingsCategoryNames) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetMIDIPorts(MusicComponent mc, long *inputPortCount, long *outputPortCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicSendMIDI(MusicComponent mc, long portIndex, MusicMIDIPacket *mp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicStartOffline(MusicComponent mc, unsigned long *numChannels, UnsignedFixed *sampleRate, unsigned short *sampleSize, MusicOfflineDataUPP dataProc, long dataProcRefCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicSetOfflineTimeTo(MusicComponent mc, long newTimeStamp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetInstrumentKnobDescription(MusicComponent mc, long knobIndex, KnobDescription *mkd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetDrumKnobDescription(MusicComponent mc, long knobIndex, KnobDescription *mkd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetKnobDescription(MusicComponent mc, long knobIndex, KnobDescription *mkd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetInfoText(MusicComponent mc, long selector, Handle *textH, Handle *styleH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetInstrumentInfo(MusicComponent mc, long getInstrumentInfoFlags, InstrumentInfoListHandle *infoListH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicTask(MusicComponent mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicSetPartSoundLocalization(MusicComponent mc, long part, Handle data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGenericConfigure(MusicComponent mc, long mode, long flags, long baseResID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGenericSetResourceNumbers(MusicComponent mc, Handle resourceIDH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicDerivedOpenResFile(MusicComponent mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicDerivedCloseResFile(MusicComponent mc, short resRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicDerivedMIDISend(MusicComponent mc, MusicMIDIPacket *packet) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicMediaGetIndexedTunePlayer(ComponentInstance ti, long sampleDescIndex, ComponentInstance *tp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NARegisterMusicDevice(NoteAllocator na, OSType synthType, Str31 name, SynthesizerConnections *connections) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAUnregisterMusicDevice(NoteAllocator na, long index) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAGetRegisteredMusicDevice(NoteAllocator na, long index, OSType *synthType, Str31 name, SynthesizerConnections *connections, MusicComponent *mc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NASaveMusicConfiguration(NoteAllocator na) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NANewNoteChannel(NoteAllocator na, NoteRequest *noteRequest, NoteChannel *outChannel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NADisposeNoteChannel(NoteAllocator na, NoteChannel noteChannel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAGetNoteChannelInfo(NoteAllocator na, NoteChannel noteChannel, long *index, long *part) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAPrerollNoteChannel(NoteAllocator na, NoteChannel noteChannel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAUnrollNoteChannel(NoteAllocator na, NoteChannel noteChannel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NASetNoteChannelVolume(NoteAllocator na, NoteChannel noteChannel, Fixed volume) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAResetNoteChannel(NoteAllocator na, NoteChannel noteChannel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAPlayNote(NoteAllocator na, NoteChannel noteChannel, long pitch, long velocity) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NASetController(NoteAllocator na, NoteChannel noteChannel, long controllerNumber, long controllerValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NASetKnob(NoteAllocator na, NoteChannel noteChannel, long knobNumber, long knobValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAFindNoteChannelTone(NoteAllocator na, NoteChannel noteChannel, ToneDescription *td, long *instrumentNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NASetInstrumentNumber(NoteAllocator na, NoteChannel noteChannel, long instrumentNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NASetInstrumentNumberInterruptSafe(NoteAllocator na, NoteChannel noteChannel, long instrumentNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAPickInstrument(NoteAllocator na, ModalFilterUPP filterProc, StringPtr prompt, ToneDescription *sd, unsigned long flags, long refCon, long reserved1, long reserved2) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAPickArrangement(NoteAllocator na, ModalFilterUPP filterProc, StringPtr prompt, long zero1, long zero2, Track t, StringPtr songName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAStuffToneDescription(NoteAllocator na, long gmNumber, ToneDescription *td) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NACopyrightDialog(NoteAllocator na, PicHandle p, StringPtr author, StringPtr copyright, StringPtr other, StringPtr title, ModalFilterUPP filterProc, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAGetIndNoteChannel(NoteAllocator na, long index, NoteChannel *nc, long *seed) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAGetMIDIPorts(NoteAllocator na, QTMIDIPortListHandle *inputPorts, QTMIDIPortListHandle *outputPorts) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAGetNoteRequest(NoteAllocator na, NoteChannel noteChannel, NoteRequest *nrOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NASendMIDI(NoteAllocator na, NoteChannel noteChannel, MusicMIDIPacket *mp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAPickEditInstrument(NoteAllocator na, ModalFilterUPP filterProc, StringPtr prompt, long refCon, NoteChannel nc, AtomicInstrument ai, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NANewNoteChannelFromAtomicInstrument(NoteAllocator na, AtomicInstrumentPtr instrument, long flags, NoteChannel *outChannel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NASetAtomicInstrument(NoteAllocator na, NoteChannel noteChannel, AtomicInstrumentPtr instrument, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAGetKnob(NoteAllocator na, NoteChannel noteChannel, long knobNumber, long *knobValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NATask(NoteAllocator na) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NASetNoteChannelBalance(NoteAllocator na, NoteChannel noteChannel, long balance) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NASetNoteChannelSoundLocalization(NoteAllocator na, NoteChannel noteChannel, Handle data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAGetController(NoteAllocator na, NoteChannel noteChannel, long controllerNumber, long *controllerValue) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAGetDefaultMIDIInput(NoteAllocator na, SynthesizerConnections *sc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NASetDefaultMIDIInput(NoteAllocator na, SynthesizerConnections *sc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NAUseDefaultMIDIInput(NoteAllocator na, MusicMIDIReadHookUPP readHook, long refCon, unsigned long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult NALoseDefaultMIDIInput(NoteAllocator na) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneSetHeader(TunePlayer tp, unsigned long *header) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneGetTimeBase(TunePlayer tp, TimeBase *tb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneSetTimeScale(TunePlayer tp, TimeScale scale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneGetTimeScale(TunePlayer tp, TimeScale *scale) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneGetIndexedNoteChannel(TunePlayer tp, long i, NoteChannel *nc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneQueue(TunePlayer tp, unsigned long *tune, Fixed tuneRate, unsigned long tuneStartPosition, unsigned long tuneStopPosition, unsigned long queueFlags, TuneCallBackUPP callBackProc, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneInstant(TunePlayer tp, unsigned long *tune, unsigned long tunePosition) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneGetStatus(TunePlayer tp, TuneStatus *status) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneStop(TunePlayer tp, long stopFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneSetVolume(TunePlayer tp, Fixed volume) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneGetVolume(TunePlayer tp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TunePreroll(TunePlayer tp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneUnroll(TunePlayer tp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneSetNoteChannels(TunePlayer tp, unsigned long count, NoteChannel *noteChannelList, TunePlayCallBackUPP playCallBackProc, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneSetPartTranspose(TunePlayer tp, unsigned long part, long transpose, long velocityShift) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NoteAllocator TuneGetNoteAllocator(TunePlayer tp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneSetSofter(TunePlayer tp, long softer) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneTask(TunePlayer tp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneSetBalance(TunePlayer tp, long balance) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneSetSoundLocalization(TunePlayer tp, Handle data) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneSetHeaderWithSize(TunePlayer tp, unsigned long *header, unsigned long size) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneSetPartMix(TunePlayer tp, unsigned long partNumber, long volume, long balance, long mixFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult TuneGetPartMix(TunePlayer tp, unsigned long partNumber, long *volumeOut, long *balanceOut, long *mixFlagsOut) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTMIDIGetMIDIPorts(QTMIDIComponent ci, QTMIDIPortListHandle *inputPorts, QTMIDIPortListHandle *outputPorts) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTMIDIUseSendPort(QTMIDIComponent ci, long portIndex, long inUse) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTMIDISendMIDI(QTMIDIComponent ci, long portIndex, MusicMIDIPacket *mp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult InstrumentInitialize(ComponentInstance ci, long initFormat, void *initParams) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult InstrumentGetInst(ComponentInstance ci, long instID, AtomicInstrument *atomicInst, long flags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult InstrumentGetInfo(ComponentInstance ci, long getInstrumentInfoFlags, InstrumentInfoListHandle *instInfo) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult InstrumentOpenComponentResFile(ComponentInstance ci, short *resFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult InstrumentCloseComponentResFile(ComponentInstance ci, short resFile) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult InstrumentGetComponentRefCon(ComponentInstance ci, void **refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult InstrumentSetComponentRefCon(ComponentInstance ci, void *refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult InstrumentGetSynthesizerType(ComponentInstance ci, OSType *synthesizerType) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetInstrumentKnobDescriptionObsolete(MusicComponent mc, long knobIndex, void *mkd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetDrumKnobDescriptionObsolete(MusicComponent mc, long knobIndex, void *mkd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGetKnobDescriptionObsolete(MusicComponent mc, long knobIndex, void *mkd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult QTMIDIUseReceivePort(QTMIDIComponent ci, long portIndex, MusicMIDIReadHookUPP readHook, long refCon) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct GCInstrumentData {
    ToneDescription tone;
    long knobCount;
    long knob[1];
};
#endif

#if !__LP64__
struct GCPart {
    long hwInstrumentNumber;
    short controller[128];
    long volume;
    long polyphony;
    long midiChannel;
    GCInstrumentData id;
};
#endif

#if !__LP64__
struct GenericKnobDescription {
    KnobDescription kd;
    long hw1;
    long hw2;
    long hw3;
    long settingsID;
};
#endif

#if !__LP64__
struct GenericKnobDescriptionList {
    long knobCount;
    GenericKnobDescription knob[1];
};
#endif

typedef GenericKnobDescriptionList *GenericKnobDescriptionListPtr;

typedef GenericKnobDescriptionListPtr *GenericKnobDescriptionListHandle;

extern ComponentResult MusicGenericGetPart(MusicComponent mc, long partNumber, GCPart **part) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicGenericGetKnobList(MusicComponent mc, long knobType, GenericKnobDescriptionListHandle *gkdlH) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicDerivedSetKnob(MusicComponent mc, long knobType, long knobNumber, long knobValue, long partNumber, GCPart *p, GenericKnobDescription *gkd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicDerivedSetPart(MusicComponent mc, long partNumber, GCPart *p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicDerivedSetInstrument(MusicComponent mc, long partNumber, GCPart *p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicDerivedSetPartInstrumentNumber(MusicComponent mc, long partNumber, GCPart *p) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicDerivedSetMIDI(MusicComponent mc, MusicMIDISendUPP midiProc, long refcon, long midiChannel) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult MusicDerivedStorePartInstrument(MusicComponent mc, long partNumber, GCPart *p, long instrumentNumber) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __QUICKTIMEMUSIC__ */
