/*
 * MIDIDriver.h: the interface of CoreMIDI drivers. A driver is a
 * CFPlugIn that the MIDI server loads; it finds MIDI devices and moves
 * MIDI data between them and the server. Mac OS X 10.6 moved this header
 * from CoreMIDIServer to CoreMIDI; <CoreMIDIServer/MIDIDriver.h>
 * includes it.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core MIDI documentation.
 */
#ifndef __MIDIDriver_h__
#define __MIDIDriver_h__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <CoreFoundation/CFPlugInCOM.h>
#include <CoreMIDI/CoreMIDI.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct MIDIDriverInterface MIDIDriverInterface;
/* A driver: a pointer to a pointer to its function table. */
typedef MIDIDriverInterface **MIDIDriverRef;
/* A list of devices that a driver found. */
typedef MIDIObjectRef MIDIDeviceListRef;

/* The function table of a driver (a COM interface). */
struct MIDIDriverInterface {
	IUNKNOWN_C_GUTS;
	OSStatus (*FindDevices)(MIDIDriverRef self, MIDIDeviceListRef devList);
	OSStatus (*Start)(MIDIDriverRef self, MIDIDeviceListRef devList);
	OSStatus (*Stop)(MIDIDriverRef self);
	OSStatus (*Configure)(MIDIDriverRef self, MIDIDeviceRef device);
	OSStatus (*Send)(MIDIDriverRef self, const MIDIPacketList *pktlist, void *destRefCon1, void *destRefCon2);
	OSStatus (*EnableSource)(MIDIDriverRef self, MIDIEndpointRef src, Boolean enabled);
	OSStatus (*Flush)(MIDIDriverRef self, MIDIEndpointRef dest, void *destRefCon1, void *destRefCon2);
	OSStatus (*Monitor)(MIDIDriverRef self, MIDIEndpointRef dest, const MIDIPacketList *pktlist);
};

/* A driver property: 1 if the driver uses serial ports. */
extern const CFStringRef kMIDIDriverPropertyUsesSerial AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;

/* Devices. */
extern OSStatus MIDIDeviceCreate(MIDIDriverRef owner, CFStringRef name, CFStringRef manufacturer, CFStringRef model, MIDIDeviceRef *outDevice);
extern OSStatus MIDIDeviceDispose(MIDIDeviceRef device) AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* Device lists. */
extern ItemCount MIDIDeviceListGetNumberOfDevices(MIDIDeviceListRef devList);
extern MIDIDeviceRef MIDIDeviceListGetDevice(MIDIDeviceListRef devList, ItemCount index0);
extern OSStatus MIDIDeviceListAddDevice(MIDIDeviceListRef devList, MIDIDeviceRef dev);
extern OSStatus MIDIDeviceListDispose(MIDIDeviceListRef devList) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

/* The two values that a driver keeps with an endpoint. */
extern OSStatus MIDIEndpointSetRefCons(MIDIEndpointRef endpt, void *ref1, void *ref2);
extern OSStatus MIDIEndpointGetRefCons(MIDIEndpointRef endpt, void **ref1, void **ref2);

/* The run loop of the I/O thread of the server. */
extern CFRunLoopRef MIDIGetDriverIORunLoop(void);

/* The devices of a driver, and the monitoring of all output. */
extern MIDIDeviceListRef MIDIGetDriverDeviceList(MIDIDriverRef driver) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;
extern OSStatus MIDIDriverEnableMonitoring(MIDIDriverRef driver, Boolean enabled) AVAILABLE_MAC_OS_X_VERSION_10_1_AND_LATER;

#ifdef __cplusplus
}
#endif

#endif /* __MIDIDriver_h__ */
