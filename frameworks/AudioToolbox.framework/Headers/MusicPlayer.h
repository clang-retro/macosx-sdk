/*
 * MusicPlayer.h: music sequences, tracks, events and the music player.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Toolbox documentation.
 */
#ifndef __MusicPlayer_h__
#define __MusicPlayer_h__

#include <AvailabilityMacros.h>
#include <CoreServices/CoreServices.h>
#include <CoreMIDI/CoreMIDI.h>
#include <AudioUnit/AudioUnit.h>
#include <AudioToolbox/AUGraph.h>
#include <AudioToolbox/CoreAudioClock.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The types of music event. */
typedef UInt32 MusicEventType;
enum {
	kMusicEventType_NULL = 0,
	kMusicEventType_ExtendedNote = 1,
	kMusicEventType_ExtendedControl = 2,
	kMusicEventType_ExtendedTempo = 3,
	kMusicEventType_User = 4,
	kMusicEventType_Meta = 5,
	kMusicEventType_MIDINoteMessage = 6,
	kMusicEventType_MIDIChannelMessage = 7,
	kMusicEventType_MIDIRawData = 8,
	kMusicEventType_Parameter = 9,
	kMusicEventType_AUPreset = 10
};

/* The flags of the load functions. */
typedef UInt32 MusicSequenceLoadFlags;
enum {
	kMusicSequenceLoadSMF_ChannelsToTracks = (1 << 0)
};

/* The time units of a sequence. */
typedef UInt32 MusicSequenceType;
enum {
	kMusicSequenceType_Beats = 'beat',
	kMusicSequenceType_Seconds = 'secs',
	kMusicSequenceType_Samples = 'samp'
};

/* The file types of a sequence. */
typedef UInt32 MusicSequenceFileTypeID;
enum {
	kMusicSequenceFile_MIDIType = 'midi',
	kMusicSequenceFile_iMelodyType = 'imel'
};

/* The flags of the file create functions. */
typedef UInt32 MusicSequenceFileFlags;
enum {
	kMusicSequenceFileFlags_EraseFile = 1
};

/* A time in beats. */
typedef Float64 MusicTimeStamp;
#define kMusicTimeStamp_EndOfTrack 1000000000.0

/* A MIDI note with a duration. */
typedef struct MIDINoteMessage {
	UInt8 channel;
	UInt8 note;
	UInt8 velocity;
	UInt8 releaseVelocity;
	Float32 duration;
} MIDINoteMessage;

/* A MIDI channel message. */
typedef struct MIDIChannelMessage {
	UInt8 status;
	UInt8 data1;
	UInt8 data2;
	UInt8 reserved;
} MIDIChannelMessage;

/* Raw MIDI data, such as a system exclusive message. */
typedef struct MIDIRawData {
	UInt32 length;
	UInt8 data[1];
} MIDIRawData;

/* A MIDI meta event. */
typedef struct MIDIMetaEvent {
	UInt8 metaEventType;
	UInt8 unused1;
	UInt8 unused2;
	UInt8 unused3;
	UInt32 dataLength;
	UInt8 data[1];
} MIDIMetaEvent;

/* The data of a user event. */
typedef struct MusicEventUserData {
	UInt32 length;
	UInt8 data[1];
} MusicEventUserData;

/* A note event for a music device. */
typedef struct ExtendedNoteOnEvent {
	MusicDeviceInstrumentID instrumentID;
	MusicDeviceGroupID groupID;
	Float32 duration;
	MusicDeviceNoteParams extendedParams;
} ExtendedNoteOnEvent;

/* A control event for a music device. */
typedef struct ExtendedControlEvent {
	MusicDeviceGroupID groupID;
	AudioUnitParameterID controlID;
	Float32 value;
} ExtendedControlEvent;

/* An audio unit parameter event. */
typedef struct ParameterEvent {
	AudioUnitParameterID parameterID;
	AudioUnitScope scope;
	AudioUnitElement element;
	AudioUnitParameterValue value;
} ParameterEvent;

/* A tempo event. */
typedef struct ExtendedTempoEvent {
	Float64 bpm;
} ExtendedTempoEvent;

/* An audio unit preset event. */
typedef struct AUPresetEvent {
	AudioUnitScope scope;
	AudioUnitElement element;
	CFPropertyListRef preset;
} AUPresetEvent;

