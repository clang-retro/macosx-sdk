/*
 * AppleFWAudioUserClientCommon.h: the types and constants that the
 * FireWire audio user library (FWAUserLib) shares with the
 * AppleFWAudio kernel driver: stream directions, audio types, stream
 * states, the device status record and the method numbers of the user
 * client.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published FireWire audio (AV/C, IEC 61883-6)
 * documentation and the exported interface of FWAUserLib.
 */
#ifndef __AppleFWAudioUserClientCommon__
#define __AppleFWAudioUserClientCommon__

/* The indexes of the values of FWADeviceStatus.meterData. */
enum {
	kCurrentEraseHeadMeterArrayOffset = 0,
	kNumSamplesFramesInBufferMeterArrayOffset = 1,
	kCurrentInputDMASampleFrameMeterArrayOffset = 2,
	kCurrentOutputDMASampleFrameMeterArrayOffset = 3,
	kGetBadHeaderCountMeterArrayOffset = 4,
	kGetFixedHeaderCountMeterArrayOffset = 5,
	kGetBigPacketCountMeterArrayOffset = 6,
	kLastTimeStampMeterArrayOffset = 7
};

/* The directions of a MIDI stream (FWACreateMIDIStream). */
enum {
	kMIDIStreamOut = 0,
	kMIDIStreamIn = 1
};

/* The direction of an isochronous stream. */
typedef enum FWAStreamDirection {
	kFWAStreamOut = 0,
	kFWAStreamIn = 1
} FWAStreamDirection;

/* The data that FWAReadMIDIData returns: the size and the MIDI bytes. */
struct FWAMIDIReadBuffer {
	unsigned long bufSize;
	unsigned long mrBuf[64];
};
typedef struct FWAMIDIReadBuffer FWAMIDIReadBuf;

/* The formats of the audio data of a stream (IEC 61883-6 labels). */
typedef enum FWAudioType {
	kIEC60958 = 0x00,
	kRawAudio = 0x40,
	kMIDI = 0x80
} FWAudioType;
typedef enum FWAudioType *FWAudioTypePtr;

/* The kinds of information about a MIDI plug. */
enum FWAMIDIDataInfo {
	kFWAMIDIPlugName = 'mnam',
	kFWAMIDIPlugIdent = 'midn',
	kFWAMIDIGetIndexedPlug = 0xFFFFFFFF
};

/* The states of an isochronous stream. */
typedef enum FWAStreamState {
	kFWAStreamStopped = 0,
	kFWAStreamRunning = 1,
	kFWAStreamPaused = 2,
	kFWAStreamResumed = 3
} FWAStreamState;

/* The function that the driver calls when the state of a stream changes. */
typedef void (*FWAStreamNotificationProc)(unsigned long state, void *refCon);

/* The version of FWADeviceStatus that this header describes. */
static const unsigned long kFWADeviceStatusCurrentVersion = 0x00011100;

/* The status of a device (FWAGetDeviceStatus). */
struct FWADeviceStatus {
	unsigned long version;
	unsigned long sampleCounter;
	unsigned long inputSampleFrame;
	unsigned long outputSampleFrame;
	unsigned long inputClipSampleFrame;
	unsigned long outputClipSampleFrame;
	unsigned long meterData[1];
};
typedef struct FWADeviceStatus FWADeviceStatusRec;
typedef struct FWADeviceStatus *FWADeviceStatusRecPtr;

/* The size of the identifier of a stream or a MIDI plug. */
#define kFWAStreamIdentSize (36)

/* The name of the identifier key of a stream end point (a C string). */
#define kFWAStreamEndpointIndentifier "kFWAudioStreamEndpointIdentifier"

/* The parameters of FWACreateFWAudioStream. */
struct FWACreateStreamRec {
	unsigned long owningIsochStreamRef;
	unsigned long channelNumber;
	unsigned long direction;
	unsigned long numAudioChannels;
	char streamName[64];
	unsigned char streamIdent[36];
	int streamIdentIsNull;
};
typedef struct FWACreateStreamRec FWACreateStreamRec;
typedef struct FWACreateStreamRec *FWACreateStreamRecPtr;

