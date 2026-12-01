/*
 * CMIOHardware.h: the Core Media I/O hardware abstraction layer. It
 * gives clients access to video devices, their streams and controls.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media I/O documentation.
 */
#ifndef CMIOHARDWARE_H
#define CMIOHARDWARE_H

#include <CoreMediaIO/CMIOHardwareObject.h>
#include <CoreMediaIO/CMIOHardwareSystem.h>
#include <CoreMediaIO/CMIOHardwarePlugIn.h>
#include <CoreMediaIO/CMIOHardwareDevice.h>
#include <CoreMediaIO/CMIOHardwareStream.h>
#include <CoreMediaIO/CMIOHardwareControl.h>

#if defined(__cplusplus)
extern "C" {
#endif

/* The error codes of the hardware functions. */
enum {
	kCMIOHardwareNoError = 0,
	kCMIOHardwareNotStoppedError = 'run ',
	kCMIOHardwareNotRunningError = 'stop',
	kCMIOHardwareUnspecifiedError = 'what',
	kCMIOHardwareUnknownPropertyError = 'who?',
	kCMIOHardwareBadPropertySizeError = '!siz',
	kCMIOHardwareIllegalOperationError = 'nope',
	kCMIOHardwareBadObjectError = '!obj',
	kCMIOHardwareBadDeviceError = '!dev',
	kCMIOHardwareBadStreamError = '!str',
	kCMIOHardwareUnsupportedOperationError = 'unop',
	kCMIOHardwareSuspendedBySystemError = 'deny',
	kCMIODeviceUnsupportedFormatError = '!dat',
	kCMIODevicePermissionsError = '!hog'
};

/* The class of plug-in objects. */
enum {
	kCMIOPlugInClassID = 'aplg'
};

/* The properties of plug-in objects. */
enum {
	kCMIOPlugInPropertyBundleID = 'piid'
};

#if defined(__cplusplus)
}
#endif

#endif /* CMIOHARDWARE_H */
