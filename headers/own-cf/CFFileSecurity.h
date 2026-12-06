/*
 * CFFileSecurity.h: the owner, the group, the mode and the access
 * control list of a file. Mac OS X 10.7 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Core Foundation documentation.
 */
#if !defined(__COREFOUNDATION_CFFILESECURITY__)
#define __COREFOUNDATION_CFFILESECURITY__ 1

#include <sys/types.h>
#include <sys/acl.h>
#include <CoreFoundation/CFUUID.h>

CF_EXTERN_C_BEGIN

/* The opaque reference to a file security object (toll-free bridged with NSFileSecurity). */
typedef struct __CFFileSecurity *CFFileSecurityRef;

/* Return the Core Foundation type identifier of CFFileSecurityRef. */
CF_EXPORT CFTypeID CFFileSecurityGetTypeID(void) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0);

/* Make an empty file security object. */
CF_EXPORT CFFileSecurityRef CFFileSecurityCreate(CFAllocatorRef allocator) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0);

/* Make a copy of FILESEC. */
CF_EXPORT CFFileSecurityRef CFFileSecurityCreateCopy(CFAllocatorRef allocator, CFFileSecurityRef fileSec) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0);

/* Get the owner UUID of FILESEC. Return false when it has none. */
CF_EXPORT Boolean CFFileSecurityCopyOwnerUUID(CFFileSecurityRef fileSec, CFUUIDRef *ownerUUID) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0);

/* Set the owner UUID of FILESEC. */
CF_EXPORT Boolean CFFileSecuritySetOwnerUUID(CFFileSecurityRef fileSec, CFUUIDRef ownerUUID) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0);

/* Get the group UUID of FILESEC. Return false when it has none. */
CF_EXPORT Boolean CFFileSecurityCopyGroupUUID(CFFileSecurityRef fileSec, CFUUIDRef *groupUUID) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0);

/* Set the group UUID of FILESEC. */
CF_EXPORT Boolean CFFileSecuritySetGroupUUID(CFFileSecurityRef fileSec, CFUUIDRef groupUUID) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0);

/* Get a copy of the access control list of FILESEC. Return false when it has none. */
CF_EXPORT Boolean CFFileSecurityCopyAccessControlList(CFFileSecurityRef fileSec, acl_t *accessControlList) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0);

/* Set the access control list of FILESEC. */
CF_EXPORT Boolean CFFileSecuritySetAccessControlList(CFFileSecurityRef fileSec, acl_t accessControlList) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0);

/* Get the owner (user ID) of FILESEC. Return false when it has none. */
CF_EXPORT Boolean CFFileSecurityGetOwner(CFFileSecurityRef fileSec, uid_t *owner) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0);

/* Set the owner (user ID) of FILESEC. */
CF_EXPORT Boolean CFFileSecuritySetOwner(CFFileSecurityRef fileSec, uid_t owner) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0);

/* Get the group (group ID) of FILESEC. Return false when it has none. */
CF_EXPORT Boolean CFFileSecurityGetGroup(CFFileSecurityRef fileSec, gid_t *group) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0);

/* Set the group (group ID) of FILESEC. */
CF_EXPORT Boolean CFFileSecuritySetGroup(CFFileSecurityRef fileSec, gid_t group) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0);

/* Get the mode (permission bits) of FILESEC. Return false when it has none. */
CF_EXPORT Boolean CFFileSecurityGetMode(CFFileSecurityRef fileSec, mode_t *mode) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0);

/* Set the mode (permission bits) of FILESEC. */
CF_EXPORT Boolean CFFileSecuritySetMode(CFFileSecurityRef fileSec, mode_t mode) __OSX_AVAILABLE_STARTING(__MAC_10_7, __IPHONE_5_0);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
/* The properties that CFFileSecurityClearProperties can clear (10.8 and later). */
enum {
	kCFFileSecurityClearOwner = 1UL << 0,
	kCFFileSecurityClearGroup = 1UL << 1,
	kCFFileSecurityClearMode = 1UL << 2,
	kCFFileSecurityClearOwnerUUID = 1UL << 3,
	kCFFileSecurityClearGroupUUID = 1UL << 4,
	kCFFileSecurityClearAccessControlList = 1UL << 5
};
typedef CFOptionFlags CFFileSecurityClearOptions;

/* Clear the properties of FILESEC that CLEARPROPERTYMASK names. */
CF_EXPORT Boolean CFFileSecurityClearProperties(CFFileSecurityRef fileSec, CFFileSecurityClearOptions clearPropertyMask) __OSX_AVAILABLE_STARTING(__MAC_10_8, __IPHONE_6_0);
#endif

CF_EXTERN_C_END

#endif /* ! __COREFOUNDATION_CFFILESECURITY__ */
