/*
 * MIDIThruConnection.h: the play-through connections of CoreMIDI
 * (10.2 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CoreMIDI documentation.
 *
 * A thru connection sends the MIDI data of its sources to its
 * destinations, and can filter and change the data. The parameters go
 * to the functions as the bytes of a MIDIThruConnectionParams in a
 * CFData.
 */
#ifndef __MIDIThruConnection_h__
#define __MIDIThruConnection_h__

#include <CoreMIDI/MIDIServices.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A thru connection. */
typedef struct OpaqueMIDIThruConnection *MIDIThruConnectionRef;

/* A table that maps each 7-bit value to another. */
typedef struct MIDIValueMap {
	UInt8 value[128];
} MIDIValueMap;

/* The transforms. */
typedef UInt16 MIDITransformType;
enum {
	kMIDITransform_None = 0,
	kMIDITransform_FilterOut = 1,
	kMIDITransform_MapControl = 2,
	kMIDITransform_Add = 8,
	kMIDITransform_Scale = 9,
	kMIDITransform_MinValue = 10,
	kMIDITransform_MaxValue = 11,
	kMIDITransform_MapValue = 12
};

/* The most sources or destinations of a thru connection. */
enum {
	kMIDIThruConnection_MaxEndpoints = 8
};

/* The kinds of controller. */
typedef UInt8 MIDITransformControlType;
enum {
	kMIDIControlType_7Bit = 0,
	kMIDIControlType_14Bit = 1,
	kMIDIControlType_7BitRPN = 2,
	kMIDIControlType_14BitRPN = 3,
	kMIDIControlType_7BitNRPN = 4,
	kMIDIControlType_14BitNRPN = 5
};

/* A transform of one kind of event. */
typedef struct MIDITransform {
	MIDITransformType transform;
	SInt16 param;
} MIDITransform;

/* A transform of a controller. */
typedef struct MIDIControlTransform {
	MIDITransformControlType controlType;
	MIDITransformControlType remappedControlType;
	UInt16 controlNumber;
	MIDITransformType transform;
	SInt16 param;
} MIDIControlTransform;

/* A source or destination: the endpoint, or its unique ID. */
typedef struct MIDIThruConnectionEndpoint {
	MIDIEndpointRef endpointRef;
	MIDIUniqueID uniqueID;
} MIDIThruConnectionEndpoint;

/*
 * The parameters of a thru connection. numControlTransforms
 * MIDIControlTransform structures and numMaps MIDIValueMap structures
 * follow the structure.
 */
typedef struct MIDIThruConnectionParams {
	UInt32 version;
	UInt32 numSources;
	MIDIThruConnectionEndpoint sources[kMIDIThruConnection_MaxEndpoints];
	UInt32 numDestinations;
	MIDIThruConnectionEndpoint destinations[kMIDIThruConnection_MaxEndpoints];
	UInt8 channelMap[16];
	UInt8 lowVelocity, highVelocity;
	UInt8 lowNote, highNote;
	MIDITransform noteNumber;
	MIDITransform velocity;
	MIDITransform keyPressure;
	MIDITransform channelPressure;
	MIDITransform programChange;
	MIDITransform pitchBend;
	UInt8 filterOutSysEx;
	UInt8 filterOutMTC;
	UInt8 filterOutBeatClock;
	UInt8 filterOutTuneRequest;
	UInt8 reserved2[3];
	UInt8 filterOutAllControls;
	UInt16 numControlTransforms;
	UInt16 numMaps;
	UInt16 reserved3[4];
} MIDIThruConnectionParams;

/* Return the size of the parameters P with their transforms and maps. */
#define MIDIThruConnectionParamsSize(p) \
	(sizeof(MIDIThruConnectionParams) + (p)->numControlTransforms * sizeof(MIDIControlTransform) + \
	 (p)->numMaps * sizeof(MIDIValueMap))

extern void MIDIThruConnectionParamsInitialize(MIDIThruConnectionParams *inConnectionParams) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MIDIThruConnectionCreate(CFStringRef inPersistentOwnerID, CFDataRef inConnectionParams, MIDIThruConnectionRef *outConnection) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MIDIThruConnectionDispose(MIDIThruConnectionRef connection) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MIDIThruConnectionGetParams(MIDIThruConnectionRef connection, CFDataRef *outConnectionParams) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MIDIThruConnectionSetParams(MIDIThruConnectionRef connection, CFDataRef inConnectionParams) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MIDIThruConnectionFind(CFStringRef inPersistentOwnerID, CFDataRef *outConnectionList) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
