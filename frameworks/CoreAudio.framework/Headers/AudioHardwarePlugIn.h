/*
 * AudioHardwarePlugIn.h: the interface of an audio hardware plug-in of
 * the Core Audio HAL (Mac OS X 10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Audio documentation.
 *
 * A HAL plug-in is a CFPlugIn. Its factory returns an
 * AudioHardwarePlugInRef: a pointer to a pointer to the table of
 * functions below. The HAL calls the functions of the table to operate
 * the devices and streams of the plug-in. The plug-in calls the
 * functions of this header to tell the HAL about its devices and
 * streams and about changes of their properties.
 *
 * The table gives the functions of kAudioHardwarePlugInInterface2ID.
 * This header does not give the functions that Mac OS X 10.4 adds to
 * the table.
 */
#ifndef __AudioHardwarePlugIn_h__
#define __AudioHardwarePlugIn_h__

#include <AvailabilityMacros.h>
#include <CoreAudio/AudioHardware.h>
#include <CoreFoundation/CFPlugIn.h>
#include <CoreFoundation/CFPlugInCOM.h>
#include <CoreFoundation/CFRunLoop.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The type of a HAL plug-in (CFPlugIn type). */
#define kAudioHardwarePlugInTypeID \
	CFUUIDGetConstantUUIDWithBytes(NULL, 0xF8, 0xBB, 0x1C, 0x28, 0xBA, 0xE8, 0x11, 0xD6, 0x9C, 0x31, 0x00, 0x03, 0x93, 0x15, 0xCD, 0x46)

/* The first version of the interface: the functions to DeviceSetProperty. */
#define kAudioHardwarePlugInInterfaceID \
	CFUUIDGetConstantUUIDWithBytes(NULL, 0xFA, 0xFC, 0xAF, 0xC3, 0xBA, 0xE8, 0x11, 0xD6, 0xB4, 0xA8, 0x00, 0x03, 0x93, 0x15, 0xCD, 0x46)

/* The second version of the interface: also the stream functions, DeviceStartAtTime and DeviceGetNearestStartTime. */
#define kAudioHardwarePlugInInterface2ID \
	CFUUIDGetConstantUUIDWithBytes(NULL, 0x5D, 0x80, 0xCB, 0x6C, 0x48, 0x4F, 0x11, 0xD7, 0x85, 0x71, 0x00, 0x0A, 0x95, 0x77, 0x12, 0x82)

typedef struct AudioHardwarePlugInInterface AudioHardwarePlugInInterface;

/* A reference to a HAL plug-in: a pointer to the pointer to its function table. */
typedef AudioHardwarePlugInInterface **AudioHardwarePlugInRef;

/* The function table of a HAL plug-in. The first four members are those of IUnknown. */
struct AudioHardwarePlugInInterface {
	void *_reserved;
	HRESULT (*QueryInterface)(void *inSelf, REFIID inUUID, LPVOID *outInterface);
	ULONG (*AddRef)(void *inSelf);
	ULONG (*Release)(void *inSelf);
	OSStatus (*Initialize)(AudioHardwarePlugInRef inSelf);
	OSStatus (*Teardown)(AudioHardwarePlugInRef inSelf);
	OSStatus (*DeviceAddIOProc)(AudioHardwarePlugInRef inSelf, AudioDeviceID inDevice, AudioDeviceIOProc inProc, void *inClientData);
	OSStatus (*DeviceRemoveIOProc)(AudioHardwarePlugInRef inSelf, AudioDeviceID inDevice, AudioDeviceIOProc inProc);
	OSStatus (*DeviceStart)(AudioHardwarePlugInRef inSelf, AudioDeviceID inDevice, AudioDeviceIOProc inProc);
	OSStatus (*DeviceStop)(AudioHardwarePlugInRef inSelf, AudioDeviceID inDevice, AudioDeviceIOProc inProc);
	OSStatus (*DeviceRead)(AudioHardwarePlugInRef inSelf, AudioDeviceID inDevice, const AudioTimeStamp *inStartTime, AudioBufferList *outData);
	OSStatus (*DeviceGetCurrentTime)(AudioHardwarePlugInRef inSelf, AudioDeviceID inDevice, AudioTimeStamp *outTime);
	OSStatus (*DeviceTranslateTime)(AudioHardwarePlugInRef inSelf, AudioDeviceID inDevice, const AudioTimeStamp *inTime, AudioTimeStamp *outTime);
	OSStatus (*DeviceGetPropertyInfo)(AudioHardwarePlugInRef inSelf, AudioDeviceID inDevice, UInt32 inChannel, Boolean isInput, AudioDevicePropertyID inPropertyID, UInt32 *outSize, Boolean *outWritable);
	OSStatus (*DeviceGetProperty)(AudioHardwarePlugInRef inSelf, AudioDeviceID inDevice, UInt32 inChannel, Boolean isInput, AudioDevicePropertyID inPropertyID, UInt32 *ioPropertyDataSize, void *outPropertyData);
	OSStatus (*DeviceSetProperty)(AudioHardwarePlugInRef inSelf, AudioDeviceID inDevice, const AudioTimeStamp *inWhen, UInt32 inChannel, Boolean isInput, AudioDevicePropertyID inPropertyID, UInt32 inPropertyDataSize, const void *inPropertyData);
	OSStatus (*StreamGetPropertyInfo)(AudioHardwarePlugInRef inSelf, AudioStreamID inStream, UInt32 inChannel, AudioDevicePropertyID inPropertyID, UInt32 *outSize, Boolean *outWritable);
	OSStatus (*StreamGetProperty)(AudioHardwarePlugInRef inSelf, AudioStreamID inStream, UInt32 inChannel, AudioDevicePropertyID inPropertyID, UInt32 *ioPropertyDataSize, void *outPropertyData);
	OSStatus (*StreamSetProperty)(AudioHardwarePlugInRef inSelf, AudioStreamID inStream, const AudioTimeStamp *inWhen, UInt32 inChannel, AudioDevicePropertyID inPropertyID, UInt32 inPropertyDataSize, const void *inPropertyData);
	OSStatus (*DeviceStartAtTime)(AudioHardwarePlugInRef inSelf, AudioDeviceID inDevice, AudioDeviceIOProc inProc, AudioTimeStamp *ioRequestedStartTime, UInt32 inFlags);
	OSStatus (*DeviceGetNearestStartTime)(AudioHardwarePlugInRef inSelf, AudioDeviceID inDevice, AudioTimeStamp *ioRequestedStartTime, UInt32 inFlags);
};

