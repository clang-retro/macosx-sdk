/*
 * AudioUnitProperties.h: the properties of audio units.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Unit documentation.
 *
 * This header has the scopes, the general properties, the properties
 * of the output units and the types of their values. It does not have
 * the properties that belong to one audio unit of Apple only.
 */
#ifndef __AudioUnitProperties_h__
#define __AudioUnitProperties_h__

#include <AudioUnit/AUComponent.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The scopes. */
enum {
	kAudioUnitScope_Global = 0,
	kAudioUnitScope_Input = 1,
	kAudioUnitScope_Output = 2,
	kAudioUnitScope_Group = 3,
	kAudioUnitScope_Part = 4
};

/* The general properties. */
enum {
	kAudioUnitProperty_ClassInfo = 0,
	kAudioUnitProperty_MakeConnection = 1,
	kAudioUnitProperty_SampleRate = 2,
	kAudioUnitProperty_ParameterList = 3,
	kAudioUnitProperty_ParameterInfo = 4,
	kAudioUnitProperty_FastDispatch = 5,
	kAudioUnitProperty_CPULoad = 6,
	kAudioUnitProperty_StreamFormat = 8,
	kAudioUnitProperty_ElementCount = 11,
	kAudioUnitProperty_Latency = 12,
	kAudioUnitProperty_SupportedNumChannels = 13,
	kAudioUnitProperty_MaximumFramesPerSlice = 14,
	kAudioUnitProperty_SetExternalBuffer = 15,
	kAudioUnitProperty_ParameterValueStrings = 16,
	kAudioUnitProperty_GetUIComponentList = 18,
	kAudioUnitProperty_AudioChannelLayout = 19,
	kAudioUnitProperty_TailTime = 20,
	kAudioUnitProperty_BypassEffect = 21,
	kAudioUnitProperty_LastRenderError = 22,
	kAudioUnitProperty_SetRenderCallback = 23,
	kAudioUnitProperty_FactoryPresets = 24,
	kAudioUnitProperty_ContextName = 25,
	kAudioUnitProperty_RenderQuality = 26,
	kAudioUnitProperty_HostCallbacks = 27,
	kAudioUnitProperty_CurrentPreset = 28,
	kAudioUnitProperty_InPlaceProcessing = 29,
	kAudioUnitProperty_ElementName = 30,
	kAudioUnitProperty_CocoaUI = 31,
	kAudioUnitProperty_SupportedChannelLayoutTags = 32,
	kAudioUnitProperty_ParameterStringFromValue = 33,
	kAudioUnitProperty_ParameterIDName = 34,
	kAudioUnitProperty_ParameterClumpName = 35,
	kAudioUnitProperty_PresentPreset = 36,
	kAudioUnitProperty_OfflineRender = 37,
	kAudioUnitProperty_ParameterValueFromString = 38,
	kAudioUnitProperty_IconLocation = 39,
	kAudioUnitProperty_PresentationLatency = 40,
	kAudioUnitProperty_ParameterValueName = kAudioUnitProperty_ParameterStringFromValue
};

/* The properties of the output units. */
enum {
	kAudioOutputUnitProperty_CurrentDevice = 2000,
	kAudioOutputUnitProperty_IsRunning = 2001,
	kAudioOutputUnitProperty_ChannelMap = 2002,
	kAudioOutputUnitProperty_EnableIO = 2003,
	kAudioOutputUnitProperty_StartTime = 2004,
	kAudioOutputUnitProperty_SetInputCallback = 2005,
	kAudioOutputUnitProperty_HasIO = 2006,
	kAudioOutputUnitProperty_StartTimestampsAtZero = 2007
};

/* The values of kAudioUnitProperty_RenderQuality. */
enum {
	kRenderQuality_Max = 0x7F,
	kRenderQuality_High = 0x60,
	kRenderQuality_Medium = 0x40,
	kRenderQuality_Low = 0x20,
	kRenderQuality_Min = 0
};

/* kAudioUnitProperty_MakeConnection: connects an output of a unit to an input. */
typedef struct AudioUnitConnection {
	AudioUnit sourceAudioUnit;
	UInt32 sourceOutputNumber;
	UInt32 destInputNumber;
} AudioUnitConnection;

/* kAudioUnitProperty_SupportedNumChannels: a pair of channel counts (-1 is any). */
typedef struct AUChannelInfo {
	SInt16 inChannels;
	SInt16 outChannels;
} AUChannelInfo;

