/*
 * DRCoreNotifications.h: the notification center of Disc Recording,
 * which gives device, burn and erase notifications on a run loop.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#ifndef _H_DRCoreNotifications
#define _H_DRCoreNotifications

#include <DiscRecording/DRCoreObject.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct __DRNotificationCenter *DRNotificationCenterRef;

/* Called for each notification that an observer gets. */
typedef void (*DRNotificationCallback)(DRNotificationCenterRef center, void *observer, CFStringRef name,
                                       DRTypeRef object, CFDictionaryRef info);

extern CFTypeID DRNotificationCenterGetTypeID(void);
extern DRNotificationCenterRef DRNotificationCenterCreate(void);
/* Make a run loop source that delivers the notifications of the center. */
extern CFRunLoopSourceRef DRNotificationCenterCreateRunLoopSource(DRNotificationCenterRef center);
extern void DRNotificationCenterAddObserver(DRNotificationCenterRef center, const void *observer,
                                            DRNotificationCallback callback, CFStringRef name, DRTypeRef object);
extern void DRNotificationCenterRemoveObserver(DRNotificationCenterRef center, const void *observer,
                                               CFStringRef name, DRTypeRef object);

#ifdef __cplusplus
}
#endif

#endif
