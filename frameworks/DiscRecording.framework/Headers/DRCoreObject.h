/*
 * DRCoreObject.h: the base type of the Disc Recording C objects, their
 * reference constants and the version of the framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 *
 * The Disc Recording headers of 10.3 and 10.4 are in the sub-frameworks
 * DiscRecordingEngine and DiscRecordingContent. These headers are all
 * in DiscRecording, as in 10.5; include <DiscRecording/DiscRecording.h>.
 */
#ifndef _H_DRCoreObject
#define _H_DRCoreObject

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>
#include <CoreServices/CoreServices.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Any Disc Recording object. It is a CFType. */
typedef CFTypeRef DRTypeRef;

/* The callbacks that retain and release the reference constant of an object. */
typedef const void *(*DRRefConRetainCallback)(const void *refCon);
typedef void (*DRRefConReleaseCallback)(const void *refCon);

typedef struct DRRefConCallbacks {
	unsigned long version;
	DRRefConRetainCallback retain;
	DRRefConReleaseCallback release;
} DRRefConCallbacks;

/* Callbacks for a reference constant that is a CFType. */
extern const DRRefConCallbacks kDRRefConCFTypeCallbacks;

/* Set and get the reference constant of an object. */
extern void DRSetRefCon(DRTypeRef ref, void *refCon, const DRRefConCallbacks *callbacks);
extern void *DRGetRefCon(DRTypeRef ref);

/* The version of the Disc Recording framework. */
extern NumVersion DRGetVersion(void);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The localized text of a property value (such as a media type). */
extern CFStringRef DRCopyLocalizedStringForValue(CFStringRef value);
#endif

#ifdef __cplusplus
}
#endif

#endif