/* kAudioUnitProperty_SetExternalBuffer. */
typedef struct AudioUnitExternalBuffer {
	Byte *buffer;
	UInt32 size;
} AudioUnitExternalBuffer;

/* kAudioUnitProperty_SetRenderCallback and kAudioOutputUnitProperty_SetInputCallback. */
typedef struct AURenderCallbackStruct {
	AURenderCallback inputProc;
	void *inputProcRefCon;
} AURenderCallbackStruct;

/* kAudioUnitProperty_FactoryPresets, CurrentPreset and PresentPreset. */
typedef struct AUPreset {
	SInt32 presetNumber;
	CFStringRef presetName;
} AUPreset;

/* kAudioOutputUnitProperty_StartTime. */
typedef struct AudioOutputUnitStartAtTimeParams {
	AudioTimeStamp mTimestamp;
	UInt32 mFlags;
} AudioOutputUnitStartAtTimeParams;

/* kAudioUnitProperty_CocoaUI: the bundle and the view classes of a Cocoa view. */
typedef struct AudioUnitCocoaViewInfo {
	CFURLRef mCocoaAUViewBundleLocation;
	CFStringRef mCocoaAUViewClass[1];
} AudioUnitCocoaViewInfo;

/* The units of a parameter. */
typedef UInt32 AudioUnitParameterUnit;
enum {
	kAudioUnitParameterUnit_Generic = 0,
	kAudioUnitParameterUnit_Indexed = 1,
	kAudioUnitParameterUnit_Boolean = 2,
	kAudioUnitParameterUnit_Percent = 3,
	kAudioUnitParameterUnit_Seconds = 4,
	kAudioUnitParameterUnit_SampleFrames = 5,
	kAudioUnitParameterUnit_Phase = 6,
	kAudioUnitParameterUnit_Rate = 7,
	kAudioUnitParameterUnit_Hertz = 8,
	kAudioUnitParameterUnit_Cents = 9,
	kAudioUnitParameterUnit_RelativeSemiTones = 10,
	kAudioUnitParameterUnit_MIDINoteNumber = 11,
	kAudioUnitParameterUnit_MIDIController = 12,
	kAudioUnitParameterUnit_Decibels = 13,
	kAudioUnitParameterUnit_LinearGain = 14,
	kAudioUnitParameterUnit_Degrees = 15,
	kAudioUnitParameterUnit_EqualPowerCrossfade = 16,
	kAudioUnitParameterUnit_MixerFaderCurve1 = 17,
	kAudioUnitParameterUnit_Pan = 18,
	kAudioUnitParameterUnit_Meters = 19,
	kAudioUnitParameterUnit_AbsoluteCents = 20,
	kAudioUnitParameterUnit_Octaves = 21,
	kAudioUnitParameterUnit_BPM = 22,
	kAudioUnitParameterUnit_Beats = 23,
	kAudioUnitParameterUnit_Milliseconds = 24,
	kAudioUnitParameterUnit_Ratio = 25
};

/* The flags of a parameter. */
typedef UInt32 AudioUnitParameterOptions;
enum {
	kAudioUnitParameterFlag_CFNameRelease = (1L << 4),
	kAudioUnitParameterFlag_HasClump = (1L << 20),
	kAudioUnitParameterFlag_ValuesHaveStrings = (1L << 21),
	kAudioUnitParameterFlag_DisplayLogarithmic = (1L << 22),
	kAudioUnitParameterFlag_IsHighResolution = (1L << 23),
	kAudioUnitParameterFlag_NonRealTime = (1L << 24),
	kAudioUnitParameterFlag_CanRamp = (1L << 25),
	kAudioUnitParameterFlag_ExpertMode = (1L << 26),
	kAudioUnitParameterFlag_HasCFNameString = (1L << 27),
	kAudioUnitParameterFlag_IsGlobalMeta = (1L << 28),
	kAudioUnitParameterFlag_IsElementMeta = (1L << 29),
	kAudioUnitParameterFlag_IsReadable = (1L << 30),
	kAudioUnitParameterFlag_IsWritable = (1L << 31)
};

/* kAudioUnitProperty_ParameterInfo. */
typedef struct AudioUnitParameterInfo {
	char name[52];
	CFStringRef unitName;
	UInt32 clumpID;
	CFStringRef cfNameString;
	AudioUnitParameterUnit unit;
	AudioUnitParameterValue minValue;
	AudioUnitParameterValue maxValue;
	AudioUnitParameterValue defaultValue;
	UInt32 flags;
} AudioUnitParameterInfo;

#ifdef __cplusplus
}
#endif

#endif
