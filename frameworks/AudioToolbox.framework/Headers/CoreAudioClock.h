/*
 * CoreAudioClock.h: a clock that syncs audio, MIDI and host time.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Toolbox documentation.
 */
#ifndef __CoreAudioClock_h__
#define __CoreAudioClock_h__

#include <AvailabilityMacros.h>
#include <CoreAudio/CoreAudioTypes.h>
#include <CoreMIDI/CoreMIDI.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A clock. */
typedef struct OpaqueCAClock *CAClockRef;

typedef UInt32 CAClockPropertyID;
typedef UInt32 CAClockTimebase;
typedef UInt32 CAClockSyncMode;
typedef UInt32 CAClockSMPTEFormat;
typedef UInt32 CAClockMessage;
typedef UInt32 CAClockTimeFormat;
typedef Float64 CAClockSamples;
typedef Float64 CAClockBeats;
typedef Float64 CAClockTempo;
typedef Float64 CAClockSeconds;

/* The properties of a clock. */
enum {
	kCAClockProperty_InternalTimebase = 'intb',
	kCAClockProperty_TimebaseSource = 'itbs',
	kCAClockProperty_SyncMode = 'synm',
	kCAClockProperty_SyncSource = 'syns',
	kCAClockProperty_SMPTEFormat = 'smpf',
	kCAClockProperty_SMPTEOffset = 'smpo',
	kCAClockProperty_MIDIClockDestinations = 'mbcd',
	kCAClockProperty_MTCDestinations = 'mtcd',
	kCAClockProperty_MTCFreewheelTime = 'mtfw',
	kCAClockProperty_TempoMap = 'tmpo',
	kCAClockProperty_MeterTrack = 'metr',
	kCAClockProperty_Name = 'name',
	kCAClockProperty_SendMIDISPP = 'mspp'
};

/* The time bases. */
enum {
	kCAClockTimebase_HostTime = 'host',
	kCAClockTimebase_AudioDevice = 'audi',
	kCAClockTimebase_AudioOutputUnit = 'auou'
};

/* The sync modes. */
enum {
	kCAClockSyncMode_Internal = 'intr',
	kCAClockSyncMode_MIDIClockTransport = 'mclk',
	kCAClockSyncMode_MTCTransport = 'mmtc'
};

/* The time formats. */
enum {
	kCAClockTimeFormat_HostTime = 'host',
	kCAClockTimeFormat_Samples = 'samp',
	kCAClockTimeFormat_Beats = 'beat',
	kCAClockTimeFormat_Seconds = 'secs',
	kCAClockTimeFormat_SMPTESeconds = 'smps',
	kCAClockTimeFormat_SMPTETime = 'smpt',
	kCAClockTimeFormat_AbsoluteSeconds = 'asec'
};

/* The error codes of the clock functions. */
enum {
	kCAClock_UnknownPropertyError = -66816,
	kCAClock_InvalidPropertySizeError = -66815,
	kCAClock_InvalidTimeFormatError = -66814,
	kCAClock_InvalidSyncModeError = -66813,
	kCAClock_InvalidSyncSourceError = -66812,
	kCAClock_InvalidTimebaseError = -66811,
	kCAClock_InvalidTimebaseSourceError = -66810,
	kCAClock_InvalidSMPTEFormatError = -66809,
	kCAClock_InvalidSMPTEOffsetError = -66808,
	kCAClock_InvalidUnitError = -66807,
	kCAClock_InvalidPlayRateError = -66806,
	kCAClock_CannotSetTimeError = -66805
};

/* The messages to clock listeners. */
enum {
	kCAClockMessage_StartTimeSet = 'stim',
	kCAClockMessage_Started = 'strt',
	kCAClockMessage_Stopped = 'stop',
	kCAClockMessage_Armed = 'armd',
	kCAClockMessage_Disarmed = 'darm',
	kCAClockMessage_PropertyChanged = 'pchg',
	kCAClockMessage_WrongSMPTEFormat = '?smp'
};

