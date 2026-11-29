/*
 * AudioServices.h: the System Sound Services and the Audio Hardware
 * Services.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Toolbox documentation.
 */
#ifndef __AudioServices_h__
#define __AudioServices_h__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <CoreAudio/AudioHardware.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The error codes of the audio services. */
enum {
	kAudioServicesNoError = 0,
	kAudioServicesUnsupportedPropertyError = 'pty?',
	kAudioServicesBadPropertySizeError = '!siz',
	kAudioServicesBadSpecifierSizeError = '!spc',
	kAudioServicesSystemSoundUnspecifiedError = -1500,
	kAudioServicesSystemSoundClientTimedOutError = -1501
};

/* A system sound. */
typedef UInt32 SystemSoundID;
typedef UInt32 AudioServicesPropertyID;

/* The special system sounds. */
enum {
	kSystemSoundID_UserPreferredAlert = 0x00001000,
	kSystemSoundID_FlashScreen = 0x00000FFE,
	kUserPreferredAlert = kSystemSoundID_UserPreferredAlert
};

/* The properties of a system sound. */
enum {
	kAudioServicesPropertyIsUISound = 'isui',
	kAudioServicesPropertyCompletePlaybackIfAppDies = 'ifdi'
};

/* The properties of the Audio Hardware Services. */
enum {
	kAudioHardwareServiceProperty_ServiceRestarted = 'srst',
	kAudioHardwareServiceDeviceProperty_VirtualMasterVolume = 'vmvc',
	kAudioHardwareServiceDeviceProperty_VirtualMasterBalance = 'vmbc'
};

typedef void (*AudioServicesSystemSoundCompletionProc)(SystemSoundID ssID, void *clientData);

extern OSStatus AudioServicesCreateSystemSoundID(CFURLRef inFileURL, SystemSoundID *outSystemSoundID) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioServicesDisposeSystemSoundID(SystemSoundID inSystemSoundID) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern void AudioServicesPlayAlertSound(SystemSoundID inSystemSoundID) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern void AudioServicesPlaySystemSound(SystemSoundID inSystemSoundID) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioServicesAddSystemSoundCompletion(SystemSoundID inSystemSoundID, CFRunLoopRef inRunLoop, CFStringRef inRunLoopMode, AudioServicesSystemSoundCompletionProc inCompletionRoutine, void *inClientData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern void AudioServicesRemoveSystemSoundCompletion(SystemSoundID inSystemSoundID) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioServicesGetPropertyInfo(AudioServicesPropertyID inPropertyID, UInt32 inSpecifierSize, const void *inSpecifier, UInt32 *outPropertyDataSize, Boolean *outWritable) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioServicesGetProperty(AudioServicesPropertyID inPropertyID, UInt32 inSpecifierSize, const void *inSpecifier, UInt32 *ioPropertyDataSize, void *outPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioServicesSetProperty(AudioServicesPropertyID inPropertyID, UInt32 inSpecifierSize, const void *inSpecifier, UInt32 inPropertyDataSize, const void *inPropertyData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

extern Boolean AudioHardwareServiceHasProperty(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioHardwareServiceIsPropertySettable(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, Boolean *outIsSettable) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioHardwareServiceGetPropertyDataSize(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, UInt32 inQualifierDataSize, const void *inQualifierData, UInt32 *outDataSize) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioHardwareServiceGetPropertyData(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, UInt32 inQualifierDataSize, const void *inQualifierData, UInt32 *ioDataSize, void *outData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioHardwareServiceSetPropertyData(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, UInt32 inQualifierDataSize, const void *inQualifierData, UInt32 inDataSize, const void *inData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioHardwareServiceAddPropertyListener(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, AudioObjectPropertyListenerProc inListener, void *inClientData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern OSStatus AudioHardwareServiceRemovePropertyListener(AudioObjectID inObjectID, const AudioObjectPropertyAddress *inAddress, AudioObjectPropertyListenerProc inListener, void *inClientData) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
