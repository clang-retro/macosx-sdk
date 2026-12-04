/*
 * NetFSPlugin.h: the helper functions of a network file system plug-in
 * (a CFPlugIn) of the NetFS framework (Mac OS X 10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CFPlugIn and NetFS documentation.
 */
#ifndef _NETFSPLUGIN_H_
#define _NETFSPLUGIN_H_

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <CoreFoundation/CFPlugInCOM.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The instance of a plug-in interface: the function table, the factory and the reference count. */
typedef struct {
	void *_interface;
	CFUUIDRef _factoryID;
	UInt32 _refCount;
} NetFSInterface;

/* Make an instance with the function table INTERFACEFTBL for the factory FACTORYID. */
NetFSInterface *NetFS_CreateInterface(CFUUIDRef factoryID, void *interfaceFTbl);

/* The QueryInterface function of the COM interface of an instance. */
HRESULT NetFSQueryInterface(void *, REFIID iid, LPVOID *ppv);

/* Add 1 to the reference count of an instance. Return the new count. */
ULONG NetFSInterface_AddRef(void *);

/* Subtract 1 from the reference count of an instance, and release it at 0. Return the new count. */
ULONG NetFSInterface_Release(void *);
#endif

#ifdef __cplusplus
}
#endif

#endif /* _NETFSPLUGIN_H_ */