/* A tempo change at a beat. */
typedef struct CATempoMapEntry {
	CAClockBeats beats;
	CAClockTempo tempoBPM;
} CATempoMapEntry;

/* A list of tempo changes. */
typedef struct CATempoMap {
	UInt32 count;
	CATempoMapEntry entries[1];
} CATempoMap;

/* A meter change at a beat. */
typedef struct CAMeterTrackEntry {
	CAClockBeats beats;
	UInt16 meterNumer;
	UInt16 meterDenom;
} CAMeterTrackEntry;

/* A list of meter changes. */
typedef struct CAMeterTrack {
	UInt32 count;
	CAMeterTrackEntry entries[1];
} CAMeterTrack;

/* A time in bars, beats and subbeats. */
typedef struct CABarBeatTime {
	SInt32 bar;
	UInt16 beat;
	UInt16 subbeat;
	UInt16 subbeatDivisor;
	UInt16 reserved;
} CABarBeatTime;

/* A time in one of the clock time formats. */
typedef struct CAClockTime {
	CAClockTimeFormat format;
	UInt32 reserved;
	union {
		UInt64 hostTime;
		CAClockSamples samples;
		CAClockBeats beats;
		CAClockSeconds seconds;
		SMPTETime smpte;
	} time;
} CAClockTime;

typedef void (*CAClockListenerProc)(void *userData, CAClockMessage message, const void *param);

extern OSStatus CAClockNew(UInt32 inReservedFlags, CAClockRef *outCAClock) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockDispose(CAClockRef inCAClock) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockGetPropertyInfo(CAClockRef inCAClock, CAClockPropertyID inPropertyID, UInt32 *outSize, Boolean *outWritable) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockGetProperty(CAClockRef inCAClock, CAClockPropertyID inPropertyID, UInt32 *ioPropertyDataSize, void *outPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockSetProperty(CAClockRef inCAClock, CAClockPropertyID inPropertyID, UInt32 inPropertyDataSize, const void *inPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockAddListener(CAClockRef inCAClock, CAClockListenerProc inListenerProc, void *inUserData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockRemoveListener(CAClockRef inCAClock, CAClockListenerProc inListenerProc, void *inUserData) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockSetCurrentTime(CAClockRef inCAClock, const CAClockTime *inTime) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockGetCurrentTime(CAClockRef inCAClock, CAClockTimeFormat inTimeFormat, CAClockTime *outTime) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockGetStartTime(CAClockRef inCAClock, CAClockTimeFormat inTimeFormat, CAClockTime *outTime) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockTranslateTime(CAClockRef inCAClock, const CAClockTime *inTime, CAClockTimeFormat inOutputTimeFormat, CAClockTime *outTime) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockStart(CAClockRef inCAClock) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockStop(CAClockRef inCAClock) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockArm(CAClockRef inCAClock) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockDisarm(CAClockRef inCAClock) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockSetPlayRate(CAClockRef inCAClock, Float64 inPlayRate) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockGetPlayRate(CAClockRef inCAClock, Float64 *outPlayRate) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockGetCurrentTempo(CAClockRef inCAClock, CAClockTempo *outTempo, CAClockTime *outTimestamp) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockSetCurrentTempo(CAClockRef inCAClock, CAClockTempo inTempo, const CAClockTime *inTimestamp) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockSecondsToSMPTETime(CAClockRef inCAClock, CAClockSeconds inSeconds, UInt16 inSubframeDivisor, SMPTETime *outSMPTETime) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockSMPTETimeToSeconds(CAClockRef inCAClock, const SMPTETime *inSMPTETime, CAClockSeconds *outSeconds) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockBeatsToBarBeatTime(CAClockRef inCAClock, CAClockBeats inBeats, UInt16 inSubbeatDivisor, CABarBeatTime *outBarBeatTime) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockBarBeatTimeToBeats(CAClockRef inCAClock, const CABarBeatTime *inBarBeatTime, CAClockBeats *outBeats) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus CAClockParseMIDI(CAClockRef inCAClock, const MIDIPacketList *inMIDIPacketList) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
