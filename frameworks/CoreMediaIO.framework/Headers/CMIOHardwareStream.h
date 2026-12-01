/*
 * CMIOHardwareStream.h: the streams of Core Media I/O devices, their
 * clocks and the control of tape decks.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media I/O documentation.
 */
#ifndef CMIOHARDWARESTREAM_H
#define CMIOHARDWARESTREAM_H

#include <CoreMediaIO/CMIOHardwareObject.h>
#include <CoreMedia/CMTime.h>
#include <CoreMedia/CMSimpleQueue.h>

#if defined(__cplusplus)
extern "C" {
#endif

#pragma pack(push, 4)

/* The ID of a stream. */
typedef CMIOObjectID CMIOStreamID;

/* The function that a stream calls when it adds or removes buffers of its queue. */
typedef void (*CMIODeviceStreamQueueAlteredProc)(CMIOStreamID streamID, void *token, void *refCon);

/* The status and the states of a tape deck. */
struct CMIOStreamDeck {
	UInt32 mStatus;
	UInt32 mState;
	UInt32 mState2;
};
typedef struct CMIOStreamDeck CMIOStreamDeck;

/* The function that an output stream calls when it shows a buffer. */
typedef void (*CMIOStreamScheduledOutputNotificationProc)(UInt64 sequenceNumberOfBufferThatWasOutput,
                                                          UInt64 outputHostTime, void *refCon);

/* The value of kCMIOStreamPropertyScheduledOutputNotificationProc. */
struct CMIOStreamScheduledOutputNotificationProcAndRefCon {
	CMIOStreamScheduledOutputNotificationProc scheduledOutputNotificationProc;
	void *scheduledOutputNotificationRefCon;
};
typedef struct CMIOStreamScheduledOutputNotificationProcAndRefCon CMIOStreamScheduledOutputNotificationProcAndRefCon;

/* The class of streams. */
enum {
	kCMIOStreamClassID = 'astr'
};

/* The ID of no stream. */
enum {
	kCMIOStreamUnknown = 0
};

/* The properties of streams. */
enum {
	kCMIOStreamPropertyDirection = 'sdir',
	kCMIOStreamPropertyTerminalType = 'term',
	kCMIOStreamPropertyStartingChannel = 'schn',
	kCMIOStreamPropertyLatency = 'ltnc',
	kCMIOStreamPropertyFormatDescription = 'pft ',
	kCMIOStreamPropertyFormatDescriptions = 'pfta',
	kCMIOStreamPropertyStillImage = 'stmg',
	kCMIOStreamPropertyStillImageFormatDescriptions = 'stft',
	kCMIOStreamPropertyFrameRate = 'nfrt',
	kCMIOStreamPropertyFrameRates = 'nfr#',
	kCMIOStreamPropertyNoDataTimeoutInMSec = 'pmn1',
	kCMIOStreamPropertyDeviceSyncTimeoutInMSec = 'pmn2',
	kCMIOStreamPropertyNoDataEventCount = 'pmn3',
	kCMIOStreamPropertyOutputBufferUnderrunCount = 'pmou',
	kCMIOStreamPropertyOutputBufferRepeatCount = 'pmor',
	kCMIOStreamPropertyOutputBufferQueueSize = 'pmoq',
	kCMIOStreamPropertyOutputBuffersRequiredForStartup = 'pmos',
	kCMIOStreamPropertyFirstOutputPresentationTimeStamp = 'popt',
	kCMIOStreamPropertyEndOfData = 'pmed',
	kCMIOStreamPropertyClock = 'pmcl',
	kCMIOStreamPropertyCanProcessDeckCommand = 'pdcd',
	kCMIOStreamPropertyDeck = 'deck',
	kCMIOStreamPropertyDeckFrameNumber = 'tcod',
	kCMIOStreamPropertyDeckDropness = 'drop',
	kCMIOStreamPropertyDeckThreaded = 'thrd',
	kCMIOStreamPropertyDeckLocal = 'locl',
	kCMIOStreamPropertyDeckCueing = 'cuec',
	kCMIOStreamPropertyInitialPresentationTimeStampForLinkedAndSyncedAudio = 'ipls',
	kCMIOStreamPropertyScheduledOutputNotificationProc = 'sonp'
};

/* The status values of a tape deck. */
enum {
	kCMIODeckStatusBusy = 1,
	kCMIODeckStatusLocal = 2,
	kCMIODeckStatusNotThreaded = 3,
	kCMIODeckStatusTapeInserted = 4,
	kCMIODeckStatusOpcode = 5,
	kCMIODeckStatusSearchingForDevice = 6,
	kCMIODeckStatusNoDevice = 7
};

/* The states of a tape deck. */
enum {
	kCMIODeckStateStop = 0,
	kCMIODeckStatePlay = 1,
	kCMIODeckStatePause = 2,
	kCMIODeckStatePlaySlow = 3,
	kCMIODeckStateReverseSlow = 4,
	kCMIODeckStatePlayReverse = 5,
	kCMIODeckStateFastForward = 6,
	kCMIODeckStateFastRewind = 7
};

/* The speeds of CMIOStreamDeckJog. */
enum {
	kCMIODeckShuttleReverseHighSpeed = -10,
	kCMIODeckShuttleReverseFastest = -9,
	kCMIODeckShuttleReverseFaster = -8,
	kCMIODeckShuttleReverseFast = -7,
	kCMIODeckShuttleReverse1x = -6,
	kCMIODeckShuttleReverseSlow3 = -5,
	kCMIODeckShuttleReverseSlow2 = -4,
	kCMIODeckShuttleReverseSlow1 = -3,
	kCMIODeckShuttleReverseSlowest = -2,
	kCMIODeckShuttlePlayPreviousFrame = -1,
	kCMIODeckShuttlePause = 0,
	kCMIODeckShuttlePlayNextFrame = 1,
	kCMIODeckShuttlePlaySlowest = 2,
	kCMIODeckShuttlePlaySlow1 = 3,
	kCMIODeckShuttlePlaySlow2 = 4,
	kCMIODeckShuttlePlaySlow3 = 5,
	kCMIODeckShuttlePlay1x = 6,
	kCMIODeckShuttlePlayFast = 7,
	kCMIODeckShuttlePlayFaster = 8,
	kCMIODeckShuttlePlayFastest = 9,
	kCMIODeckShuttlePlayHighSpeed = 10
};

/* Return the queue that holds the buffers of a stream. */
extern OSStatus CMIOStreamCopyBufferQueue(CMIOStreamID streamID, CMIODeviceStreamQueueAlteredProc queueAlteredProc,
                                          void *queueAlteredRefCon, CMSimpleQueueRef *queue)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Start to play the tape of the deck of a stream. */
extern OSStatus CMIOStreamDeckPlay(CMIOStreamID streamID) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Stop the tape of the deck of a stream. */
extern OSStatus CMIOStreamDeckStop(CMIOStreamID streamID) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Move the tape of the deck of a stream at a speed (a kCMIODeckShuttle value). */
extern OSStatus CMIOStreamDeckJog(CMIOStreamID streamID, SInt32 speed) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Move the tape of the deck of a stream to a frame. */
extern OSStatus CMIOStreamDeckCueTo(CMIOStreamID streamID, UInt64 frameNumber, Boolean playOnCue)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Make a clock that follows the timing events of a device. */
extern OSStatus CMIOStreamClockCreate(CFAllocatorRef allocator, CFStringRef name, const void *sourceIdentifier,
                                      CMTime getTimeCallMinimumInterval, UInt32 numberOfEventsForRateSmoothing,
                                      UInt32 numberOfAveragesForRateSmoothing, CFTypeRef *clock)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Give a clock the device time that agrees with a host time. */
extern OSStatus CMIOStreamClockPostTimingEvent(CMTime eventTime, UInt64 hostTime, Boolean resynchronize,
                                               CFTypeRef clock) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Stop a clock that CMIOStreamClockCreate made. */
extern OSStatus CMIOStreamClockInvalidate(CFTypeRef clock) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the device time of a clock that agrees with a host time. */
extern CMTime CMIOStreamClockConvertHostTimeToDeviceTime(UInt64 hostTime, CFTypeRef clock)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

#pragma pack(pop)

#if defined(__cplusplus)
}
#endif

#endif /* CMIOHARDWARESTREAM_H */
