/*
 * AppleFWAudioUserLib.h: FWAUserLib, the user library of the
 * AppleFWAudio driver for FireWire audio devices. A program opens a
 * device, reads and writes its registers, sends AV/C commands, and
 * makes and controls isochronous audio and MIDI streams. A program can
 * also publish a virtual FireWire audio device with its engines,
 * streams and MIDI plugs.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published FireWire audio documentation and the
 * exported interface of FWAUserLib.
 *
 * Each function returns noErr (0) or an error code.
 */
#ifndef __AppleFWAudioUserLib__
#define __AppleFWAudioUserLib__

#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOKitLib.h>
#include <IOKit/firewire/IOFireWireFamilyCommon.h>
#include <FWAUserLib/AppleFWAudioUserClientCommon.h>

#ifndef __cplusplus
#include <stdbool.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if !__LP64__
/* The function that the driver calls when the state of a stream changes. */
typedef void (*FWAStreamNotificationProc)(UInt32 state, void *refCon);
#endif

/* A connection to the driver of one device. */
typedef struct OpaqueFWARef *FWARef;
/* An isochronous stream of a device. */
typedef struct OpaqueFWAIsochStreamRef *FWAIsochStreamRef;
/* A virtual FireWire audio device. */
typedef struct OpaqueFWADeviceRef *FWADeviceRef;
/* An audio engine of a virtual device. */
typedef struct OpaqueFWAEngineRef *FWAEngineRef;
/* An audio stream of a virtual device. */
typedef struct OpaqueFWAAudioStreamRef *FWAAudioStreamRef;
/* A MIDI stream of a virtual device. */
typedef struct OpaqueFWAMIDIStreamRef *FWAMIDIStreamRef;
/* A MIDI plug of a MIDI stream. */
typedef struct OpaqueFWAMIDIPlugRef *FWAMIDIPlugRef;

/* The identifier of a device. */
typedef UInt32 FWADeviceID;

/* Devices. */

/* Gets the node IDs of the FireWire audio devices. On input deviceCount is the size of the array. */
extern OSStatus FWACountDevices(UInt16 *deviceNodeIDArray, UInt16 *deviceCount);
/* Opens a connection to the device at nodeID. */
extern OSStatus FWAOpen(UInt32 nodeID, FWARef *outRef);
/* Opens a connection to the local (Macintosh) FireWire audio node. */
extern OSStatus FWAOpenLocal(FWARef *outRef);
/* Closes a connection. */
extern OSStatus FWAClose(FWARef inRef);
/* Reads inDataSize bytes from the register inSubAddress of the unit inAddress. */
extern OSStatus FWARead(FWARef inRef, UInt8 inAddress, UInt8 inSubAddress, ByteCount inDataSize, void *inDataPtr);
/* Writes inDataSize bytes to the register inSubAddress of the unit inAddress. */
extern OSStatus FWAWrite(FWARef inRef, UInt8 inAddress, UInt8 inSubAddress, ByteCount inDataSize, const void *inDataPtr);
/* Gets the node ID and the bus generation of the device. */
extern OSStatus FWAGetNodeID(FWARef inRef, UInt32 *outNodeID, UInt32 *outGeneration);
/* Gets the GUID of the device. */
extern OSStatus FWAGetGUID(FWARef inRef, UInt64 *guid);
/* Gets the GUID of the Macintosh. */
extern OSStatus FWAGetMacGUID(FWARef inRef, UInt64 *guid);

/* Register access and AV/C. */

/* Reads a quadlet (4 bytes) at address. */
extern OSStatus FWAReadQuadlet(FWARef inRef, FWAddressPtr address, UInt32 *outData);
/* Reads a block at address. On input size is the size of outData. */
extern OSStatus FWAReadBlock(FWARef inRef, FWAddressPtr address, UInt32 *size, UInt8 *outData);
/* Sends an AV/C command and gets the response. */
extern OSStatus FWAExecuteAVC(FWARef inRef, UInt8 *cmd, UInt32 cmdSize, UInt8 *response, UInt32 *responseSize);
/* Writes a quadlet (4 bytes) at address. */
extern OSStatus FWAWriteQuadlet(FWARef inRef, FWAddressPtr address, UInt32 data);
/* Writes a block at address. */
extern OSStatus FWAWriteBlock(FWARef inRef, FWAddressPtr address, UInt32 size, const UInt8 *data);

/* MIDI streams. */

