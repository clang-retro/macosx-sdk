/*
 * MusicDevice.h: the interface of the music device audio units
 * (software synthesizers).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Unit documentation.
 */
#ifndef __MusicDevice_h__
#define __MusicDevice_h__

#include <AudioUnit/AUComponent.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef UInt32 MusicDeviceInstrumentID;
typedef UInt32 MusicDeviceGroupID;
typedef UInt32 NoteInstanceID;
typedef AudioUnit MusicDeviceComponent;

/* The pitch and velocity of a note. */
typedef struct MusicDeviceStdNoteParams {
	UInt32 argCount;
	Float32 mPitch;
	Float32 mVelocity;
} MusicDeviceStdNoteParams;

/* The value of a control of a note. */
typedef struct NoteParamsControlValue {
	AudioUnitParameterID mID;
	AudioUnitParameterValue mValue;
} NoteParamsControlValue;

/* The pitch, velocity and controls of a note. */
typedef struct MusicDeviceNoteParams {
	UInt32 argCount;
	Float32 mPitch;
	Float32 mVelocity;
	NoteParamsControlValue mControls[1];
} MusicDeviceNoteParams;

enum {
	kMusicNoteEvent_UseGroupInstrument = 0xFFFFFFFF,
	kMusicNoteEvent_Unused = 0xFFFFFFFF
};

extern OSStatus MusicDeviceMIDIEvent(MusicDeviceComponent inUnit, UInt32 inStatus, UInt32 inData1, UInt32 inData2, UInt32 inOffsetSampleFrame);
extern OSStatus MusicDeviceSysEx(MusicDeviceComponent inUnit, const UInt8 *inData, UInt32 inLength);
extern OSStatus MusicDevicePrepareInstrument(MusicDeviceComponent inUnit, MusicDeviceInstrumentID inInstrument);
extern OSStatus MusicDeviceReleaseInstrument(MusicDeviceComponent inUnit, MusicDeviceInstrumentID inInstrument);
extern OSStatus MusicDeviceStartNote(MusicDeviceComponent inUnit, MusicDeviceInstrumentID inInstrument, MusicDeviceGroupID inGroupID, NoteInstanceID *outNoteInstanceID, UInt32 inOffsetSampleFrame, const MusicDeviceNoteParams *inParams);
extern OSStatus MusicDeviceStopNote(MusicDeviceComponent inUnit, MusicDeviceGroupID inGroupID, NoteInstanceID inNoteInstanceID, UInt32 inOffsetSampleFrame);

/* The Component Manager selectors of the functions. */
enum {
	kMusicDeviceRange = 0x0100,
	kMusicDeviceMIDIEventSelect = 0x0101,
	kMusicDeviceSysExSelect = 0x0102,
	kMusicDevicePrepareInstrumentSelect = 0x0103,
	kMusicDeviceReleaseInstrumentSelect = 0x0104,
	kMusicDeviceStartNoteSelect = 0x0105,
	kMusicDeviceStopNoteSelect = 0x0106
};

#ifdef __cplusplus
}
#endif

#endif