/* Adds the run loop source of a plug-in to the run loop of the HAL. */
extern OSStatus AudioHardwareAddRunLoopSource(CFRunLoopSourceRef inRunLoopSource) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Removes the run loop source of a plug-in from the run loop of the HAL. */
extern OSStatus AudioHardwareRemoveRunLoopSource(CFRunLoopSourceRef inRunLoopSource) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Gets a new AudioDeviceID for a device of plug-in INOWNER. */
extern OSStatus AudioHardwareClaimAudioDeviceID(AudioHardwarePlugInRef inOwner, AudioDeviceID *outAudioDeviceID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Tells the HAL that plug-in INOWNER has new devices. */
extern OSStatus AudioHardwareDevicesCreated(AudioHardwarePlugInRef inOwner, UInt32 inNumberDevices, const AudioDeviceID *inAudioDeviceIDs) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Tells the HAL that devices of plug-in INOWNER are gone. */
extern OSStatus AudioHardwareDevicesDied(AudioHardwarePlugInRef inOwner, UInt32 inNumberDevices, const AudioDeviceID *inAudioDeviceIDs) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Tells the HAL that a property of a device changed. */
extern OSStatus AudioHardwareDevicePropertyChanged(AudioHardwarePlugInRef inOwner, AudioDeviceID inDeviceID, UInt32 inChannel, Boolean isInput, AudioDevicePropertyID inPropertyID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Gets a new AudioStreamID for a stream of device INOWNINGDEVICEID. */
extern OSStatus AudioHardwareClaimAudioStreamID(AudioHardwarePlugInRef inOwner, AudioDeviceID inOwningDeviceID, AudioStreamID *outAudioStreamID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Tells the HAL that a device has new streams. */
extern OSStatus AudioHardwareStreamsCreated(AudioHardwarePlugInRef inOwner, AudioDeviceID inOwningDeviceID, UInt32 inNumberStreams, const AudioStreamID *inAudioStreamIDs) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Tells the HAL that streams of a device are gone. */
extern OSStatus AudioHardwareStreamsDied(AudioHardwarePlugInRef inOwner, AudioDeviceID inOwningDeviceID, UInt32 inNumberStreams, const AudioStreamID *inAudioStreamIDs) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Tells the HAL that a property of a stream changed. */
extern OSStatus AudioHardwareStreamPropertyChanged(AudioHardwarePlugInRef inOwner, AudioDeviceID inOwningDeviceID, AudioStreamID inStreamID, UInt32 inChannel, AudioDevicePropertyID inPropertyID) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1040
/* Gets a new AudioObjectID for an object of class INCLASSID that object INOWNINGOBJECTID owns. */
extern OSStatus AudioObjectCreate(AudioHardwarePlugInRef inOwningPlugIn, AudioObjectID inOwningObjectID, AudioClassID inClassID, AudioObjectID *outAudioObjectID) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Tells the HAL that objects of object INOWNINGOBJECTID are new (published) or gone (dead). */
extern OSStatus AudioObjectsPublishedAndDied(AudioHardwarePlugInRef inOwningPlugIn, AudioObjectID inOwningObjectID, UInt32 inNumberPublishedAudioObjects, const AudioObjectID inPublishedAudioObjects[], UInt32 inNumberDeadAudioObjects, const AudioObjectID inDeadAudioObjects[]) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Tells the HAL that the properties at the INNUMBERADDRESSES addresses of object INOBJECTID changed. */
extern OSStatus AudioObjectPropertiesChanged(AudioHardwarePlugInRef inOwningPlugIn, AudioObjectID inObjectID, UInt32 inNumberAddresses, const AudioObjectPropertyAddress inAddresses[]) AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif /* __AudioHardwarePlugIn_h__ */