/* Makes a MIDI stream (kMIDIStreamOut or kMIDIStreamIn) on the sequence sequenceNum. */
extern OSStatus FWACreateMIDIStream(FWARef inRef, UInt32 midiIO, UInt32 bufSizeInBytes, void *buf, UInt32 sequenceNum, UInt32 *midiStreamRef);
/* Disposes of a MIDI stream. */
extern OSStatus FWADisposeMIDIStream(FWARef inRef, UInt32 midiStreamRef);
/* Writes writeMsgLength MIDI bytes to a MIDI stream. */
extern OSStatus FWAWriteMIDIData(FWARef inRef, UInt32 midiStreamRef, UInt32 writeMsgLength, UInt8 *buf);
/* Reads the MIDI bytes that a MIDI stream received. */
extern OSStatus FWAReadMIDIData(FWARef inRef, UInt32 midiStreamRef, FWAMIDIReadBuf *buf);

/* Device information. */

/* Gets the cycle time offset of the device. */
extern OSStatus FWAGetCycleTimeOffset(FWARef inRef, UInt32 *cycleTimeOffset);
/* Sets the cycle time offset of the device. */
extern OSStatus FWASetCycleTimeOffset(FWARef inRef, UInt32 cycleTimeOffset);
/* Gets the vendor ID of the device. */
extern OSStatus FWAGetVendorID(FWARef inRef, UInt32 *vendorID);
/* Gets the name of the device (at most kFWAudioMaxNameSize bytes). */
extern OSStatus FWAGetDeviceName(FWARef inRef, char *name);
/* Gets the name of the vendor of the device (at most kFWAudioMaxNameSize bytes). */
extern OSStatus FWAGetVendorName(FWARef inRef, char *name);
/* Tells if the device can send and receive MIDI. */
extern OSStatus FWAIsMIDICapable(FWARef inRef, bool *supportsMIDI);
/* Gets the number of MIDI input plugs. */
extern OSStatus FWAGetNumMIDIInputPlugs(FWARef inRef, UInt32 *plugs);
/* Gets the number of MIDI output plugs. */
extern OSStatus FWAGetNumMIDIOutputPlugs(FWARef inRef, UInt32 *plugs);
/* Sets the number of MIDI input plugs. */
extern OSStatus FWASetNumMIDIInputPlugs(FWARef inRef, UInt32 plugs);
/* Sets the number of MIDI output plugs. */
extern OSStatus FWASetNumMIDIOutputPlugs(FWARef inRef, UInt32 plugs);
/* Gets the number of audio input plugs. */
extern OSStatus FWAGetNumAudioInputPlugs(FWARef inRef, UInt32 *plugs);
/* Gets the number of audio output plugs. */
extern OSStatus FWAGetNumAudioOutputPlugs(FWARef inRef, UInt32 *plugs);

/* Audio streams of a device. */

/* Makes an audio stream in the direction audioIO. */
extern OSStatus FWACreateAudioStream(FWARef inRef, UInt32 audioIO, UInt32 *audioStreamRef, UInt32 *sequenceNum);
/* Disposes of an audio stream. */
extern OSStatus FWADisposeAudioStream(FWARef inRef, UInt32 audioStreamRef);
/* Gets the sample rate of the device. */
extern OSStatus FWAGetDeviceSampleRate(FWARef inRef, UInt32 *rate);
/* Gets the send mode of the device (blocking or non-blocking). */
extern OSStatus FWAGetDeviceSendMode(FWARef inRef, UInt32 *mode);
/* Copies the status of the device (an FWADeviceStatus) to outData. */
extern OSStatus FWAGetDeviceStatus(FWARef inRef, void *outData, UInt32 inSize);
/* Gets the numbers of channels and the isochronous channels of an audio stream. */
extern OSStatus FWAGetDeviceStreamInfo(FWARef inRef, UInt32 audioStreamRef, UInt32 *numInput, UInt32 *inputIsochChan, UInt32 *numOutput, UInt32 *outputIsochChan);

/* Asynchronous calls. */

/* Gets a run loop source for the asynchronous calls. */
extern OSStatus FWAInitAEvntSource(FWARef inRef, CFRunLoopSourceRef *source, void *refcon);
/* Makes the Mach port that gets the asynchronous completions. */
extern OSStatus CreateAsyncWakePort(FWARef inRef, mach_port_t *notifyPort);
/* Returns the run loop source of the asynchronous calls. */
extern CFRunLoopSourceRef FWAGetAEvntSource(FWARef inRef);
/* Writes MIDI bytes and calls callback when the write is done. */
extern OSStatus FWAWriteMIDIDataAsync(FWARef inRef, UInt32 midiStreamRef, UInt32 writeMsgLength, IOAsyncCallback1 callback, void *refCon);
/* Reads MIDI bytes and calls callback when data arrives. */
extern OSStatus FWAReadMIDIDataAsync(FWARef inRef, UInt32 midiStreamRef, UInt32 readBufSize, IOAsyncCallback2 callback, void *refCon);