/* The parameters of FWACreateFWAudioMIDIPlug. */
struct FWACreateMIDIPlugRec {
	unsigned long owningMIDIStreamRef;
	unsigned long mpxID;
	char plugName[64];
	unsigned char plugIdent[36];
	int plugIdentIsNull;
};
typedef struct FWACreateMIDIPlugRec FWACreateMIDIPlugRec;
typedef struct FWACreateMIDIPlugRec *FWACreateMIDIPlugRecPtr;

/* The parameters of FWACreateFWAudioDevice. */
struct FWACreateDeviceRec {
	unsigned long vendorID;
	char deviceName[64];
	char guidStr[64];
};
typedef struct FWACreateDeviceRec FWACreateDeviceRec;
typedef struct FWACreateDeviceRec *FWACreateDeviceRecPtr;

/* The sizes of the MIDI buffers of the driver. */
#define kMIDIInputClientBufferSize (2 * 32)
#define kNumInputClientBuffers 1
#define kMIDIInputRingBufferSize (8 * kMIDIInputClientBufferSize * kNumInputClientBuffers)
#define kMIDIOutputClientBufferSize (2 * 32)
#define kNumOutputClientBuffers 1
#define kMIDIOutputRingBufferSize (8 * kMIDIOutputClientBufferSize * kNumOutputClientBuffers)

/*
 * The maximum size of a name, and the numbers of scalar input and output
 * parameters of each method of the user client. 0xFFFFFFFF is a
 * structure of variable size.
 */
