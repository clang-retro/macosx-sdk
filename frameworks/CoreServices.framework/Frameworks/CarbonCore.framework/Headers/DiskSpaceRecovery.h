/*
 * DiskSpaceRecovery.h: ask the system to make free space on a volume,
 * for example by removing purgeable files. Mac OS X 10.7 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Services documentation.
 */
#ifndef __DISKSPACERECOVERY__
#define __DISKSPACERECOVERY__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#if !defined(__has_include) || __has_include(<dispatch/dispatch.h>)
#include <dispatch/dispatch.h>
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* The options of CSDiskSpaceStartRecovery. */
enum {
	kCSDiskSpaceRecoveryOptionNoUI = (1 << 0)
};
typedef int CSDiskSpaceRecoveryOptions;

#if defined(__BLOCKS__) && defined(DISPATCH_API_VERSION)
/* The block that the system calls when the recovery ends. SUCCEEDED
   tells if the volume has the space now, BYTESFREE is the free space
   and ERROR is the error, or NULL. */
typedef void (^CSDiskSpaceRecoveryCallback)(Boolean succeeded, UInt64 bytesFree, CFErrorRef error);

/* Start to make BYTESNEEDED bytes free on the volume of VOLUMEURL. The
   system calls CALLBACK on CALLBACKQUEUE when it ends. OUTOPERATIONUUID
   gets the identifier of the operation, or the caller gives NULL. */
extern void CSDiskSpaceStartRecovery(CFURLRef volumeURL, UInt64 bytesNeeded, CSDiskSpaceRecoveryOptions options, CFUUIDRef *outOperationUUID, dispatch_queue_t callbackQueue, CSDiskSpaceRecoveryCallback callback) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

/* Stop the recovery operation with the identifier OPERATIONUUID. */
extern void CSDiskSpaceCancelRecovery(CFUUIDRef operationUUID) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the number of bytes that a recovery can make free on the
   volume of VOLUMEURL. */
extern UInt64 CSDiskSpaceGetRecoveryEstimate(CFURLRef volumeURL) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

#ifdef __cplusplus
}
#endif
#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1070 */

#endif /* __DISKSPACERECOVERY__ */
