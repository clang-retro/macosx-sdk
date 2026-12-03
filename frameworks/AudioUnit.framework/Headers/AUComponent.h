/*
 * AUComponent.h: the Audio Unit component interface.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Unit documentation.
 *
 * An audio unit is a Component Manager component. A host opens it,
 * sets its properties and parameters, and calls AudioUnitRender to
 * pull audio data through it.
 */
#ifndef __AUComponent_h__
#define __AUComponent_h__

#include <AvailabilityMacros.h>
#include <CoreServices/CoreServices.h>
#include <CoreAudio/CoreAudioTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

/* An audio unit: an instance of its component. */
typedef ComponentInstance AudioUnit;

/* The component types of audio units. */
enum {
	kAudioUnitType_Output = 'auou',
	kAudioUnitType_MusicDevice = 'aumu',
	kAudioUnitType_MusicEffect = 'aumf',
	kAudioUnitType_FormatConverter = 'aufc',
	kAudioUnitType_Effect = 'aufx',
	kAudioUnitType_Mixer = 'aumx',
	kAudioUnitType_Panner = 'aupn',
	kAudioUnitType_OfflineEffect = 'auol',
	kAudioUnitType_Generator = 'augn'
};

/* The manufacturer of the audio units of Apple. */
enum {
	kAudioUnitManufacturer_Apple = 'appl'
};

/* The subtypes of the audio units of Apple. */
enum {
	kAudioUnitSubType_GenericOutput = 'genr',
	kAudioUnitSubType_HALOutput = 'ahal',
	kAudioUnitSubType_DefaultOutput = 'def ',
	kAudioUnitSubType_SystemOutput = 'sys ',
	kAudioUnitSubType_DLSSynth = 'dls ',
	kAudioUnitSubType_AUConverter = 'conv',
	kAudioUnitSubType_Varispeed = 'vari',
	kAudioUnitSubType_DeferredRenderer = 'defr',
	kAudioUnitSubType_TimePitch = 'tmpt',
	kAudioUnitSubType_Splitter = 'splt',
	kAudioUnitSubType_Merger = 'merg',
	kAudioUnitSubType_Delay = 'dely',
	kAudioUnitSubType_LowPassFilter = 'lpas',
	kAudioUnitSubType_HighPassFilter = 'hpas',
	kAudioUnitSubType_BandPassFilter = 'bpas',
	kAudioUnitSubType_HighShelfFilter = 'hshf',
	kAudioUnitSubType_LowShelfFilter = 'lshf',
	kAudioUnitSubType_ParametricEQ = 'pmeq',
	kAudioUnitSubType_GraphicEQ = 'greq',
	kAudioUnitSubType_PeakLimiter = 'lmtr',
	kAudioUnitSubType_DynamicsProcessor = 'dcmp',
	kAudioUnitSubType_MultiBandCompressor = 'mcmp',
	kAudioUnitSubType_MatrixReverb = 'mrev',
	kAudioUnitSubType_SampleDelay = 'sdly',
	kAudioUnitSubType_AUFilter = 'filt',
	kAudioUnitSubType_NetSend = 'nsnd',
	kAudioUnitSubType_StereoMixer = 'smxr',
	kAudioUnitSubType_3DMixer = '3dmx',
	kAudioUnitSubType_MatrixMixer = 'mxmx',
	kAudioUnitSubType_NetReceive = 'nrcv',
	kAudioUnitSubType_ScheduledSoundPlayer = 'sspl',
	kAudioUnitSubType_AudioFilePlayer = 'afpl'
};

/* The flags of a render call. */
typedef UInt32 AudioUnitRenderActionFlags;
enum {
	kAudioUnitRenderAction_PreRender = (1L << 2),
	kAudioUnitRenderAction_PostRender = (1L << 3),
	kAudioUnitRenderAction_OutputIsSilence = (1L << 4),
	kAudioOfflineUnitRenderAction_Preflight = (1L << 5),
	kAudioOfflineUnitRenderAction_Render = (1L << 6),
	kAudioOfflineUnitRenderAction_Complete = (1L << 7),
	kAudioUnitRenderAction_PostRenderError = (1L << 8)
};

