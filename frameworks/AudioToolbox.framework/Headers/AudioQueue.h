/*
 * AudioQueue.h: play and record audio with buffer queues.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Toolbox documentation.
 */
#ifndef __AudioQueue_h__
#define __AudioQueue_h__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <CoreAudio/CoreAudioTypes.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060 && defined(__BLOCKS__)
#include <dispatch/dispatch.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef UInt32 AudioQueuePropertyID;
typedef UInt32 AudioQueueParameterID;
typedef Float32 AudioQueueParameterValue;

/* An audio queue and a timeline of an audio queue. */
typedef struct OpaqueAudioQueue *AudioQueueRef;
typedef struct OpaqueAudioQueueTimeline *AudioQueueTimelineRef;

/* The error codes of the audio queue functions. */
enum {
	kAudioQueueErr_InvalidBuffer = -66687,
	kAudioQueueErr_BufferEmpty = -66686,
	kAudioQueueErr_DisposalPending = -66685,
	kAudioQueueErr_InvalidProperty = -66684,
	kAudioQueueErr_InvalidPropertySize = -66683,
	kAudioQueueErr_InvalidParameter = -66682,
	kAudioQueueErr_CannotStart = -66681,
	kAudioQueueErr_InvalidDevice = -66680,
	kAudioQueueErr_BufferInQueue = -66679,
	kAudioQueueErr_InvalidRunState = -66678,
	kAudioQueueErr_InvalidQueueType = -66677,
	kAudioQueueErr_Permissions = -66676,
	kAudioQueueErr_InvalidPropertyValue = -66675,
	kAudioQueueErr_PrimeTimedOut = -66674,
	kAudioQueueErr_CodecNotFound = -66673,
	kAudioQueueErr_InvalidCodecAccess = -66672,
	kAudioQueueErr_QueueInvalidated = -66671,
	kAudioQueueErr_EnqueueDuringReset = -66632,
	kAudioQueueErr_InvalidOfflineMode = -66626
};

/* The properties of an audio queue. */
enum {
	kAudioQueueProperty_IsRunning = 'aqrn',
	kAudioQueueDeviceProperty_SampleRate = 'aqsr',
	kAudioQueueDeviceProperty_NumberChannels = 'aqdc',
	kAudioQueueProperty_CurrentDevice = 'aqcd',
	kAudioQueueProperty_MagicCookie = 'aqmc',
	kAudioQueueProperty_MaximumOutputPacketSize = 'xops',
	kAudioQueueProperty_StreamDescription = 'aqft',
	kAudioQueueProperty_ChannelLayout = 'aqcl',
	kAudioQueueProperty_EnableLevelMetering = 'aqme',
	kAudioQueueProperty_CurrentLevelMeter = 'aqmv',
	kAudioQueueProperty_CurrentLevelMeterDB = 'aqmd',
	kAudioQueueProperty_DecodeBufferSizeFrames = 'dcbf'
};

/* The parameters of an audio queue. */
enum {
	kAudioQueueParam_Volume = 1
};

/* A buffer of an audio queue. */
typedef struct AudioQueueBuffer {
	const UInt32 mAudioDataBytesCapacity;
	void *const mAudioData;
	UInt32 mAudioDataByteSize;
	void *mUserData;
} AudioQueueBuffer;
typedef AudioQueueBuffer *AudioQueueBufferRef;

/* A parameter value for a buffer. */
typedef struct AudioQueueParameterEvent {
	AudioQueueParameterID mID;
	AudioQueueParameterValue mValue;
} AudioQueueParameterEvent;

/* The level of a channel. */
typedef struct AudioQueueLevelMeterState {
	Float32 mAveragePower;
	Float32 mPeakPower;
} AudioQueueLevelMeterState;

