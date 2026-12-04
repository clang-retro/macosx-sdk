/*
 * FWAUserLib.h: the FireWire audio user library of Mac OS X 10.5 and
 * later. It includes AppleFWAudioUserLib.h and adds the functions of
 * 10.5: audio plugs, MIDI device nubs, plug channels and properties,
 * the attachment of streams to isochronous channels, and the connections
 * to a service or to a local interface.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written
 * from the public FireWire audio documentation.
 */
#ifndef __FWAUserLib__
#define __FWAUserLib__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <IOKit/IOKitLib.h>
#include <IOKit/firewire/IOFireWireFamilyCommon.h>
#include <FWAUserLib/AppleFWAudioUserLib.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* An audio plug of an audio stream. */
typedef struct OpaqueFWAAudioPlugRef *FWAAudioPlugRef;
/* A MIDI device nub of a virtual device. */
typedef struct OpaqueFWAMIDIDeviceNubRef *FWAMIDIDeviceNubRef;

/* Connections. */

/* Opens a connection to the local FireWire audio node of the interface with the GUID guid. */
extern OSStatus FWAOpenLocalWithInterface(UInt64 guid, UInt32 options, FWARef *outRef);
/* Opens a connection to the driver of the service. */
extern OSStatus FWAOpenWithService(io_service_t, UInt32 options, FWARef *outRef);
/* Gets the FireWire session of the connection. */
extern OSStatus FWAGetSessionRef(FWARef inRef, IOFireWireSessionRef *sessionRef);
/* Sets the path of the plug-in for the engine of the device with vendorID and modelID. */
extern OSStatus FWASetPluginPath(FWARef inRef, FWAEngineRef engine, UInt32 vendorID, UInt32 modelID, const char *pluginPath);

/* Isochronous streams. */

/* Reserves count sequences of the type type in the isochronous stream. */
extern OSStatus FWAReserveIsochSequences(FWARef inRef, FWAIsochStreamRef isochStream, FWAudioType type, UInt32 count);
/* Attaches an audio stream to an isochronous channel. */
extern OSStatus FWAAttachFWAudioStream(FWARef inRef, FWAAudioStreamRef streamRef, FWAIsochStreamRef isochChannel);
/* Attaches a MIDI stream to an isochronous channel. */
extern OSStatus FWAAttachFWAudioMIDIStream(FWARef inRef, FWAMIDIStreamRef streamRef, FWAIsochStreamRef isochChannel);

/* Audio plugs. */

/* Adds an audio plug to an audio stream. plugIdent has kFWAStreamIdentSize bytes. */
extern OSStatus FWACreateFWAudioPlug(FWARef inRef, FWAAudioStreamRef owningStream, UInt32 channelID, char *plugName, UInt8 *plugIdent, FWAAudioPlugRef *streamRef);
/* Removes an audio plug. */
extern OSStatus FWADisposeFWAudioPlug(FWARef inRef, FWAAudioPlugRef plugRef);
/* Gets the plug with the index index and the direction dir of a device. */
extern OSStatus FWAGetIndexedFWAudioPlug(FWARef inRef, FWADeviceRef device, UInt32 index, UInt32 dir, FWAAudioPlugRef *plugRef);
/* Gets the channel of an audio plug. */
extern OSStatus FWAGetFWAudioPlugChannel(FWARef inRef, FWAAudioPlugRef streamRef, UInt32 *channelID);
/* Sets the channel of an audio plug. */
extern OSStatus FWASetFWAudioPlugChannel(FWARef inRef, FWAAudioPlugRef streamRef, UInt32 channelID);
/* Sets the property keyname of an audio plug to keyvalue. */
extern OSStatus FWASetFWAudioPlugProperty(FWARef inRef, FWAAudioPlugRef plugRef, const char *keyname, const char *keyvalue);

/* MIDI plugs and MIDI device nubs. */

/* Gets the MIDI plug with the index index and the direction dir of a MIDI device nub. */
extern OSStatus FWAGetIndexedFWAudioMIDIPlug(FWARef inRef, FWAMIDIDeviceNubRef device, UInt32 index, UInt32 dir, FWAMIDIPlugRef *plugRef);
/* Gets the channel of a MIDI plug. */
extern OSStatus FWAGetFWAudioMIDIPlugChannel(FWARef inRef, FWAMIDIPlugRef streamRef, UInt32 *channelID);
/* Sets the channel of a MIDI plug. */
extern OSStatus FWASetFWAudioMIDIPlugChannel(FWARef inRef, FWAMIDIPlugRef streamRef, UInt32 channelID);
/* Sets the property keyname of a MIDI plug to keyvalue. */
extern OSStatus FWASetFWAudioMIDIPlugProperty(FWARef inRef, FWAMIDIPlugRef plugRef, const char *keyname, const char *keyvalue);
/* Adds a MIDI device nub to a virtual device. */
extern OSStatus FWACreateFWAudioMIDIDeviceNub(FWARef inRef, FWADeviceRef owningDevice, const char *deviceName, UInt32 vendorID, const char *guid, const char *iconFilePath, UInt32 modelID, const char *editorPath, FWAMIDIDeviceNubRef *device);
/* Removes a MIDI device nub. */
extern OSStatus FWADisposeFWAudioMIDIDeviceNub(FWARef inRef, FWAMIDIDeviceNubRef device);
/* Attaches a MIDI plug to a MIDI device nub. */
extern OSStatus FWAMIDIDeviceNubAttachMIDIPlug(FWARef inRef, FWAMIDIDeviceNubRef midiDeviceNub, FWAMIDIPlugRef midiPlug);
/* Detaches a MIDI plug from its MIDI device nub. */
extern OSStatus FWAMIDIDeviceNubDetachMIDIPlug(FWARef inRef, FWAMIDIPlugRef midiPlug);
#endif

#ifdef __cplusplus
}
#endif

#endif /* __FWAUserLib__ */