/* Stream configuration. */

/* Sets the numbers of channels and the isochronous channels of an audio stream. */
extern OSStatus FWASetDeviceStreamInfo(FWARef inRef, UInt32 audioStreamRef, UInt32 numInput, UInt32 inputIsochChan, UInt32 numOutput, UInt32 outputIsochChan, bool update);
/* Synchronizes the driver with the device. */
extern OSStatus FWASyncUpDevice(FWARef inRef);
/* Gets the maximum bus speed of the device. */
extern OSStatus FWAGetMaxSpeed(FWARef inRef, IOFWSpeed *speed);
/* Gets the maximum numbers of input and output isochronous channels. */
extern OSStatus FWAGetMaxIsochChannels(FWARef inRef, UInt32 *inChannels, UInt32 *outChannels);
/* Gets the maximum number of sequences of a stream. */
extern OSStatus FWAGetMaxSequences(FWARef inRef, UInt32 *numSequences);
/* Gets the sample rates of the device. On input count is the size of sampleRates. */
extern OSStatus FWAGetSupportedSampleRates(FWARef inRef, UInt32 *sampleRates, UInt32 *count);
/* Gets the audio types of the device. On input count is the size of audioTypes. */
extern OSStatus FWAGetSupportedAudioTypes(FWARef inRef, FWAudioType *audioTypes, UInt32 *count);

/* Isochronous streams. */

/* Gets the isochronous streams of the device. On input count is the size of isochStreamRef. */
extern OSStatus FWAGetCurrentIsochStreamRefs(FWARef inRef, FWAIsochStreamRef *isochStreamRef, UInt32 *count);
/* Gets the state of a stream. */
extern OSStatus FWAGetIsochStreamState(FWARef inRef, FWAIsochStreamRef isochStreamRef, FWAStreamState *state);
/* Gets the direction of a stream. */
extern OSStatus FWAGetIsochStreamDirection(FWARef inRef, FWAIsochStreamRef isochStreamRef, FWAStreamDirection *direction);
/* Gets the isochronous channel of a stream. */
extern OSStatus FWAGetIsochStreamChannelID(FWARef inRef, FWAIsochStreamRef isochStreamRef, UInt32 *channelID);
/* Sets the isochronous channel of a stream. */
extern OSStatus FWASetIsochStreamChannelID(FWARef inRef, FWAIsochStreamRef isochStreamRef, UInt32 channelID);
/* Gets the sample rate of a stream. */
extern OSStatus FWAGetIsochStreamSampleRate(FWARef inRef, FWAIsochStreamRef isochStreamRef, UInt32 *rate);
/* Sets the sample rate of a stream. */
extern OSStatus FWASetIsochStreamSampleRate(FWARef inRef, FWAIsochStreamRef isochStreamRef, UInt32 rate);
/* Gets the bus speed of an output stream. */
extern OSStatus FWAGetIsochStreamOutputSpeed(FWARef inRef, FWAIsochStreamRef isochStreamRef, IOFWSpeed *speed);
/* Sets the bus speed of an output stream. */
extern OSStatus FWASetIsochStreamOutputSpeed(FWARef inRef, FWAIsochStreamRef isochStreamRef, IOFWSpeed speed);
/* Gets the audio type of a stream. */
extern OSStatus FWAGetIsochStreamAudioType(FWARef inRef, FWAIsochStreamRef isochStreamRef, FWAudioType *type);
/* Sets the audio type of a stream. */
extern OSStatus FWASetIsochStreamAudioType(FWARef inRef, FWAIsochStreamRef isochStreamRef, FWAudioType type);
/* Makes an isochronous stream on channelNumber. */
extern OSStatus FWACreateIsochStream(FWARef inRef, UInt32 channelNumber, FWAStreamDirection direction, UInt32 numAudioChannels, UInt32 numMIDIChannels, FWAIsochStreamRef *isochStreamRef);
/* Disposes of an isochronous stream. */
extern OSStatus FWADisposeIsochStream(FWARef inRef, FWAIsochStreamRef isochStreamRef);
/* Starts an isochronous stream. */
extern OSStatus FWAStartIsochStream(FWARef inRef, FWAIsochStreamRef isochStreamRef);
/* Stops an isochronous stream. */
extern OSStatus FWAStopIsochStream(FWARef inRef, FWAIsochStreamRef isochStreamRef);
/* Gets the number of audio sequences of a stream. */
extern OSStatus FWAGetIsochStreamAudioSequenceCount(FWARef inRef, FWAIsochStreamRef isochStreamRef, UInt32 *numAudioSequence);
/* Sets the number of audio sequences of a stream. */
extern OSStatus FWASetIsochStreamAudioSequenceCount(FWARef inRef, FWAIsochStreamRef isochStreamRef, UInt32 numAudioSequence);
/* Gets the number of MIDI sequences of a stream. */
extern OSStatus FWAGetIsochStreamMIDISequenceCount(FWARef inRef, FWAIsochStreamRef isochStreamRef, UInt32 *numMIDISequence);
/* Sets the number of MIDI sequences of a stream. */
extern OSStatus FWASetIsochStreamMIDISequenceCount(FWARef inRef, FWAIsochStreamRef isochStreamRef, UInt32 numMIDISequence);

