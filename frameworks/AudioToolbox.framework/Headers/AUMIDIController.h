/*
 * AUMIDIController.h: send MIDI from CoreMIDI sources to audio units.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Audio Toolbox documentation.
 */
#ifndef __AUMIDIController_h__
#define __AUMIDIController_h__

#include <AvailabilityMacros.h>
#include <AudioUnit/AudioUnit.h>
#include <CoreMIDI/CoreMIDI.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A MIDI controller. */
typedef struct OpaqueAUMIDIController *AUMIDIControllerRef;

extern OSStatus AUMIDIControllerCreate(CFStringRef inVirtualDestinationName, AUMIDIControllerRef *outController) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AUMIDIControllerDispose(AUMIDIControllerRef inController) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AUMIDIControllerMapChannelToAU(AUMIDIControllerRef inController, SInt32 inSourceMIDIChannel, AudioUnit inAudioUnit, SInt32 inDestMIDIChannel, Boolean inCreateDefaultControlMappings) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AUMIDIControllerMapEventToParameter(AUMIDIControllerRef inController, UInt8 inMIDIStatusByte, UInt16 inMIDIControl, const AudioUnitParameter *inParameter) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AUMIDIControllerUnmapAudioUnit(AUMIDIControllerRef inController, AudioUnit inAudioUnit) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
extern OSStatus AUMIDIControllerExportXMLNames(AUMIDIControllerRef inController, CFURLRef *outXMLFileURL) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AUMIDIControllerConnectSource(AUMIDIControllerRef inController, MIDIEndpointRef inSource) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus AUMIDIControllerDisconnectSource(AUMIDIControllerRef inController, MIDIEndpointRef inSource) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
/* Sends the MIDI packets of INMIDIPACKETLIST to the audio units of the controller, as if they came from a source. */
extern OSStatus AUMIDIControllerHandleMIDI(AUMIDIControllerRef inController, const MIDIPacketList *inMIDIPacketList) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