enum {
	kFWAudioMaxNameSize = 64,
	kReadBlockInParamCount = 3,
	kReadBlockOutParamCount = 0xFFFFFFFF,
	kWriteQuadletInParamCount = 3,
	kWriteQuadletOutParamCount = 0,
	kWriteBlockInParamCount = 3,
	kWriteBlockOutParamCount = 0xFFFFFFFF,
	kReadQuadletInParamCount = 2,
	kReadQuadletOutParamCount = 1,
	kGetCycleTimeOffsetInParamCount = 0,
	kGetCycleTimeOffsetOutParamCount = 1,
	kSetCycleTimeOffsetInParamCount = 1,
	kSetCycleTimeOffsetOutParamCount = 0,
	kGetDeviceNameInParamCount = 0,
	kGetDeviceNameOutParamCount = 0xFFFFFFFF,
	kGetVendorNameInParamCount = 0,
	kGetVendorNameOutParamCount = 0xFFFFFFFF,
	kIsMIDICapableInParamCount = 0,
	kIsMIDICapableOutParamCount = 1,
	kGetNumMIDIInputPlugsInParamCount = 0,
	kGetNumMIDIInputPlugsOutParamCount = 1,
	kGetNumMIDIOutputPlugsInParamCount = 0,
	kGetNumMIDIOutputPlugsOutParamCount = 1,
	kSetNumMIDIInputPlugsInParamCount = 1,
	kSetNumMIDIInputPlugsOutParamCount = 0,
	kSetNumMIDIOutputPlugsInParamCount = 1,
	kSetNumMIDIOutputPlugsOutParamCount = 0,
	kGetNumAudioInputPlugsInParamCount = 0,
	kGetNumAudioInputPlugsOutParamCount = 1,
	kGetNumAudioOutputPlugsInParamCount = 0,
	kGetNumAudioOutputPlugsOutParamCount = 1,
	kCreateAudioStreamInParamCount = 0xFFFFFFFF,
	kCreateAudioStreamOutParamCount = 0xFFFFFFFF,
	kDisposeAudioStreamInParamCount = 1,
	kDisposeAudioStreamOutParamCount = 0,
	kGetDeviceSampleRateInParamCount = 0,
	kGetDeviceSampleRateOutParamCount = 1,
	kGetDeviceSendModeInParamCount = 0,
	kGetDeviceSendModeOutParamCount = 1,
	kGetDeviceStatusInParamCount = 1,
	kGetDeviceStatusOutParamCount = 0xFFFFFFFF,
	kGetDeviceStreamInfoInParamCount = 1,
	kGetDeviceStreamInfoOutParamCount = 4,
	kSetDeviceStreamInfoInParamCount = 6,
	kSetDeviceStreamInfoOutParamCount = 0,
	kSyncUpDeviceInParamCount = 0,
	kSyncUpDeviceOutParamCount = 0,
	kGetCurrentStreamRefsInParamCount = 1,
	kGetCurrentStreamRefsOutParamCount = 0xFFFFFFFF,
	kGetStreamStateInParamCount = 1,
	kGetStreamStateOutParamCount = 1,
	kGetIsochStreamDirectionInParamCount = 1,
	kGetIsochStreamDirectionOutParamCount = 1,
	kGetIsochStreamChannelIDInParamCount = 1,
	kGetIsochStreamChannelIDOutParamCount = 1,
	kSetIsochStreamChannelIDInParamCount = 2,
	kSetIsochStreamChannelIDOutParamCount = 0,
	kGetStreamSampleRateInParamCount = 1,
	kGetStreamSampleRateOutParamCount = 1,
	kSetStreamSampleRateInParamCount = 2,
	kSetStreamSampleRateOutParamCount = 0,
	kGetStreamOutputSpeedInParamCount = 1,
	kGetStreamOutputSpeedOutParamCount = 1,
	kSetStreamOutputSpeedInParamCount = 2,
	kSetStreamOutputSpeedOutParamCount = 0,
	kGetStreamAudioTypeInParamCount = 1,
	kGetStreamAudioTypeOutParamCount = 1,
	kSetStreamAudioTypeInParamCount = 2,
	kSetStreamAudioTypeOutParamCount = 0,
	kSetStreamCallbackFunctionInParamCount = 3,
	kSetStreamCallbackFunctionOutParamCount = 0,
	kCreateIsochStreamInParamCount = 4,
	kCreateIsochStreamOutParamCount = 1,
	kDisposeIsochStreamInParamCount = 1,
	kDisposeIsochStreamOutParamCount = 0,
	kStartIsochStreamInParamCount = 1,
	kStartIsochStreamOutParamCount = 0,
	kStopIsochStreamInParamCount = 1,
	kStopIsochStreamOutParamCount = 0,
	kGetIsochStreamAudioChannelCountInParamCount = 1,
	kGetIsochStreamAudioChannelCountOutParamCount = 1,
	kSetIsochStreamAudioChannelCountInParamCount = 2,
	kSetIsochStreamAudioChannelCountOutParamCount = 0,
	kGetIsochStreamMIDIChannelCountInParamCount = 1,
	kGetIsochStreamMIDIChannelCountOutParamCount = 1,
	kSetIsochStreamMIDIChannelCountInParamCount = 2,
	kSetIsochStreamMIDIChannelCountOutParamCount = 0,
	kCreateFWAudioDeviceInParamCount = 0xFFFFFFFF,
	kCreateFWAudioDeviceOutParamCount = 0xFFFFFFFF,
	kStartFWAudioDeviceInParamCount = 1,
	kStartFWAudioDeviceOutParamCount = 0,
	kStopFWAudioDeviceInParamCount = 1,
	kStopFWAudioDeviceOutParamCount = 0,
	kDisposeFWAudioDeviceInParamCount = 1,
	kDisposeFWAudioDeviceOutParamCount = 0,
	kCreateFWAudioEngineInParamCount = 3,
	kCreateFWAudioEngineOutParamCount = 1,
	kDisposeFWAudioEngineInParamCount = 1,
	kDisposeFWAudioEngineOutParamCount = 0,
	kCreateFWAudioStreamInParamCount = 0xFFFFFFFF,
	kCreateFWAudioStreamOutParamCount = 0xFFFFFFFF,
	kDisposeFWAudioStreamInParamCount = 1,
	kDisposeFWAudioStreamOutParamCount = 0,
	kCreateFWAudioMIDIStreamInParamCount = 3,
	kCreateFWAudioMIDIStreamOutParamCount = 1,
	kDisposeFWAudioMIDIStreamInParamCount = 1,
	kDisposeFWAudioMIDIStreamOutParamCount = 0,
	kCreateFWAudioMIDIPlugInParamCount = 0xFFFFFFFF,
	kCreateFWAudioMIDIPlugOutParamCount = 0xFFFFFFFF,
	kDisposeFWAudioMIDIPlugInParamCount = 1,
	kDisposeFWAudioMIDIPlugOutParamCount = 0,
	kGetClockSourceInParamCount = 0,
	kGetClockSourceOutParamCount = 2,
	kSetClockSourceInParamCount = 2,
	kSetClockSourceOutParamCount = 0,
	kSetAutoLoadInParamCount = 1,
	kSetAutoLoadOutParamCount = 0,
	kGetPropertyInParamCount = 2,
	kGetPropertyOutParamCount = 0,
	kSetPropertyInParamCount = 2,
	kSetPropertyOutParamCount = 0
};