/* A player, a sequence, a track and an event iterator. */
typedef struct OpaqueMusicPlayer *MusicPlayer;
typedef struct OpaqueMusicSequence *MusicSequence;
typedef struct OpaqueMusicTrack *MusicTrack;
typedef struct OpaqueMusicEventIterator *MusicEventIterator;

typedef void (*MusicSequenceUserCallback)(void *inClientData, MusicSequence inSequence, MusicTrack inTrack, MusicTimeStamp inEventTime, const MusicEventUserData *inEventData, MusicTimeStamp inStartSliceBeat, MusicTimeStamp inEndSliceBeat);

/* The properties of a track. */
enum {
	kSequenceTrackProperty_LoopInfo = 0,
	kSequenceTrackProperty_OffsetTime = 1,
	kSequenceTrackProperty_MuteStatus = 2,
	kSequenceTrackProperty_SoloStatus = 3,
	kSequenceTrackProperty_AutomatedParameters = 4,
	kSequenceTrackProperty_TrackLength = 5,
	kSequenceTrackProperty_TimeResolution = 6
};

/* The loop information of a track. */
typedef struct MusicTrackLoopInfo {
	MusicTimeStamp loopDuration;
	SInt32 numberOfLoops;
} MusicTrackLoopInfo;

/* The error codes of the music player functions. */
enum {
	kAudioToolboxErr_InvalidSequenceType = -10846,
	kAudioToolboxErr_TrackIndexError = -10859,
	kAudioToolboxErr_TrackNotFound = -10858,
	kAudioToolboxErr_EndOfTrack = -10857,
	kAudioToolboxErr_StartOfTrack = -10856,
	kAudioToolboxErr_IllegalTrackDestination = -10855,
	kAudioToolboxErr_NoSequence = -10854,
	kAudioToolboxErr_InvalidEventType = -10853,
	kAudioToolboxErr_InvalidPlayerState = -10852,
	kAudioToolboxErr_CannotDoInCurrentContext = -10863
};

