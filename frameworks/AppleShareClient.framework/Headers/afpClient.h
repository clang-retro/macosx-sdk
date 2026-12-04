/*
 * afpClient.h: find the shared volumes of an AppleShare (AFP) file server
 * and mount them (Mac OS X 10.0 to 10.5).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AppleShare Client documentation.
 *
 * A program makes a shared volumes enumerator for a server, gets the
 * names of the shared volumes from it and mounts a volume. Then it
 * deletes the enumerator. For Mac OS X 10.6 and later, this header
 * declares nothing.
 */
#ifndef __AFPCLIENT__
#define __AFPCLIENT__

#include <AvailabilityMacros.h>
#include <CoreServices/CoreServices.h>
#include <Carbon/Carbon.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060

#ifdef __cplusplus
extern "C" {
#endif

/* A shared volumes enumerator. */
typedef UInt32 AFPSharedVolumesEnumeratorRef;

/* The code of an event that the notify procedure gets. */
typedef UInt32 ATEventCode;

/* A port of the network. */
typedef UInt32 ATPortRef;

/* An index that starts at 1. */
typedef UInt32 OneBasedIndex;

/* The error codes. */
enum {
	kNavigationAPIErrorBase = 1,
	kATEnumeratorBadIndexErr = 1,
	kATEnumeratorBadReferenceErr = 2,
	kATEnumeratorBadZoneErr = 3,
	kATEnumeratorBadPortErr = 4,
	kATAppleShareNotAvailableErr = 5,
	kATServerNotFoundErr = 6,
	kLastErrorCodeIndex = 7,
	kLastAndMeaningLessItemInEnum = 8
};

struct sockaddr;

/* The network address of a server. */
typedef struct sockaddr *AddressPtr;

/* The event code that tells that the list of shared volumes is complete. */
enum {
	AT_SHAREDVOLUMES_COMPLETE = 'vols'
};

/* Returns the version of the AppleShare client library. */
extern UInt32 AFPLibraryVersion(void);

/* An event procedure: the library calls it with events while it waits. */
typedef void (*AShareEventProcPtr)(EventRecord *theEvent, void *contextPtr);

/* A notify procedure: the library calls it when an operation is complete. */
typedef void (*ATNotifyProcPtr)(void *contextPtr, ATEventCode code, OSStatus result, void *cookie);

/* A filter procedure: return true to keep the volume NAME. */
typedef Boolean (*ATFilterProcPtr)(StringPtr name, void *data);

/* A network event procedure. */
typedef void (*ATNetworkEventNotifierProcPtr)(UInt32 eventCode, void *cookie);

/* On Mac OS X, a UPP is the procedure pointer. */
typedef AShareEventProcPtr AShareEventUPP;
typedef ATNotifyProcPtr ATNotifyUPP;
typedef ATFilterProcPtr ATFilterUPP;
typedef ATNetworkEventNotifierProcPtr ATNetworkEventNotifierUPP;

/* Connects to server SERVERNAME and makes an enumerator of its shared volumes in *REF. */
extern OSStatus AFPCreateSharedVolumesEnumerator(StringPtr serverName, StringPtr serverZone, StringPtr uamName, StringPtr userName, StringPtr password, AShareEventUPP callback, void *evtContext, ATFilterUPP filter, void *filterParam, ATNotifyUPP notifier, void *contextPtr, AFPSharedVolumesEnumeratorRef *ref);

/* Connects to the server at SERVERADDRESS and makes an enumerator of its shared volumes in *REF. */
extern OSStatus AFPCreateSVEFromAddress(AddressPtr serverAddress, StringPtr uamName, StringPtr userName, StringPtr password, AFPSharedVolumesEnumeratorRef *ref);

/* Gets the number of shared volumes, and whether the enumerator found all of them. */
extern OSStatus AFPGetSharedVolumesCount(AFPSharedVolumesEnumeratorRef ref, Boolean *allFound, UInt32 *count);

/* Gets the name of the shared volume at INDEX (from 1). */
extern OSStatus AFPGetIndexedSharedVolume(AFPSharedVolumesEnumeratorRef ref, OneBasedIndex index, StringPtr volumeName);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020
/* Sorts the shared volumes of the enumerator by name. */
extern OSStatus AFPSortSharedVolumes(AFPSharedVolumesEnumeratorRef ref) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#endif

/* Mounts the shared volume VOLUMENAME. */
extern OSStatus AFPMountSharedVolume(AFPSharedVolumesEnumeratorRef ref, Str255 volumeName, short *volumeRefNum, Boolean *isMounted);

/* Mounts the shared volume INVOLUMENAME on the mount point INMOUNTPOINT and gets the path in OUTMOUNTPATH. */
extern OSStatus AFPMountSharedVolumeOnMP(AFPSharedVolumesEnumeratorRef ref, StringPtr inVolumeName, const UInt8 *inVolPassword, const char *inMountPoint, UInt32 inMountFlags, UInt32 inAltFlags, Boolean inMakeUnique, UInt32 inMaxPath, char *outMountPath);

/* Deletes the enumerator *REF and closes the connection to the server. */
extern OSStatus AFPDeleteSharedVolumesEnumerator(AFPSharedVolumesEnumeratorRef *ref);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1020
/* Gets the user name and password of the connection, and whether the user is a guest. */
extern OSStatus AFPGetLoginInformation(AFPSharedVolumesEnumeratorRef ref, Boolean *isGuest, Str255 userName, Str255 password) AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED < 1060 */

#endif /* __AFPCLIENT__ */
