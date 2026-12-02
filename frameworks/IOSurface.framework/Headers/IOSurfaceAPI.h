/*
 * IOSurfaceAPI.h: the IOSurface interface. An IOSurface is a frame
 * buffer object that processes and the GPU can share.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the public IOSurface documentation.
 */
#ifndef _IOSURFACEAPI_H
#define _IOSURFACEAPI_H

#include <IOSurface/IOSurfaceBase.h>
#include <IOKit/IOKitLib.h>
#include <CoreFoundation/CoreFoundation.h>
#include <mach/mach_types.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#include <xpc/xpc.h>
#endif

__BEGIN_DECLS

/* The opaque reference to an IOSurface (a Core Foundation type). */
typedef struct __IOSurface *IOSurfaceRef;

/* The global identifier of an IOSurface. */
typedef uint32_t IOSurfaceID;

/* The options of IOSurfaceLock and IOSurfaceUnlock. */
enum {
	kIOSurfaceLockReadOnly = 0x00000001,
	kIOSurfaceLockAvoidSync = 0x00000002
};

/* The keys of the properties dictionary of IOSurfaceCreate. */
extern const CFStringRef kIOSurfaceAllocSize __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfaceWidth __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfaceHeight __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfaceBytesPerRow __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfaceBytesPerElement __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfaceElementWidth __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfaceElementHeight __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfaceOffset __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfacePlaneInfo __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfacePlaneWidth __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfacePlaneHeight __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfacePlaneBytesPerRow __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfacePlaneOffset __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfacePlaneSize __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfacePlaneBase __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfacePlaneBytesPerElement __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfacePlaneElementWidth __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfacePlaneElementHeight __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfaceCacheMode __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfaceIsGlobal __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);
extern const CFStringRef kIOSurfacePixelFormat __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the Core Foundation type identifier of IOSurfaceRef. */
CFTypeID IOSurfaceGetTypeID(void) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Make an IOSurface with the properties of PROPERTIES. */
IOSurfaceRef IOSurfaceCreate(CFDictionaryRef properties) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Find the global IOSurface CSID and retain it. */
IOSurfaceRef IOSurfaceLookup(IOSurfaceID csid) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the global identifier of BUFFER. */
IOSurfaceID IOSurfaceGetID(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Lock BUFFER for access by the processor. SEED receives the modification count. */
IOReturn IOSurfaceLock(IOSurfaceRef buffer, uint32_t options, uint32_t *seed) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Unlock BUFFER after access by the processor. */
IOReturn IOSurfaceUnlock(IOSurfaceRef buffer, uint32_t options, uint32_t *seed) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the size of the memory of BUFFER, in bytes. */
size_t IOSurfaceGetAllocSize(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the width of BUFFER, in pixels. */
size_t IOSurfaceGetWidth(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the height of BUFFER, in pixels. */
size_t IOSurfaceGetHeight(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the size of one element of BUFFER, in bytes. */
size_t IOSurfaceGetBytesPerElement(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the size of one row of BUFFER, in bytes. */
size_t IOSurfaceGetBytesPerRow(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the address of the memory of BUFFER. Lock the buffer before you use it. */
void *IOSurfaceGetBaseAddress(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the width of one element of BUFFER, in pixels. */
size_t IOSurfaceGetElementWidth(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the height of one element of BUFFER, in pixels. */
size_t IOSurfaceGetElementHeight(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the pixel format of BUFFER (a four-character code). */
OSType IOSurfaceGetPixelFormat(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the modification count of BUFFER. */
uint32_t IOSurfaceGetSeed(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the number of planes of BUFFER (0 for a buffer without planes). */
size_t IOSurfaceGetPlaneCount(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the width of the plane PLANEINDEX of BUFFER, in pixels. */
size_t IOSurfaceGetWidthOfPlane(IOSurfaceRef buffer, size_t planeIndex) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the height of the plane PLANEINDEX of BUFFER, in pixels. */
size_t IOSurfaceGetHeightOfPlane(IOSurfaceRef buffer, size_t planeIndex) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the size of one element of the plane PLANEINDEX of BUFFER, in bytes. */
size_t IOSurfaceGetBytesPerElementOfPlane(IOSurfaceRef buffer, size_t planeIndex) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the size of one row of the plane PLANEINDEX of BUFFER, in bytes. */
size_t IOSurfaceGetBytesPerRowOfPlane(IOSurfaceRef buffer, size_t planeIndex) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the address of the plane PLANEINDEX of BUFFER. */
void *IOSurfaceGetBaseAddressOfPlane(IOSurfaceRef buffer, size_t planeIndex) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the width of one element of the plane PLANEINDEX of BUFFER, in pixels. */
size_t IOSurfaceGetElementWidthOfPlane(IOSurfaceRef buffer, size_t planeIndex) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the height of one element of the plane PLANEINDEX of BUFFER, in pixels. */
size_t IOSurfaceGetElementHeightOfPlane(IOSurfaceRef buffer, size_t planeIndex) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Attach the value VALUE to BUFFER with the key KEY. */
void IOSurfaceSetValue(IOSurfaceRef buffer, CFStringRef key, CFTypeRef value) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return a copy of the value of BUFFER for the key KEY. The caller releases it. */
CFTypeRef IOSurfaceCopyValue(IOSurfaceRef buffer, CFStringRef key) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Remove the value of BUFFER for the key KEY. */
void IOSurfaceRemoveValue(IOSurfaceRef buffer, CFStringRef key) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Make a Mach port that refers to BUFFER, to send it to another process. */
mach_port_t IOSurfaceCreateMachPort(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the IOSurface that the Mach port PORT refers to, retained. */
IOSurfaceRef IOSurfaceLookupFromMachPort(mach_port_t port) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the largest value that the hardware accepts for the size property PROPERTY. */
size_t IOSurfaceGetPropertyMaximum(CFStringRef property) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return the alignment that the hardware needs for the size property PROPERTY. */
size_t IOSurfaceGetPropertyAlignment(CFStringRef property) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

/* Return VALUE rounded up to the alignment of the size property PROPERTY. */
size_t IOSurfaceAlignProperty(CFStringRef property, size_t value) __OSX_AVAILABLE_STARTING(__MAC_10_6, __IPHONE_NA);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* Add one to the use count of BUFFER. The use count tells that the buffer is in use. */
void IOSurfaceIncrementUseCount(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Subtract one from the use count of BUFFER. */
void IOSurfaceDecrementUseCount(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Return the use count of BUFFER. */
int32_t IOSurfaceGetUseCount(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Return true when a process uses BUFFER. */
Boolean IOSurfaceIsInUse(IOSurfaceRef buffer) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Make an XPC object that refers to BUFFER, to send it to another process. */
xpc_object_t IOSurfaceCreateXPCObject(IOSurfaceRef aSurface) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

/* Return the IOSurface that the XPC object XOBJ refers to, retained. */
IOSurfaceRef IOSurfaceLookupFromXPCObject(xpc_object_t xobj) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_NA);

#endif

__END_DECLS

#endif