typedef void (*AudioQueueOutputCallback)(void *inUserData, AudioQueueRef inAQ, AudioQueueBufferRef inBuffer);
typedef void (*AudioQueueInputCallback)(void *inUserData, AudioQueueRef inAQ, AudioQueueBufferRef inBuffer, const AudioTimeStamp *inStartTime, UInt32 inNumberPacketDescriptions, const AudioStreamPacketDescription *inPacketDescs);
typedef void (*AudioQueuePropertyListenerProc)(void *inUserData, AudioQueueRef inAQ, AudioQueuePropertyID inID);

extern OSStatus AudioQueueNewOutput(const AudioStreamBasicDescription *inFormat, AudioQueueOutputCallback inCallbackProc, void *inUserData, CFRunLoopRef inCallbackRunLoop, CFStringRef inCallbackRunLoopMode, UInt32 inFlags, AudioQueueRef *outAQ) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueNewInput(const AudioStreamBasicDescription *inFormat, AudioQueueInputCallback inCallbackProc, void *inUserData, CFRunLoopRef inCallbackRunLoop, CFStringRef inCallbackRunLoopMode, UInt32 inFlags, AudioQueueRef *outAQ) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueDispose(AudioQueueRef inAQ, Boolean inImmediate) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueAllocateBuffer(AudioQueueRef inAQ, UInt32 inBufferByteSize, AudioQueueBufferRef *outBuffer) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueFreeBuffer(AudioQueueRef inAQ, AudioQueueBufferRef inBuffer) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueEnqueueBuffer(AudioQueueRef inAQ, AudioQueueBufferRef inBuffer, UInt32 inNumPacketDescs, const AudioStreamPacketDescription *inPacketDescs) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#if defined(__BLOCKS__)
/* The blocks that a queue calls on a dispatch queue when it has used an output buffer or filled an input buffer. */
typedef void (^AudioQueueOutputCallbackBlock)(AudioQueueRef inAQ, AudioQueueBufferRef inBuffer);
typedef void (^AudioQueueInputCallbackBlock)(AudioQueueRef inAQ, AudioQueueBufferRef inBuffer, const AudioTimeStamp *inStartTime, UInt32 inNumberPacketDescriptions, const AudioStreamPacketDescription *inPacketDescs);

/* Make an output queue that calls inCallbackBlock on inCallbackDispatchQueue. */
extern OSStatus AudioQueueNewOutputWithDispatchQueue(AudioQueueRef *outAQ, const AudioStreamBasicDescription *inFormat, UInt32 inFlags, dispatch_queue_t inCallbackDispatchQueue, AudioQueueOutputCallbackBlock inCallbackBlock) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
/* Make an input queue that calls inCallbackBlock on inCallbackDispatchQueue. */
extern OSStatus AudioQueueNewInputWithDispatchQueue(AudioQueueRef *outAQ, const AudioStreamBasicDescription *inFormat, UInt32 inFlags, dispatch_queue_t inCallbackDispatchQueue, AudioQueueInputCallbackBlock inCallbackBlock) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif
/* Allocate a buffer with space for inNumberPacketDescriptions packet descriptions. */
extern OSStatus AudioQueueAllocateBufferWithPacketDescriptions(AudioQueueRef inAQ, UInt32 inBufferByteSize, UInt32 inNumberPacketDescriptions, AudioQueueBufferRef *outBuffer) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* A processing tap of a queue. */
typedef struct OpaqueAudioQueueProcessingTap *AudioQueueProcessingTapRef;

/* The flags of a processing tap. */
enum {
	kAudioQueueProcessingTap_PreEffects = (1 << 0),
	kAudioQueueProcessingTap_PostEffects = (1 << 1),
	kAudioQueueProcessingTap_Siphon = (1 << 2),
	kAudioQueueProcessingTap_StartOfStream = (1 << 8),
	kAudioQueueProcessingTap_EndOfStream = (1 << 9)
};

/* The function that a processing tap calls to process the audio of the queue. */
typedef void (*AudioQueueProcessingTapCallback)(void *inClientData, AudioQueueProcessingTapRef inAQTap, UInt32 inNumberFrames, AudioTimeStamp *ioTimeStamp, UInt32 *ioFlags, UInt32 *outNumberFrames, AudioBufferList *ioData);