/* The error codes. */
enum {
	kAudioUnitErr_InvalidProperty = -10879,
	kAudioUnitErr_InvalidParameter = -10878,
	kAudioUnitErr_InvalidElement = -10877,
	kAudioUnitErr_NoConnection = -10876,
	kAudioUnitErr_FailedInitialization = -10875,
	kAudioUnitErr_TooManyFramesToProcess = -10874,
	kAudioUnitErr_IllegalInstrument = -10873,
	kAudioUnitErr_InstrumentTypeNotFound = -10872,
	kAudioUnitErr_InvalidFile = -10871,
	kAudioUnitErr_UnknownFileType = -10870,
	kAudioUnitErr_FileNotSpecified = -10869,
	kAudioUnitErr_FormatNotSupported = -10868,
	kAudioUnitErr_Uninitialized = -10867,
	kAudioUnitErr_InvalidScope = -10866,
	kAudioUnitErr_PropertyNotWritable = -10865,
	kAudioUnitErr_CannotDoInCurrentContext = -10863,
	kAudioUnitErr_InvalidPropertyValue = -10851,
	kAudioUnitErr_PropertyNotInUse = -10850,
	kAudioUnitErr_Initialized = -10849,
	kAudioUnitErr_InvalidOfflineRender = -10848,
	kAudioUnitErr_Unauthorized = -10847
};

/* The addresses of properties and parameters. */
typedef UInt32 AudioUnitPropertyID;
typedef UInt32 AudioUnitScope;
typedef UInt32 AudioUnitElement;
typedef UInt32 AudioUnitParameterID;
typedef Float32 AudioUnitParameterValue;

/* The kinds of parameter events. */
typedef UInt32 AUParameterEventType;
enum {
	kParameterEvent_Immediate = 1,
	kParameterEvent_Ramped = 2
};

/* A change of a parameter at a time in the next render call. */
typedef struct AudioUnitParameterEvent {
	AudioUnitScope scope;
	AudioUnitElement element;
	AudioUnitParameterID parameter;
	AUParameterEventType eventType;
	union {
		struct {
			SInt32 startBufferOffset;
			UInt32 durationInFrames;
			AudioUnitParameterValue startValue;
			AudioUnitParameterValue endValue;
		} ramp;
		struct {
			UInt32 bufferOffset;
			AudioUnitParameterValue value;
		} immediate;
	} eventValues;
} AudioUnitParameterEvent;

/* A parameter of an audio unit. */
typedef struct AudioUnitParameter {
	AudioUnit mAudioUnit;
	AudioUnitParameterID mParameterID;
	AudioUnitScope mScope;
	AudioUnitElement mElement;
} AudioUnitParameter;

/* A property of an audio unit. */
typedef struct AudioUnitProperty {
	AudioUnit mAudioUnit;
	AudioUnitPropertyID mPropertyID;
	AudioUnitScope mScope;
	AudioUnitElement mElement;
} AudioUnitProperty;

/* Gives audio data to an audio unit, or is told about a render call. */
typedef OSStatus (*AURenderCallback)(void *inRefCon, AudioUnitRenderActionFlags *ioActionFlags,
	const AudioTimeStamp *inTimeStamp, UInt32 inBusNumber, UInt32 inNumberFrames, AudioBufferList *ioData);

/* Called when a property of an audio unit changes. */
typedef void (*AudioUnitPropertyListenerProc)(void *inRefCon, AudioUnit inUnit, AudioUnitPropertyID inID,
	AudioUnitScope inScope, AudioUnitElement inElement);