extern OSStatus NewMusicPlayer(MusicPlayer *outPlayer);
extern OSStatus DisposeMusicPlayer(MusicPlayer inPlayer);
extern OSStatus MusicPlayerSetSequence(MusicPlayer inPlayer, MusicSequence inSequence);
extern OSStatus MusicPlayerGetSequence(MusicPlayer inPlayer, MusicSequence *outSequence) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus MusicPlayerSetTime(MusicPlayer inPlayer, MusicTimeStamp inTime);
extern OSStatus MusicPlayerGetTime(MusicPlayer inPlayer, MusicTimeStamp *outTime);
extern OSStatus MusicPlayerGetHostTimeForBeats(MusicPlayer inPlayer, MusicTimeStamp inBeats, UInt64 *outHostTime) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MusicPlayerGetBeatsForHostTime(MusicPlayer inPlayer, UInt64 inHostTime, MusicTimeStamp *outBeats) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MusicPlayerPreroll(MusicPlayer inPlayer);
extern OSStatus MusicPlayerStart(MusicPlayer inPlayer);
extern OSStatus MusicPlayerStop(MusicPlayer inPlayer);
extern OSStatus MusicPlayerIsPlaying(MusicPlayer inPlayer, Boolean *outIsPlaying) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MusicPlayerSetPlayRateScalar(MusicPlayer inPlayer, Float64 inScaleRate) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus MusicPlayerGetPlayRateScalar(MusicPlayer inPlayer, Float64 *outScaleRate) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus NewMusicSequence(MusicSequence *outSequence);
extern OSStatus DisposeMusicSequence(MusicSequence inSequence);
extern OSStatus MusicSequenceNewTrack(MusicSequence inSequence, MusicTrack *outTrack);
extern OSStatus MusicSequenceDisposeTrack(MusicSequence inSequence, MusicTrack inTrack);
extern OSStatus MusicSequenceGetTrackCount(MusicSequence inSequence, UInt32 *outNumberOfTracks);
extern OSStatus MusicSequenceGetIndTrack(MusicSequence inSequence, UInt32 inTrackIndex, MusicTrack *outTrack);
extern OSStatus MusicSequenceGetTrackIndex(MusicSequence inSequence, MusicTrack inTrack, UInt32 *outTrackIndex);
extern OSStatus MusicSequenceGetTempoTrack(MusicSequence inSequence, MusicTrack *outTrack) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus MusicSequenceSetAUGraph(MusicSequence inSequence, AUGraph inGraph);
extern OSStatus MusicSequenceGetAUGraph(MusicSequence inSequence, AUGraph *outGraph);
extern OSStatus MusicSequenceSetMIDIEndpoint(MusicSequence inSequence, MIDIEndpointRef inEndpoint) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus MusicSequenceSetSequenceType(MusicSequence inSequence, MusicSequenceType inType) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus MusicSequenceGetSequenceType(MusicSequence inSequence, MusicSequenceType *outType) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus MusicSequenceFileLoad(MusicSequence inSequence, CFURLRef inFileRef, MusicSequenceFileTypeID inFileTypeHint, MusicSequenceLoadFlags inFlags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus MusicSequenceFileLoadData(MusicSequence inSequence, CFDataRef inData, MusicSequenceFileTypeID inFileTypeHint, MusicSequenceLoadFlags inFlags) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus MusicSequenceFileCreate(MusicSequence inSequence, CFURLRef inFileRef, MusicSequenceFileTypeID inFileType, MusicSequenceFileFlags inFlags, SInt16 inResolution) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus MusicSequenceFileCreateData(MusicSequence inSequence, MusicSequenceFileTypeID inFileType, MusicSequenceFileFlags inFlags, SInt16 inResolution, CFDataRef *outData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus MusicSequenceReverse(MusicSequence inSequence);
extern OSStatus MusicSequenceGetSecondsForBeats(MusicSequence inSequence, MusicTimeStamp inBeats, Float64 *outSeconds) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MusicSequenceGetBeatsForSeconds(MusicSequence inSequence, Float64 inSeconds, MusicTimeStamp *outBeats) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MusicSequenceSetUserCallback(MusicSequence inSequence, MusicSequenceUserCallback inCallback, void *inClientData) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus MusicSequenceBeatsToBarBeatTime(MusicSequence inSequence, MusicTimeStamp inBeats, UInt32 inSubbeatDivisor, CABarBeatTime *outBarBeatTime) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus MusicSequenceBarBeatTimeToBeats(MusicSequence inSequence, const CABarBeatTime *inBarBeatTime, MusicTimeStamp *outBeats) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern CFDictionaryRef MusicSequenceGetInfoDictionary(MusicSequence inSequence) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The file functions from before 10.5. */
extern OSStatus MusicSequenceLoadSMF(MusicSequence inSequence, const FSSpec *inFileSpec);
extern OSStatus MusicSequenceLoadSMFData(MusicSequence inSequence, CFDataRef inData) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MusicSequenceLoadSMFWithFlags(MusicSequence inSequence, const FSRef *inFileRef, MusicSequenceLoadFlags inFlags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus MusicSequenceLoadSMFDataWithFlags(MusicSequence inSequence, CFDataRef inData, MusicSequenceLoadFlags inFlags) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus MusicSequenceSaveMIDIFile(MusicSequence inSequence, const FSRef *inParentDirectory, CFStringRef inFileName, UInt16 inResolution, UInt32 inFlags) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
extern OSStatus MusicSequenceSaveSMF(MusicSequence inSequence, const FSSpec *inFileSpec, UInt16 inResolution);
extern OSStatus MusicSequenceSaveSMFData(MusicSequence inSequence, CFDataRef *outData, UInt16 inResolution) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

extern OSStatus MusicTrackGetSequence(MusicTrack inTrack, MusicSequence *outSequence);
extern OSStatus MusicTrackSetDestNode(MusicTrack inTrack, AUNode inNode);
extern OSStatus MusicTrackSetDestMIDIEndpoint(MusicTrack inTrack, MIDIEndpointRef inEndpoint) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus MusicTrackGetDestNode(MusicTrack inTrack, AUNode *outNode) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus MusicTrackGetDestMIDIEndpoint(MusicTrack inTrack, MIDIEndpointRef *outEndpoint) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus MusicTrackSetProperty(MusicTrack inTrack, UInt32 inPropertyID, void *inData, UInt32 inLength);
extern OSStatus MusicTrackGetProperty(MusicTrack inTrack, UInt32 inPropertyID, void *outData, UInt32 *ioLength);
extern OSStatus MusicTrackMoveEvents(MusicTrack inTrack, MusicTimeStamp inStartTime, MusicTimeStamp inEndTime, MusicTimeStamp inMoveTime);
extern OSStatus NewMusicTrackFrom(MusicTrack inSourceTrack, MusicTimeStamp inSourceStartTime, MusicTimeStamp inSourceEndTime, MusicTrack *outNewTrack);
extern OSStatus MusicTrackClear(MusicTrack inTrack, MusicTimeStamp inStartTime, MusicTimeStamp inEndTime);
extern OSStatus MusicTrackCut(MusicTrack inTrack, MusicTimeStamp inStartTime, MusicTimeStamp inEndTime);
extern OSStatus MusicTrackCopyInsert(MusicTrack inSourceTrack, MusicTimeStamp inSourceStartTime, MusicTimeStamp inSourceEndTime, MusicTrack inDestTrack, MusicTimeStamp inDestInsertTime);
extern OSStatus MusicTrackMerge(MusicTrack inSourceTrack, MusicTimeStamp inSourceStartTime, MusicTimeStamp inSourceEndTime, MusicTrack inDestTrack, MusicTimeStamp inDestInsertTime);

extern OSStatus MusicTrackNewMIDINoteEvent(MusicTrack inTrack, MusicTimeStamp inTimeStamp, const MIDINoteMessage *inMessage);
extern OSStatus MusicTrackNewMIDIChannelEvent(MusicTrack inTrack, MusicTimeStamp inTimeStamp, const MIDIChannelMessage *inMessage);
extern OSStatus MusicTrackNewMIDIRawDataEvent(MusicTrack inTrack, MusicTimeStamp inTimeStamp, const MIDIRawData *inRawData);
extern OSStatus MusicTrackNewExtendedNoteEvent(MusicTrack inTrack, MusicTimeStamp inTimeStamp, const ExtendedNoteOnEvent *inInfo);
extern OSStatus MusicTrackNewExtendedControlEvent(MusicTrack inTrack, MusicTimeStamp inTimeStamp, const ExtendedControlEvent *inInfo);
extern OSStatus MusicTrackNewParameterEvent(MusicTrack inTrack, MusicTimeStamp inTimeStamp, const ParameterEvent *inInfo) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MusicTrackNewExtendedTempoEvent(MusicTrack inTrack, MusicTimeStamp inTimeStamp, Float64 inBPM);
extern OSStatus MusicTrackNewMetaEvent(MusicTrack inTrack, MusicTimeStamp inTimeStamp, const MIDIMetaEvent *inMetaEvent);
extern OSStatus MusicTrackNewUserEvent(MusicTrack inTrack, MusicTimeStamp inTimeStamp, const MusicEventUserData *inUserData);
extern OSStatus MusicTrackNewAUPresetEvent(MusicTrack inTrack, MusicTimeStamp inTimeStamp, const AUPresetEvent *inPresetEvent) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

extern OSStatus NewMusicEventIterator(MusicTrack inTrack, MusicEventIterator *outIterator);
extern OSStatus DisposeMusicEventIterator(MusicEventIterator inIterator);
extern OSStatus MusicEventIteratorSeek(MusicEventIterator inIterator, MusicTimeStamp inTimeStamp);
extern OSStatus MusicEventIteratorNextEvent(MusicEventIterator inIterator);
extern OSStatus MusicEventIteratorPreviousEvent(MusicEventIterator inIterator);
extern OSStatus MusicEventIteratorGetEventInfo(MusicEventIterator inIterator, MusicTimeStamp *outTimeStamp, MusicEventType *outEventType, const void **outEventData, UInt32 *outEventDataSize);
extern OSStatus MusicEventIteratorSetEventInfo(MusicEventIterator inIterator, MusicEventType inEventType, const void *inEventData) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MusicEventIteratorSetEventTime(MusicEventIterator inIterator, MusicTimeStamp inTimeStamp);
extern OSStatus MusicEventIteratorDeleteEvent(MusicEventIterator inIterator);
extern OSStatus MusicEventIteratorHasPreviousEvent(MusicEventIterator inIterator, Boolean *outHasPrevEvent);
extern OSStatus MusicEventIteratorHasNextEvent(MusicEventIterator inIterator, Boolean *outHasNextEvent);
extern OSStatus MusicEventIteratorHasCurrentEvent(MusicEventIterator inIterator, Boolean *outHasCurEvent) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
