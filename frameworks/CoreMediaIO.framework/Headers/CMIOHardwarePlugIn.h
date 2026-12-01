/*
 * CMIOHardwarePlugIn.h: the interface of the plug-ins that give devices
 * to the Core Media I/O hardware abstraction layer.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media I/O documentation.
 */
#ifndef CMIOHARDWAREPLUGIN_H
#define CMIOHARDWAREPLUGIN_H

#include <CoreMediaIO/CMIOHardwareDevice.h>
#include <CoreMediaIO/CMIOHardwareStream.h>
#include <CoreFoundation/CFPlugInCOM.h>

#if defined(__cplusplus)
extern "C" {
#endif

#pragma pack(push, 4)

/* The CFPlugIn type of Core Media I/O plug-ins. */
#define kCMIOHardwarePlugInTypeID CFUUIDGetConstantUUIDWithBytes( NULL, 0x30, 0x01, 0x0C, 0x1C, 0x93, 0xBF, 0x11, 0xD8, 0x8B, 0x5B, 0x00, 0x0A, 0x95, 0xAF, 0x9C, 0x6A)

/* The CFPlugIn interface of Core Media I/O plug-ins. */
#define kCMIOHardwarePlugInInterfaceID CFUUIDGetConstantUUIDWithBytes( NULL, 0xB8, 0x9D, 0xFA, 0xBA, 0x93, 0xBF, 0x11, 0xD8, 0x8E, 0xA6, 0x00, 0x0A, 0x95, 0xAF, 0x9C, 0x6A)

/* A reference to a plug-in: a pointer to a pointer to its function table. */
typedef struct CMIOHardwarePlugInInterface CMIOHardwarePlugInInterface;
typedef CMIOHardwarePlugInInterface **CMIOHardwarePlugInRef;

/* The function table of a plug-in. The first fields are the IUnknown functions. */
struct CMIOHardwarePlugInInterface {
	IUNKNOWN_C_GUTS;

	OSStatus (*Initialize)(CMIOHardwarePlugInRef self);
	OSStatus (*InitializeWithObjectID)(CMIOHardwarePlugInRef self, CMIOObjectID objectID);
	OSStatus (*Teardown)(CMIOHardwarePlugInRef self);

	void (*ObjectShow)(CMIOHardwarePlugInRef self, CMIOObjectID objectID);
	Boolean (*ObjectHasProperty)(CMIOHardwarePlugInRef self, CMIOObjectID objectID,
	                             const CMIOObjectPropertyAddress *address);
	OSStatus (*ObjectIsPropertySettable)(CMIOHardwarePlugInRef self, CMIOObjectID objectID,
	                                     const CMIOObjectPropertyAddress *address, Boolean *isSettable);
	OSStatus (*ObjectGetPropertyDataSize)(CMIOHardwarePlugInRef self, CMIOObjectID objectID,
	                                      const CMIOObjectPropertyAddress *address, UInt32 qualifierDataSize,
	                                      const void *qualifierData, UInt32 *dataSize);
	OSStatus (*ObjectGetPropertyData)(CMIOHardwarePlugInRef self, CMIOObjectID objectID,
	                                  const CMIOObjectPropertyAddress *address, UInt32 qualifierDataSize,
	                                  const void *qualifierData, UInt32 dataSize, UInt32 *dataUsed, void *data);
	OSStatus (*ObjectSetPropertyData)(CMIOHardwarePlugInRef self, CMIOObjectID objectID,
	                                  const CMIOObjectPropertyAddress *address, UInt32 qualifierDataSize,
	                                  const void *qualifierData, UInt32 dataSize, const void *data);

	OSStatus (*DeviceSuspend)(CMIOHardwarePlugInRef self, CMIODeviceID device);
	OSStatus (*DeviceResume)(CMIOHardwarePlugInRef self, CMIODeviceID device);
	OSStatus (*DeviceStartStream)(CMIOHardwarePlugInRef self, CMIODeviceID device, CMIOStreamID stream);
	OSStatus (*DeviceStopStream)(CMIOHardwarePlugInRef self, CMIODeviceID device, CMIOStreamID stream);
	OSStatus (*DeviceProcessAVCCommand)(CMIOHardwarePlugInRef self, CMIODeviceID device,
	                                    CMIODeviceAVCCommand *ioAVCCommand);
	OSStatus (*DeviceProcessRS422Command)(CMIOHardwarePlugInRef self, CMIODeviceID device,
	                                      CMIODeviceRS422Command *ioRS422Command);

	OSStatus (*StreamCopyBufferQueue)(CMIOHardwarePlugInRef self, CMIOStreamID stream,
	                                  CMIODeviceStreamQueueAlteredProc queueAlteredProc, void *queueAlteredRefCon,
	                                  CMSimpleQueueRef *queue);
	OSStatus (*StreamDeckPlay)(CMIOHardwarePlugInRef self, CMIOStreamID stream);
	OSStatus (*StreamDeckStop)(CMIOHardwarePlugInRef self, CMIOStreamID stream);
	OSStatus (*StreamDeckJog)(CMIOHardwarePlugInRef self, CMIOStreamID stream, SInt32 speed);
	OSStatus (*StreamDeckCueTo)(CMIOHardwarePlugInRef self, CMIOStreamID stream, Float64 frameNumber,
	                            Boolean playOnCue);
};

/* Make a new object that a plug-in owns. */
extern OSStatus CMIOObjectCreate(CMIOHardwarePlugInRef owningPlugIn, CMIOObjectID owningObjectID,
                                 CMIOClassID classID, CMIOObjectID *objectID)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Tell the system which objects of a plug-in are new and which are gone. */
extern OSStatus CMIOObjectsPublishedAndDied(CMIOHardwarePlugInRef owningPlugIn, CMIOObjectID objectID,
                                            UInt32 numberPublishedCMIOObjects,
                                            const CMIOObjectID publishedCMIOObjects[],
                                            UInt32 numberDeadCMIOObjects, const CMIOObjectID deadCMIOObjects[])
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Tell the system that properties of an object of a plug-in changed. */
extern OSStatus CMIOObjectPropertiesChanged(CMIOHardwarePlugInRef owningPlugIn, CMIOObjectID objectID,
                                            UInt32 numberAddresses, const CMIOObjectPropertyAddress addresses[])
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

#pragma pack(pop)

#if defined(__cplusplus)
}
#endif

#endif /* CMIOHARDWAREPLUGIN_H */
