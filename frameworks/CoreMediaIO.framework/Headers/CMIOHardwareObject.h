/*
 * CMIOHardwareObject.h: the objects of the Core Media I/O hardware
 * abstraction layer and their properties.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media I/O documentation.
 */
#ifndef CMIOHARDWAREOBJECT_H
#define CMIOHARDWAREOBJECT_H

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#if defined(__cplusplus)
extern "C" {
#endif

#pragma pack(push, 4)

/* The basic types of objects and properties. */
typedef UInt32 CMIOClassID;
typedef UInt32 CMIOObjectID;
typedef UInt32 CMIOObjectPropertySelector;
typedef UInt32 CMIOObjectPropertyScope;
typedef UInt32 CMIOObjectPropertyElement;

/* The address of a property: its selector, scope and element. */
struct CMIOObjectPropertyAddress {
	CMIOObjectPropertySelector mSelector;
	CMIOObjectPropertyScope mScope;
	CMIOObjectPropertyElement mElement;
};
typedef struct CMIOObjectPropertyAddress CMIOObjectPropertyAddress;

/* The function that the system calls when properties of an object change. */
typedef OSStatus (*CMIOObjectPropertyListenerProc)(CMIOObjectID objectID, UInt32 numberAddresses,
                                                   const CMIOObjectPropertyAddress addresses[],
                                                   void *clientData);

/* The basic constants of objects and properties. */
enum {
	kCMIOObjectPropertySelectorWildcard = '****'
};

enum {
	kCMIOObjectPropertyScopeWildcard = '****'
};

enum {
	kCMIOObjectPropertyElementWildcard = 0xFFFFFFFF
};

enum {
	kCMIOObjectClassIDWildcard = '****'
};

enum {
	kCMIOObjectPropertyScopeGlobal = 'glob',
	kCMIOObjectPropertyElementMaster = 0
};

/* The class of all objects. */
enum {
	kCMIOObjectClassID = 'aobj'
};

/* The ID of no object. */
enum {
	kCMIOObjectUnknown = 0
};

/* The properties of all objects. */
enum {
	kCMIOObjectPropertyClass = 'clas',
	kCMIOObjectPropertyOwner = 'stdv',
	kCMIOObjectPropertyCreator = 'oplg',
	kCMIOObjectPropertyName = 'lnam',
	kCMIOObjectPropertyManufacturer = 'lmak',
	kCMIOObjectPropertyElementName = 'lchn',
	kCMIOObjectPropertyElementCategoryName = 'lccn',
	kCMIOObjectPropertyElementNumberName = 'lcnn',
	kCMIOObjectPropertyOwnedObjects = 'ownd',
	kCMIOObjectPropertyListenerAdded = 'lisa',
	kCMIOObjectPropertyListenerRemoved = 'lisr'
};

/* Write a description of an object to the standard output. */
extern void CMIOObjectShow(CMIOObjectID objectID) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return true when an object has a property. */
extern Boolean CMIOObjectHasProperty(CMIOObjectID objectID, const CMIOObjectPropertyAddress *address)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Tell whether a client can change the value of a property. */
extern OSStatus CMIOObjectIsPropertySettable(CMIOObjectID objectID, const CMIOObjectPropertyAddress *address,
                                             Boolean *isSettable) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the size in bytes of the value of a property. */
extern OSStatus CMIOObjectGetPropertyDataSize(CMIOObjectID objectID, const CMIOObjectPropertyAddress *address,
                                              UInt32 qualifierDataSize, const void *qualifierData,
                                              UInt32 *dataSize) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Copy the value of a property into a buffer. */
extern OSStatus CMIOObjectGetPropertyData(CMIOObjectID objectID, const CMIOObjectPropertyAddress *address,
                                          UInt32 qualifierDataSize, const void *qualifierData, UInt32 dataSize,
                                          UInt32 *dataUsed, void *data) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Change the value of a property. */
extern OSStatus CMIOObjectSetPropertyData(CMIOObjectID objectID, const CMIOObjectPropertyAddress *address,
                                          UInt32 qualifierDataSize, const void *qualifierData, UInt32 dataSize,
                                          const void *data) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Add a function that the system calls when a property changes. */
extern OSStatus CMIOObjectAddPropertyListener(CMIOObjectID objectID, const CMIOObjectPropertyAddress *address,
                                              CMIOObjectPropertyListenerProc listener, void *clientData)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Remove a function that CMIOObjectAddPropertyListener added. */
extern OSStatus CMIOObjectRemovePropertyListener(CMIOObjectID objectID, const CMIOObjectPropertyAddress *address,
                                                 CMIOObjectPropertyListenerProc listener, void *clientData)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

#pragma pack(pop)

#if defined(__cplusplus)
}
#endif

#endif /* CMIOHARDWAREOBJECT_H */