/* Virtual devices. */

/* Publishes a virtual FireWire audio device. guid is a string of hexadecimal digits. */
extern OSStatus FWACreateFWAudioDevice(FWARef inRef, const char *deviceName, UInt32 vendorID, const char *guid, FWADeviceRef *device);
/* Removes a virtual device. */
extern OSStatus FWADisposeFWAudioDevice(FWARef inRef, FWADeviceRef device);
/* Starts a virtual device. */
extern OSStatus FWAStartFWAudioDevice(FWARef inRef, FWADeviceRef device);
/* Stops a virtual device. */
extern OSStatus FWAStopFWAudioDevice(FWARef inRef, FWADeviceRef device);
/* Adds an audio engine with input, output or both to a virtual device. */
extern OSStatus FWACreateFWAudioEngine(FWARef inRef, FWADeviceRef owningDevice, bool hasInput, bool hasOutput, FWAEngineRef *engine);
/* Removes an audio engine. */
extern OSStatus FWADisposeFWAudioEngine(FWARef inRef, FWAEngineRef engine);
/* Adds an audio stream to an isochronous stream. streamIdent has kFWAStreamIdentSize bytes. */
extern OSStatus FWACreateFWAudioStream(FWARef inRef, FWAIsochStreamRef owningIsochStreamRef, UInt32 channelNumber, UInt32 direction, UInt32 numAudioChannels, char *streamName, UInt8 *streamIdent, FWAAudioStreamRef *streamRef);
/* Removes an audio stream. */
extern OSStatus FWADisposeFWAudioStream(FWARef inRef, FWAAudioStreamRef streamRef);
/* Adds a MIDI stream to an isochronous stream. */
extern OSStatus FWACreateFWAudioMIDIStream(FWARef inRef, FWAIsochStreamRef owningIsochStreamRef, UInt32 sequenceNumber, UInt32 direction, FWAMIDIStreamRef *streamRef);
/* Removes a MIDI stream. */
extern OSStatus FWADisposeFWAudioMIDIStream(FWARef inRef, FWAMIDIStreamRef streamRef);
/* Adds a MIDI plug to a MIDI stream. plugIdent has kFWAStreamIdentSize bytes. */
extern OSStatus FWACreateFWAudioMIDIPlug(FWARef inRef, FWAMIDIStreamRef owningMIDIStreamRef, UInt8 mpxID, char *plugName, UInt8 *plugIdent, FWAMIDIPlugRef *streamRef);
/* Removes a MIDI plug. */
extern OSStatus FWADisposeFWAudioMIDIPlug(FWARef inRef, FWAMIDIPlugRef plugRef);

/* Clock and properties. */

/* Gets the stream and the sequence that give the sample clock. */
extern OSStatus FWAGetClockSource(FWARef inRef, FWAIsochStreamRef *streamRef, UInt32 *sequence);
/* Sets the stream and the sequence that give the sample clock. */
extern OSStatus FWASetClockSource(FWARef inRef, FWAIsochStreamRef streamRef, UInt32 sequence);
/* Enables or disables the automatic load of the driver for the device. */
extern OSStatus FWASetAutoLoad(FWARef inRef, bool enable);
/* Gets a property of the driver. On input size is the size of data. */
extern OSStatus FWAGetProperty(FWARef inRef, UInt32 propertyID, void *data, UInt32 *size);
/* Sets a property of the driver. */
extern OSStatus FWASetProperty(FWARef inRef, UInt32 propertyID, void *data, UInt32 size);

#ifdef __cplusplus
}
#endif

#endif /* __AppleFWAudioUserLib__ */