extern OSStatus AudioUnitInitialize(AudioUnit inUnit);
extern OSStatus AudioUnitUninitialize(AudioUnit inUnit);
extern OSStatus AudioUnitGetPropertyInfo(AudioUnit inUnit, AudioUnitPropertyID inID, AudioUnitScope inScope, AudioUnitElement inElement, UInt32 *outDataSize, Boolean *outWritable);
extern OSStatus AudioUnitGetProperty(AudioUnit inUnit, AudioUnitPropertyID inID, AudioUnitScope inScope, AudioUnitElement inElement, void *outData, UInt32 *ioDataSize);
extern OSStatus AudioUnitSetProperty(AudioUnit inUnit, AudioUnitPropertyID inID, AudioUnitScope inScope, AudioUnitElement inElement, const void *inData, UInt32 inDataSize);
extern OSStatus AudioUnitAddPropertyListener(AudioUnit inUnit, AudioUnitPropertyID inID, AudioUnitPropertyListenerProc inProc, void *inProcUserData);
extern OSStatus AudioUnitRemovePropertyListener(AudioUnit inUnit, AudioUnitPropertyID inID, AudioUnitPropertyListenerProc inProc);
extern OSStatus AudioUnitRemovePropertyListenerWithUserData(AudioUnit inUnit, AudioUnitPropertyID inID, AudioUnitPropertyListenerProc inProc, void *inProcUserData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioUnitAddRenderNotify(AudioUnit inUnit, AURenderCallback inProc, void *inProcUserData) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioUnitRemoveRenderNotify(AudioUnit inUnit, AURenderCallback inProc, void *inProcUserData) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioUnitGetParameter(AudioUnit inUnit, AudioUnitParameterID inID, AudioUnitScope inScope, AudioUnitElement inElement, AudioUnitParameterValue *outValue);
extern OSStatus AudioUnitSetParameter(AudioUnit inUnit, AudioUnitParameterID inID, AudioUnitScope inScope, AudioUnitElement inElement, AudioUnitParameterValue inValue, UInt32 inBufferOffsetInFrames);
extern OSStatus AudioUnitScheduleParameters(AudioUnit inUnit, const AudioUnitParameterEvent *inParameterEvent, UInt32 inNumParamEvents) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioUnitRender(AudioUnit inUnit, AudioUnitRenderActionFlags *ioActionFlags, const AudioTimeStamp *inTimeStamp, UInt32 inOutputBusNumber, UInt32 inNumberFrames, AudioBufferList *ioData) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AudioUnitReset(AudioUnit inUnit, AudioUnitScope inScope, AudioUnitElement inElement);

/* The Component Manager selectors of the functions. */
enum {
	kAudioUnitRange = 0x0000,
	kAudioUnitInitializeSelect = 0x0001,
	kAudioUnitUninitializeSelect = 0x0002,
	kAudioUnitGetPropertyInfoSelect = 0x0003,
	kAudioUnitGetPropertySelect = 0x0004,
	kAudioUnitSetPropertySelect = 0x0005,
	kAudioUnitGetParameterSelect = 0x0006,
	kAudioUnitSetParameterSelect = 0x0007,
	kAudioUnitResetSelect = 0x0009,
	kAudioUnitAddPropertyListenerSelect = 0x000A,
	kAudioUnitRemovePropertyListenerSelect = 0x000B,
	kAudioUnitRenderSelect = 0x000E,
	kAudioUnitAddRenderNotifySelect = 0x000F,
	kAudioUnitRemoveRenderNotifySelect = 0x0010,
	kAudioUnitScheduleParametersSelect = 0x0011,
	kAudioUnitRemovePropertyListenerWithUserDataSelect = 0x0012
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Process the audio of IODATA in place, for an offline effect unit
   (10.7). */
extern OSStatus AudioUnitProcess(AudioUnit inUnit, AudioUnitRenderActionFlags *ioActionFlags, const AudioTimeStamp *inTimeStamp, UInt32 inNumberFrames, AudioBufferList *ioData) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Process more than one input buffer list into more than one output
   buffer list (10.7). */
extern OSStatus AudioUnitProcessMultiple(AudioUnit inUnit, AudioUnitRenderActionFlags *ioActionFlags, const AudioTimeStamp *inTimeStamp, UInt32 inNumberFrames, UInt32 inNumberInputBufferLists, const AudioBufferList **inInputBufferLists, UInt32 inNumberOutputBufferLists, AudioBufferList **ioOutputBufferLists) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Render packets of a compressed format, with their descriptions and
   metadata (10.7). */
extern OSStatus AudioUnitComplexRender(AudioUnit inUnit, AudioUnitRenderActionFlags *ioActionFlags, const AudioTimeStamp *inTimeStamp, UInt32 inOutputBusNumber, UInt32 inNumberOfPackets, UInt32 *outNumberOfPackets, AudioStreamPacketDescription *outPacketDescriptions, AudioBufferList *ioData, void *outMetadata, UInt32 *outMetadataByteSize) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif
