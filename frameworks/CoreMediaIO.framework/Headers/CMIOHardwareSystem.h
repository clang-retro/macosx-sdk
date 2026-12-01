/*
 * CMIOHardwareSystem.h: the system object of the Core Media I/O
 * hardware abstraction layer.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media I/O documentation.
 */
#ifndef CMIOHARDWARESYSTEM_H
#define CMIOHARDWARESYSTEM_H

#include <CoreMediaIO/CMIOHardwareObject.h>

#if defined(__cplusplus)
extern "C" {
#endif

/* The type of the selectors of system properties. */
typedef CMIOObjectPropertySelector CMIOHardwarePropertyID;

/* The class and the ID of the system object. */
enum {
	kCMIOSystemObjectClassID = 'asys',
	kCMIOObjectSystemObject = 1
};

/* The properties of the system object. */
enum {
	kCMIOHardwarePropertyProcessIsMaster = 'mast',
	kCMIOHardwarePropertyIsInitingOrExiting = 'inot',
	kCMIOHardwarePropertyDevices = 'dev#',
	kCMIOHardwarePropertyDefaultInputDevice = 'dIn ',
	kCMIOHardwarePropertyDefaultOutputDevice = 'dOut',
	kCMIOHardwarePropertyDeviceForUID = 'duid',
	kCMIOHardwarePropertySleepingIsAllowed = 'slep',
	kCMIOHardwarePropertyUnloadingIsAllowed = 'unld',
	kCMIOHardwarePropertyPlugInForBundleID = 'pibi',
	kCMIOHardwarePropertyUserSessionIsActiveOrHeadless = 'user',
	kCMIOHardwarePropertySuspendedBySystem = 'sbys'
};

#if defined(__cplusplus)
}
#endif

#endif /* CMIOHARDWARESYSTEM_H */
