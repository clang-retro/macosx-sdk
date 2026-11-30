/*
 * notify_keys.h: the names of the notifications that Mac OS X posts.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published notify(3) documentation.
 */
#ifndef __NOTIFY_KEYS_H__
#define __NOTIFY_KEYS_H__

/* Directory Services flushed its cache. */
#define kNotifyDSCacheInvalidation        "com.apple.system.DirectoryService.InvalidateCache"
#define kNotifyDSCacheInvalidationGroup   "com.apple.system.DirectoryService.InvalidateCache.group"
#define kNotifyDSCacheInvalidationHost    "com.apple.system.DirectoryService.InvalidateCache.host"
#define kNotifyDSCacheInvalidationService "com.apple.system.DirectoryService.InvalidateCache.service"
#define kNotifyDSCacheInvalidationUser    "com.apple.system.DirectoryService.InvalidateCache.user"

/* The time zone changed. */
#define kNotifyTimeZoneChange "com.apple.system.timezone"

/* A file system was mounted, unmounted or changed. */
#define kNotifyVFSMount   "com.apple.system.kernel.mount"
#define kNotifyVFSUnmount "com.apple.system.kernel.unmount"
#define kNotifyVFSUpdate  "com.apple.system.kernel.mountupdate"

/* A volume has little free space. */
#define kNotifyVFSLowDiskSpace        "com.apple.system.lowdiskspace"
#define kNotifyVFSLowDiskSpaceRootFS  "com.apple.system.lowdiskspace.system"
#define kNotifyVFSLowDiskSpaceOtherFS "com.apple.system.lowdiskspace.user"

/* The host name or the network configuration changed. */
#define kNotifySCHostNameChange "com.apple.system.hostname"
#define kNotifySCNetworkChange  "com.apple.system.config.network_change"

#endif /* __NOTIFY_KEYS_H__ */