/* The method numbers of the user client. */
enum {
	kFWAOpenIndex = 0,
	kFWACloseIndex,
	kFWAGetCycleTimeOffset,
	kFWASetCycleTimeOffset,
	kFWAGetNodeID,
	kFWAGetGUID,
	kFWAReadQuadlet,
	kFWAReadBlock,
	kFWAExecuteAVC,
	kFWAWriteQuadlet,
	kFWAWriteBlock,
	kFWAGetMacGUID,
	kFWACreateMIDIStream,
	kFWADisposeMIDIStream,
	kFWAWriteMIDIData,
	kFWAReadMIDIData,
	kFWAIsMIDICapable,
	kFWAGetVendorID,
	kFWAGetDeviceName,
	kFWAGetVendorName,
	kFWAGetNumMIDIInputPlugs,
	kFWAGetNumMIDIOutputPlugs,
	kFWASetNumMIDIInputPlugs,
	kFWASetNumMIDIOutputPlugs,
	kFWAGetNumAudioInputPlugs,
	kFWAGetNumAudioOutputPlugs,
	kFWACreateAudioStream,
	kFWADisposeAudioStream,
	kFWAGetDeviceSampleRate,
	kFWAGetDeviceSendMode,
	kFWAGetDeviceStatus,
	kFWAGetDeviceStreamInfo,
	kFWASetDeviceStreamInfo,
	kFWASyncUpDevice,
	kFWAGetCurrentStreamRefs,
	kFWAGetStreamState,
	kFWAGetIsochStreamDirection,
	kFWAGetIsochStreamChannelID,
	kFWASetIsochStreamChannelID,
	kFWAGetStreamSampleRate,
	kFWASetStreamSampleRate,
	kFWAGetStreamOutputSpeed,
	kFWASetStreamOutputSpeed,
	kFWAGetStreamAudioType,
	kFWASetStreamAudioType,
	kFWASetStreamCallbackFunction,
	kFWACreateIsochStream,
	kFWADisposeIsochStream,
	kFWAStartIsochStream,
	kFWAStopIsochStream,
	kFWAGetIsochStreamAudioChannelCount,
	kFWASetIsochStreamAudioChannelCount,
	kFWAGetIsochStreamMIDIChannelCount,
	kFWASetIsochStreamMIDIChannelCount,
	kFWACreateFWAudioDevice,
	kFWADisposeFWAudioDevice,
	kFWAStartFWAudioDevice,
	kFWAStopFWAudioDevice,
	kFWACreateFWAudioEngine,
	kFWADisposeFWAudioEngine,
	kFWACreateFWAudioStream,
	kFWADisposeFWAudioStream,
	kFWAGetClockSource,
	kFWASetClockSource,
	kFWACreateFWAudioMIDIStream,
	kFWADisposeFWAudioMIDIStream,
	kFWACreateFWAudioMIDIPlug,
	kFWADisposeFWAudioMIDIPlug,
	kFWASetAutoLoad,
	kFWAGetProperty,
	kFWASetProperty,
	kFWANumberFWAMethods
};

/* The asynchronous method numbers of the user client. */
enum {
	kFWASetAsyncPort = 0,
	kWriteMIDIAsync,
	kReadMIDIAsync,
	kFWANumberAsyncFWAMethods
};

#endif /* __AppleFWAudioUserClientCommon__ */
