/*
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 *
 * Made by tools/gen-carbon.py of clang-retro/macosx-sdk from
 * headers/carbon/CarbonSound/Sound*.yaml. Do not change this file: change the
 * definitions and make the headers again.
 */

#ifndef __SOUND__
#define __SOUND__

#include <CoreServices/CoreServices.h>
#include <AvailabilityMacros.h>
#include <HIToolbox/Dialogs.h>

#ifdef __cplusplus
extern "C" {
#endif

#pragma options align=mac68k

typedef struct SndCommand SndCommand;
typedef struct SndChannel SndChannel;
typedef struct ModRef ModRef;
typedef struct SndListResource SndListResource;
typedef struct Snd2ListResource Snd2ListResource;
typedef struct SoundHeader SoundHeader;
typedef struct StateBlock StateBlock;
typedef struct LeftOverBlock LeftOverBlock;
typedef struct CmpSoundHeader CmpSoundHeader;
typedef struct ExtSoundHeader ExtSoundHeader;
typedef struct ConversionBlock ConversionBlock;
typedef struct SCStatus SCStatus;
typedef struct SMStatus SMStatus;
typedef struct AudioSelection AudioSelection;
typedef struct SoundInfoList SoundInfoList;
typedef struct SoundComponentData SoundComponentData;
typedef struct ExtendedSoundComponentData ExtendedSoundComponentData;
typedef struct SoundParamBlock SoundParamBlock;
typedef struct CompressionInfo CompressionInfo;
typedef struct SoundComponentLink SoundComponentLink;
typedef struct SPB SPB;

enum {
    soundListRsrc = 'snd ',
};

enum {
    rate32khz = 2097152000,
    rate22050hz = 1445068800,
    rate22khz = 1458473891,
    rate16khz = 1048576000,
    rate11khz = 729236945,
    rate11025hz = 722534400,
    rate8khz = 524288000,
};
#define rate48khz 0xBB800000U
#define rate44khz 0xAC440000U

enum {
    sampledSynth = 5,
    squareWaveSynth = 1,
    waveTableSynth = 3,
};

enum {
    kMiddleC = 60,
};

enum {
    kNoVolume = 0,
    kFullVolume = 256,
};

enum {
    stdQLength = 128,
};

enum {
    dataOffsetFlag = 32768,
};

enum {
    kUseOptionalOutputDevice = -1,
};

enum {
    notCompressed = 0,
    fixedCompression = -1,
    variableCompression = -2,
};

enum {
    twoToOne = 1,
    eightToThree = 2,
    threeToOne = 3,
    sixToOne = 4,
    sixToOnePacketSize = 8,
    threeToOnePacketSize = 16,
};

enum {
    stateBlockSize = 64,
    leftOverBlockSize = 32,
};

enum {
    firstSoundFormat = 1,
    secondSoundFormat = 2,
};

enum {
    dbBufferReady = 1,
    dbLastBuffer = 4,
};

enum {
    sysBeepDisable = 0,
    sysBeepEnable = 1,
    sysBeepSynchronous = 2,
};

enum {
    unitTypeNoSelection = 65535,
    unitTypeSeconds = 0,
};

enum {
    stdSH = 0,
    extSH = 255,
    cmpSH = 254,
};

enum {
    nullCmd = 0,
    initCmd = 1,
    freeCmd = 2,
    quietCmd = 3,
    flushCmd = 4,
    reInitCmd = 5,
    waitCmd = 10,
    pauseCmd = 11,
    resumeCmd = 12,
    callBackCmd = 13,
    syncCmd = 14,
    availableCmd = 24,
    versionCmd = 25,
    totalLoadCmd = 26,
    loadCmd = 27,
    freqDurationCmd = 40,
    restCmd = 41,
    freqCmd = 42,
    ampCmd = 43,
    timbreCmd = 44,
    getAmpCmd = 45,
    volumeCmd = 46,
    getVolumeCmd = 47,
    clockComponentCmd = 50,
    getClockComponentCmd = 51,
    scheduledSoundCmd = 52,
    linkSoundComponentsCmd = 53,
    waveTableCmd = 60,
    phaseCmd = 61,
    soundCmd = 80,
    bufferCmd = 81,
    rateCmd = 82,
    continueCmd = 83,
    doubleBufferCmd = 84,
    getRateCmd = 85,
    rateMultiplierCmd = 86,
    getRateMultiplierCmd = 87,
    sizeCmd = 90,
    convertCmd = 91,
};

enum {
    initChanLeft = 2,
    initChanRight = 3,
    initNoInterp = 4,
    initNoDrop = 8,
    initMono = 128,
    initStereo = 192,
    initMACE3 = 768,
    initMACE6 = 1024,
    initPanMask = 3,
    initSRateMask = 48,
    initStereoMask = 192,
    initCompMask = 65280,
};

enum {
    kSoundNotCompressed = 'NONE',
    k8BitOffsetBinaryFormat = 'raw ',
    k16BitBigEndianFormat = 'twos',
    k16BitLittleEndianFormat = 'sowt',
    kFloat32Format = 'fl32',
    kFloat64Format = 'fl64',
    k24BitFormat = 'in24',
    k32BitFormat = 'in32',
    k32BitLittleEndianFormat = '23ni',
    kMACE3Compression = 'MAC3',
    kMACE6Compression = 'MAC6',
    kCDXA4Compression = 'cdx4',
    kCDXA2Compression = 'cdx2',
    kIMACompression = 'ima4',
    kULawCompression = 'ulaw',
    kALawCompression = 'alaw',
    kDVAudioFormat = 'dvca',
    kQDesignCompression = 'QDMC',
    kQDesign2Compression = 'QDM2',
    kQUALCOMMCompression = 'Qclp',
    kFullMPEGLay3Format = '.mp3',
    kMicrosoftADPCMFormat = 1836253186,
    kDVIIntelIMAFormat = 1836253201,
    kMPEGLayer3Format = 1836253269,
};

enum {
    kOffsetBinary = k8BitOffsetBinaryFormat,
    kTwosComplement = k16BitBigEndianFormat,
    kLittleEndianFormat = k16BitLittleEndianFormat,
};

enum {
    siActiveChannels = 'chac',
    siActiveLevels = 'lmac',
    siAGCOnOff = 'agc ',
    siAsync = 'asyn',
    siAVDisplayBehavior = 'avdb',
    siChannelAvailable = 'chav',
    siCompressionAvailable = 'cmav',
    siCompressionFactor = 'cmfa',
    siCompressionHeader = 'cmhd',
    siCompressionNames = 'cnam',
    siCompressionParams = 'evaw',
    siCompressionSampleRate = 'cprt',
    siCompressionChannels = 'cpct',
    siCompressionOutputSampleRate = 'cort',
    siCompressionInputRateList = 'crtl',
    siCompressionType = 'comp',
    siCompressionConfiguration = 'ccfg',
    siContinuous = 'cont',
    siDecompressionParams = 'wave',
    siDecompressionConfiguration = 'dcfg',
    siDecompressionOutputFormat = 'dcof',
    siDeviceBufferInfo = 'dbin',
    siDeviceConnected = 'dcon',
    siDeviceIcon = 'icon',
    siDeviceName = 'name',
    siEQSpectrumBands = 'eqsb',
    siEQSpectrumLevels = 'eqlv',
    siEQSpectrumOnOff = 'eqlo',
    siEQSpectrumResolution = 'eqrs',
    siEQToneControlGain = 'eqtg',
    siEQToneControlOnOff = 'eqtc',
    siHardwareBalance = 'hbal',
    siHardwareBalanceSteps = 'hbls',
    siHardwareBass = 'hbas',
    siHardwareBassSteps = 'hbst',
    siHardwareBusy = 'hwbs',
    siHardwareFormat = 'hwfm',
    siHardwareMute = 'hmut',
    siHardwareMuteNoPrefs = 'hmnp',
    siHardwareTreble = 'htrb',
    siHardwareTrebleSteps = 'hwts',
    siHardwareVolume = 'hvol',
    siHardwareVolumeSteps = 'hstp',
    siHeadphoneMute = 'pmut',
    siHeadphoneVolume = 'pvol',
    siHeadphoneVolumeSteps = 'hdst',
    siInputAvailable = 'inav',
    siInputGain = 'gain',
    siInputSource = 'sour',
    siInputSourceNames = 'snam',
    siLevelMeterOnOff = 'lmet',
    siModemGain = 'mgai',
    siMonitorAvailable = 'mnav',
    siMonitorSource = 'mons',
    siNumberChannels = 'chan',
    siOptionsDialog = 'optd',
    siOSTypeInputSource = 'inpt',
    siOSTypeInputAvailable = 'inav',
    siOutputDeviceName = 'onam',
    siPlayThruOnOff = 'plth',
    siPostMixerSoundComponent = 'psmx',
    siPreMixerSoundComponent = 'prmx',
    siQuality = 'qual',
    siRateMultiplier = 'rmul',
    siRecordingQuality = 'qual',
    siSampleRate = 'srat',
    siSampleRateAvailable = 'srav',
    siSampleSize = 'ssiz',
    siSampleSizeAvailable = 'ssav',
    siSetupCDAudio = 'sucd',
    siSetupModemAudio = 'sumd',
    siSlopeAndIntercept = 'flap',
    siSoundClock = 'sclk',
    siUseThisSoundClock = 'sclc',
    siSpeakerMute = 'smut',
    siSpeakerVolume = 'svol',
    siSSpCPULoadLimit = '3dll',
    siSSpLocalization = '3dif',
    siSSpSpeakerSetup = '3dst',
    siStereoInputGain = 'sgai',
    siSubwooferMute = 'bmut',
    siTerminalType = 'ttyp',
    siTwosComplementOnOff = 'twos',
    siVendorProduct = 'vpro',
    siVolume = 'volu',
    siVoxRecordInfo = 'voxr',
    siVoxStopInfo = 'voxs',
    siWideStereo = 'wide',
    siSupportedExtendedFlags = 'exfl',
    siRateConverterRollOffSlope = 'rcdb',
    siOutputLatency = 'olte',
    siHALAudioDeviceID = 'hlid',
    siHALAudioDeviceUniqueID = 'huid',
    siClientAcceptsVBR = 'cvbr',
    siSourceIsExhausted = 'srcx',
    siMediaContextID = 'uuid',
    siCompressionMaxPacketSize = 'cmxp',
};

enum {
    siCloseDriver = 'clos',
    siInitializeDriver = 'init',
    siPauseRecording = 'paus',
    siUserInterruptProc = 'user',
};

enum {
    siBestQuality = 'best',
    siBetterQuality = 'betr',
    siGoodQuality = 'good',
    siNoneQuality = 'none',
};

enum {
    siDeviceIsConnected = 1,
    siDeviceNotConnected = 0,
    siDontKnowIfConnected = -1,
    siReadPermission = 0,
    siWritePermission = 1,
};

#if !__LP64__
struct SndCommand {
    unsigned short cmd;
    short param1;
    long param2;
};
#endif

typedef struct SndChannel *SndChannelPtr;

typedef void (*SndCallBackProcPtr)(SndChannelPtr chan, SndCommand *cmd);
typedef SndCallBackProcPtr SndCallBackUPP;
extern SndCallBackUPP NewSndCallBackUPP(SndCallBackProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSndCallBackUPP(SndCallBackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeSndCallBackUPP(SndChannelPtr chan, SndCommand *cmd, SndCallBackUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct SndChannel {
    SndChannelPtr nextChan;
    Ptr firstMod;
    SndCallBackUPP callBack;
    long userInfo;
    long wait;
    SndCommand cmdInProgress;
    short flags;
    short qLength;
    short qHead;
    short qTail;
    SndCommand queue[128];
};
#endif

#if !__LP64__
struct ModRef {
    unsigned short modNumber;
    long modInit;
};
#endif

#if !__LP64__
struct SndListResource {
    short format;
    short numModifiers;
    ModRef modifierPart[1];
    short numCommands;
    SndCommand commandPart[1];
    UInt8 dataPart[1];
};
#endif

typedef SndListResource *SndListPtr;

typedef SndListPtr *SndListHandle;

typedef SndListHandle SndListHndl;

#if !__LP64__
struct Snd2ListResource {
    short format;
    short refCount;
    short numCommands;
    SndCommand commandPart[1];
    UInt8 dataPart[1];
};
#endif

typedef Snd2ListResource *Snd2ListPtr;

typedef Snd2ListPtr *Snd2ListHandle;

typedef Snd2ListHandle Snd2ListHndl;

#if !__LP64__
struct SoundHeader {
    Ptr samplePtr;
    unsigned long length;
    UnsignedFixed sampleRate;
    unsigned long loopStart;
    unsigned long loopEnd;
    UInt8 encode;
    UInt8 baseFrequency;
    UInt8 sampleArea[1];
};
#endif

typedef SoundHeader *SoundHeaderPtr;

#if !__LP64__
struct StateBlock {
    short stateVar[64];
};
#endif

typedef StateBlock *StateBlockPtr;

#if !__LP64__
struct LeftOverBlock {
    unsigned long count;
    SInt8 sampleArea[32];
};
#endif

typedef LeftOverBlock *LeftOverBlockPtr;

#if !__LP64__
struct CmpSoundHeader {
    Ptr samplePtr;
    unsigned long numChannels;
    UnsignedFixed sampleRate;
    unsigned long loopStart;
    unsigned long loopEnd;
    UInt8 encode;
    UInt8 baseFrequency;
    unsigned long numFrames;
    extended80 AIFFSampleRate;
    Ptr markerChunk;
    OSType format;
    unsigned long futureUse2;
    StateBlockPtr stateVars;
    LeftOverBlockPtr leftOverSamples;
    short compressionID;
    unsigned short packetSize;
    unsigned short snthID;
    unsigned short sampleSize;
    UInt8 sampleArea[1];
};
#endif

typedef CmpSoundHeader *CmpSoundHeaderPtr;

#if !__LP64__
struct ExtSoundHeader {
    Ptr samplePtr;
    unsigned long numChannels;
    UnsignedFixed sampleRate;
    unsigned long loopStart;
    unsigned long loopEnd;
    UInt8 encode;
    UInt8 baseFrequency;
    unsigned long numFrames;
    extended80 AIFFSampleRate;
    Ptr markerChunk;
    Ptr instrumentChunks;
    Ptr AESRecording;
    unsigned short sampleSize;
    unsigned short futureUse1;
    unsigned long futureUse2;
    unsigned long futureUse3;
    unsigned long futureUse4;
    UInt8 sampleArea[1];
};
#endif

typedef ExtSoundHeader *ExtSoundHeaderPtr;

#if !__LP64__
struct ConversionBlock {
    short destination;
    short unused;
    CmpSoundHeaderPtr inputPtr;
    CmpSoundHeaderPtr outputPtr;
};
#endif

typedef ConversionBlock *ConversionBlockPtr;

#if !__LP64__
struct SCStatus {
    UnsignedFixed scStartTime;
    UnsignedFixed scEndTime;
    UnsignedFixed scCurrentTime;
    Boolean scChannelBusy;
    Boolean scChannelDisposed;
    Boolean scChannelPaused;
    Boolean scUnused;
    unsigned long scChannelAttributes;
    long scCPULoad;
};
#endif

typedef SCStatus *SCStatusPtr;

#if !__LP64__
struct SMStatus {
    short smMaxCPULoad;
    short smNumChannels;
    short smCurCPULoad;
};
#endif

typedef SMStatus *SMStatusPtr;

#if !__LP64__
struct AudioSelection {
    long unitType;
    UnsignedFixed selStart;
    UnsignedFixed selEnd;
};
#endif

typedef AudioSelection *AudioSelectionPtr;

#if !__LP64__
struct SoundInfoList {
    short count;
    Handle infoHandle;
};
#endif

typedef SoundInfoList *SoundInfoListPtr;

#if !__LP64__
struct SoundComponentData {
    long flags;
    OSType format;
    short numChannels;
    short sampleSize;
    UnsignedFixed sampleRate;
    long sampleCount;
    Byte *buffer;
    long reserved;
};
#endif

typedef SoundComponentData *SoundComponentDataPtr;

#if !__LP64__
struct ExtendedSoundComponentData {
    SoundComponentData desc;
    long recordSize;
    long extendedFlags;
    long bufferSize;
};
#endif

typedef ExtendedSoundComponentData *ExtendedSoundComponentDataPtr;

typedef struct SoundParamBlock *SoundParamBlockPtr;

typedef Boolean (*SoundParamProcPtr)(SoundParamBlockPtr *pb);
typedef SoundParamProcPtr SoundParamUPP;
extern SoundParamUPP NewSoundParamUPP(SoundParamProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSoundParamUPP(SoundParamUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeSoundParamUPP(SoundParamBlockPtr *pb, SoundParamUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct SoundParamBlock {
    long recordSize;
    SoundComponentData desc;
    UnsignedFixed rateMultiplier;
    short leftVolume;
    short rightVolume;
    long quality;
    ComponentInstance filter;
    SoundParamUPP moreRtn;
    SoundParamUPP completionRtn;
    long refCon;
    short result;
};
#endif

#if !__LP64__
struct CompressionInfo {
    long recordSize;
    OSType format;
    short compressionID;
    unsigned short samplesPerPacket;
    unsigned short bytesPerPacket;
    unsigned short bytesPerFrame;
    unsigned short bytesPerSample;
    unsigned short futureUse1;
};
#endif

typedef CompressionInfo *CompressionInfoPtr;

typedef CompressionInfoPtr *CompressionInfoHandle;

typedef struct SoundSourceOpaque *SoundSource;

typedef SoundSource *SoundSourcePtr;

#if !__LP64__
struct SoundComponentLink {
    ComponentDescription description;
    SoundSource mixerID;
    SoundSource *linkID;
};
#endif

typedef SoundComponentLink *SoundComponentLinkPtr;

typedef struct SPB *SPBPtr;

typedef void (*SICompletionProcPtr)(SPBPtr inParamPtr);
typedef SICompletionProcPtr SICompletionUPP;
extern SICompletionUPP NewSICompletionUPP(SICompletionProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSICompletionUPP(SICompletionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeSICompletionUPP(SPBPtr inParamPtr, SICompletionUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

typedef void (*SIInterruptProcPtr)(SPBPtr inParamPtr, Ptr dataBuffer, short peakAmplitude, long sampleSize);
typedef SIInterruptProcPtr SIInterruptUPP;
extern SIInterruptUPP NewSIInterruptUPP(SIInterruptProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSIInterruptUPP(SIInterruptUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void InvokeSIInterruptUPP(SPBPtr inParamPtr, Ptr dataBuffer, short peakAmplitude, long sampleSize, SIInterruptUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#if !__LP64__
struct SPB {
    long inRefNum;
    unsigned long count;
    unsigned long milliseconds;
    unsigned long bufferLength;
    Ptr bufferPtr;
    SICompletionUPP completionRoutine;
    SIInterruptUPP interruptRoutine;
    long userLong;
    OSErr error;
    long unused1;
};
#endif

typedef struct OpaqueSoundConverter *SoundConverter;

typedef Boolean (*SoundConverterFillBufferDataProcPtr)(SoundComponentDataPtr *data, void *refCon);
typedef SoundConverterFillBufferDataProcPtr SoundConverterFillBufferDataUPP;
extern SoundConverterFillBufferDataUPP NewSoundConverterFillBufferDataUPP(SoundConverterFillBufferDataProcPtr userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern void DisposeSoundConverterFillBufferDataUPP(SoundConverterFillBufferDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;
extern Boolean InvokeSoundConverterFillBufferDataUPP(SoundComponentDataPtr *data, void *refCon, SoundConverterFillBufferDataUPP userUPP) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SysBeep(short duration) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SndDoCommand(SndChannelPtr chan, const SndCommand *cmd, Boolean noWait) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SndDoImmediate(SndChannelPtr chan, const SndCommand *cmd) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SndNewChannel(SndChannelPtr *chan, short synth, long init, SndCallBackUPP userRoutine) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SndDisposeChannel(SndChannelPtr chan, Boolean quietNow) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SndPlay(SndChannelPtr chan, SndListHandle sndHandle, Boolean async) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NumVersion SndSoundManagerVersion(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SndChannelStatus(SndChannelPtr chan, short theLength, SCStatusPtr theStatus) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SndManagerStatus(short theLength, SMStatusPtr theStatus) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern void SndGetSysBeepState(short *sysBeepState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SndSetSysBeepState(short sysBeepState) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetSysBeepVolume(long *level) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetSysBeepVolume(long level) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetDefaultOutputVolume(long *level) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetDefaultOutputVolume(long level) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetSoundHeaderOffset(SndListHandle sndHandle, long *offset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCompressionInfo(short compressionID, OSType format, short numChannels, short sampleSize, CompressionInfoPtr cp) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetSoundPreference(OSType theType, Str255 name, Handle settings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetSoundPreference(OSType theType, Str255 name, Handle settings) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr OpenMixerSoundComponent(SoundComponentDataPtr outputDescription, long outputFlags, ComponentInstance *mixerComponent) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr CloseMixerSoundComponent(ComponentInstance ci) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SndGetInfo(SndChannelPtr chan, OSType selector, void *infoPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SndSetInfo(SndChannelPtr chan, OSType selector, const void *infoPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetSoundOutputInfo(Component outputDevice, OSType selector, void *infoPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetSoundOutputInfo(Component outputDevice, OSType selector, const void *infoPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr GetCompressionName(OSType compressionType, Str255 compressionName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SoundConverterOpen(const SoundComponentData *inputFormat, const SoundComponentData *outputFormat, SoundConverter *sc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SoundConverterClose(SoundConverter sc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SoundConverterGetBufferSizes(SoundConverter sc, unsigned long inputBytesTarget, unsigned long *inputFrames, unsigned long *inputBytes, unsigned long *outputBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SoundConverterBeginConversion(SoundConverter sc) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SoundConverterConvertBuffer(SoundConverter sc, const void *inputPtr, unsigned long inputFrames, void *outputPtr, unsigned long *outputFrames, unsigned long *outputBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SoundConverterEndConversion(SoundConverter sc, void *outputPtr, unsigned long *outputFrames, unsigned long *outputBytes) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SoundConverterGetInfo(SoundConverter sc, OSType selector, void *infoPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SoundConverterSetInfo(SoundConverter sc, OSType selector, void *infoPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SoundConverterFillBuffer(SoundConverter sc, SoundConverterFillBufferDataUPP fillBufferDataUPP, void *fillBufferDataRefCon, void *outputBuffer, unsigned long outputBufferByteSize, unsigned long *bytesWritten, unsigned long *framesWritten, unsigned long *outputFlags) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SoundManagerGetInfo(OSType selector, void *infoPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SoundManagerSetInfo(OSType selector, const void *infoPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SoundComponentInitOutputDevice(ComponentInstance ti, long actions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SoundComponentSetSource(ComponentInstance ti, SoundSource sourceID, ComponentInstance source) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SoundComponentGetSource(ComponentInstance ti, SoundSource sourceID, ComponentInstance *source) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SoundComponentGetSourceData(ComponentInstance ti, SoundComponentDataPtr *sourceData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SoundComponentSetOutput(ComponentInstance ti, SoundComponentDataPtr requested, SoundComponentDataPtr *actual) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SoundComponentAddSource(ComponentInstance ti, SoundSource *sourceID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SoundComponentRemoveSource(ComponentInstance ti, SoundSource sourceID) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SoundComponentGetInfo(ComponentInstance ti, SoundSource sourceID, OSType selector, void *infoPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SoundComponentSetInfo(ComponentInstance ti, SoundSource sourceID, OSType selector, void *infoPtr) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SoundComponentStartSource(ComponentInstance ti, short count, SoundSource *sources) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SoundComponentStopSource(ComponentInstance ti, short count, SoundSource *sources) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SoundComponentPauseSource(ComponentInstance ti, short count, SoundSource *sources) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SoundComponentPlaySourceBuffer(ComponentInstance ti, SoundSource sourceID, SoundParamBlockPtr pb, long actions) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SndRecord(ModalFilterUPP filterProc, Point corner, OSType quality, SndListHandle *sndHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern NumVersion SPBVersion(void) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SPBSignInDevice(short deviceRefNum, ConstStr255Param deviceName) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SPBSignOutDevice(short deviceRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SPBGetIndexedDevice(short count, Str255 deviceName, Handle *deviceIconHandle) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SPBOpenDevice(ConstStr255Param deviceName, short permission, long *inRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SPBCloseDevice(long inRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SPBRecord(SPBPtr inParamPtr, Boolean asynchFlag) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SPBPauseRecording(long inRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SPBResumeRecording(long inRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SPBStopRecording(long inRefNum) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SPBGetRecordingStatus(long inRefNum, short *recordingStatus, short *meterLevel, unsigned long *totalSamplesToRecord, unsigned long *numberOfSamplesRecorded, unsigned long *totalMsecsToRecord, unsigned long *numberOfMsecsRecorded) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SPBGetDeviceInfo(long inRefNum, OSType infoType, void *infoData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SPBSetDeviceInfo(long inRefNum, OSType infoType, void *infoData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SPBMillisecondsToBytes(long inRefNum, long *milliseconds) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SPBBytesToMilliseconds(long inRefNum, long *byteCount) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetupSndHeader(SndListHandle sndHandle, short numChannels, UnsignedFixed sampleRate, short sampleSize, OSType compressionType, short baseNote, unsigned long numBytes, short *headerLen) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr SetupAIFFHeader(short fRefNum, short numChannels, UnsignedFixed sampleRate, short sampleSize, OSType compressionType, unsigned long numBytes, unsigned long numFrames) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ParseAIFFHeader(short fRefNum, SoundComponentData *sndInfo, unsigned long *numFrames, unsigned long *dataOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern OSErr ParseSndHeader(SndListHandle sndHandle, SoundComponentData *sndInfo, unsigned long *numFrames, unsigned long *dataOffset) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SndInputReadAsync(ComponentInstance self, SPBPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SndInputReadSync(ComponentInstance self, SPBPtr pb) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SndInputPauseRecording(ComponentInstance self) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SndInputResumeRecording(ComponentInstance self) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SndInputStopRecording(ComponentInstance self) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SndInputGetStatus(ComponentInstance self, short *recordingStatus, unsigned long *totalSamplesToRecord, unsigned long *numberOfSamplesRecorded) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SndInputGetDeviceInfo(ComponentInstance self, OSType infoType, void *infoData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SndInputSetDeviceInfo(ComponentInstance self, OSType infoType, void *infoData) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

extern ComponentResult SndInputInitHardware(ComponentInstance self) AVAILABLE_MAC_OS_X_VERSION_10_0_AND_LATER;

#pragma options align=reset

#ifdef __cplusplus
}
#endif

#endif /* __SOUND__ */