/* Make a processing tap on the queue inAQ. */
extern OSStatus AudioQueueProcessingTapNew(AudioQueueRef inAQ, AudioQueueProcessingTapCallback inCallback, void *inClientData, UInt32 inFlags, UInt32 *outMaxFrames, AudioStreamBasicDescription *outProcessingFormat, AudioQueueProcessingTapRef *outAQTap) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* Remove and release the processing tap. */
extern OSStatus AudioQueueProcessingTapDispose(AudioQueueProcessingTapRef inAQTap) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
/* Get the source audio of the tap. Call this only from the tap callback. */
extern OSStatus AudioQueueProcessingTapGetSourceAudio(AudioQueueProcessingTapRef inAQTap, UInt32 inNumberFrames, AudioTimeStamp *ioTimeStamp, UInt32 *outFlags, UInt32 *outNumberFrames, AudioBufferList *ioData) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

extern OSStatus AudioQueueEnqueueBufferWithParameters(AudioQueueRef inAQ, AudioQueueBufferRef inBuffer, UInt32 inNumPacketDescs, const AudioStreamPacketDescription *inPacketDescs, UInt32 inTrimFramesAtStart, UInt32 inTrimFramesAtEnd, UInt32 inNumParamValues, const AudioQueueParameterEvent *inParamValues, const AudioTimeStamp *inStartTime, AudioTimeStamp *outActualStartTime) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueStart(AudioQueueRef inAQ, const AudioTimeStamp *inStartTime) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueuePrime(AudioQueueRef inAQ, UInt32 inNumberOfFramesToPrepare, UInt32 *outNumberOfFramesPrepared) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueStop(AudioQueueRef inAQ, Boolean inImmediate) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueuePause(AudioQueueRef inAQ) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueFlush(AudioQueueRef inAQ) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueReset(AudioQueueRef inAQ) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueGetParameter(AudioQueueRef inAQ, AudioQueueParameterID inParamID, AudioQueueParameterValue *outValue) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueSetParameter(AudioQueueRef inAQ, AudioQueueParameterID inParamID, AudioQueueParameterValue inValue) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueGetProperty(AudioQueueRef inAQ, AudioQueuePropertyID inID, void *outData, UInt32 *ioDataSize) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueSetProperty(AudioQueueRef inAQ, AudioQueuePropertyID inID, const void *inData, UInt32 inDataSize) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueGetPropertySize(AudioQueueRef inAQ, AudioQueuePropertyID inID, UInt32 *outDataSize) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueAddPropertyListener(AudioQueueRef inAQ, AudioQueuePropertyID inID, AudioQueuePropertyListenerProc inProc, void *inUserData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueRemovePropertyListener(AudioQueueRef inAQ, AudioQueuePropertyID inID, AudioQueuePropertyListenerProc inProc, void *inUserData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueCreateTimeline(AudioQueueRef inAQ, AudioQueueTimelineRef *outTimeline) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueDisposeTimeline(AudioQueueRef inAQ, AudioQueueTimelineRef inTimeline) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueGetCurrentTime(AudioQueueRef inAQ, AudioQueueTimelineRef inTimeline, AudioTimeStamp *outTimeStamp, Boolean *outTimelineDiscontinuity) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueDeviceGetCurrentTime(AudioQueueRef inAQ, AudioTimeStamp *outTimeStamp) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueDeviceTranslateTime(AudioQueueRef inAQ, const AudioTimeStamp *inTime, AudioTimeStamp *outTime) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueDeviceGetNearestStartTime(AudioQueueRef inAQ, AudioTimeStamp *ioRequestedStartTime, UInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueSetOfflineRenderFormat(AudioQueueRef inAQ, const AudioStreamBasicDescription *inFormat, const AudioChannelLayout *inLayout) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioQueueOfflineRender(AudioQueueRef inAQ, const AudioTimeStamp *inTimestamp, AudioQueueBufferRef ioBuffer, UInt32 inNumberFrames) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
