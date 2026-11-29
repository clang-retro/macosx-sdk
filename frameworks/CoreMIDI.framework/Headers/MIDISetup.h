/*
 * MIDISetup.h: the MIDI setup (the devices that the system knows) of
 * CoreMIDI.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CoreMIDI documentation.
 */
#ifndef __MIDISetup_h__
#define __MIDISetup_h__

#include <CoreMIDI/MIDIServices.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A MIDI setup. */
typedef struct OpaqueMIDISetup *MIDISetupRef;

extern OSStatus MIDISetupCreate(MIDISetupRef *outSetup);
extern OSStatus MIDISetupDispose(MIDISetupRef setup);
extern OSStatus MIDISetupInstall(MIDISetupRef setup);
extern OSStatus MIDISetupGetCurrent(MIDISetupRef *outSetup);
extern OSStatus MIDISetupToData(MIDISetupRef setup, CFDataRef *outData);
extern OSStatus MIDISetupFromData(CFDataRef data, MIDISetupRef *outSetup);
extern OSStatus MIDIDeviceAddEntity(MIDIDeviceRef device, CFStringRef name, Boolean embedded, ItemCount numSourceEndpoints, ItemCount numDestinationEndpoints, MIDIEntityRef *newEntity);
extern OSStatus MIDIDeviceRemoveEntity(MIDIDeviceRef device, MIDIEntityRef entity) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus MIDIEntityAddOrRemoveEndpoints(MIDIEntityRef entity, ItemCount numSourceEndpoints, ItemCount numDestinationEndpoints) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
extern OSStatus MIDISetupAddDevice(MIDIDeviceRef device) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus MIDISetupRemoveDevice(MIDIDeviceRef device) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus MIDISetupAddExternalDevice(MIDIDeviceRef device) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus MIDISetupRemoveExternalDevice(MIDIDeviceRef device) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus MIDIGetSerialPortOwner(CFStringRef portName, CFStringRef *outDriverName) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus MIDISetSerialPortOwner(CFStringRef portName, CFStringRef driverName) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus MIDIGetSerialPortDrivers(CFArrayRef *outDriverNames) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus MIDIExternalDeviceCreate(CFStringRef name, CFStringRef manufacturer, CFStringRef model, MIDIDeviceRef *outDevice) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif
