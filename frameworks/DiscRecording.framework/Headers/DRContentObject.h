/*
 * DRContentObject.h: the files and folders of a file system track:
 * names, file system masks and file system properties.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#ifndef _H_DRContentObject
#define _H_DRContentObject

#include <DiscRecording/DRCoreObject.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A file or a folder. DRFileRef and DRFolderRef are kinds of it. */
typedef DRTypeRef DRFSObjectRef;
typedef struct __DRFile *DRFileRef;
typedef struct __DRFolder *DRFolderRef;

/* The file systems of a track, as a bit mask. */
typedef UInt32 DRFilesystemMask;
enum {
	kDRFilesystemMaskISO9660 = (1 << 0),
	kDRFilesystemMaskJoliet = (1 << 1),
	kDRFilesystemMaskUDF = (1 << 2),
	kDRFilesystemMaskHFSPlus = (1 << 3),
	kDRFilesystemMaskDefault = 0xFFFFFFFF
};

extern Boolean DRFSObjectIsVirtual(DRFSObjectRef object);
extern OSStatus DRFSObjectGetRealFSRef(DRFSObjectRef object, FSRef *fsRef);
extern CFURLRef DRFSObjectCopyRealURL(DRFSObjectRef object);
extern DRFolderRef DRFSObjectGetParent(DRFSObjectRef object);
extern CFStringRef DRFSObjectCopyBaseName(DRFSObjectRef object);
extern CFStringRef DRFSObjectCopySpecificName(DRFSObjectRef object, CFStringRef fsKey);
extern CFDictionaryRef DRFSObjectCopySpecificNames(DRFSObjectRef object);
extern CFStringRef DRFSObjectCopyMangledName(DRFSObjectRef object, CFStringRef fsKey);
extern CFDictionaryRef DRFSObjectCopyMangledNames(DRFSObjectRef object);
extern CFTypeRef DRFSObjectCopyFilesystemProperty(DRFSObjectRef object, CFStringRef fsKey, CFStringRef propertyKey,
                                                  Boolean coalesce);
extern CFDictionaryRef DRFSObjectCopyFilesystemProperties(DRFSObjectRef object, CFStringRef fsKey,
                                                          Boolean coalesce);
/* Return the effective mask; *explicitMask and *effectiveMask can be NULL. */
extern DRFilesystemMask DRFSObjectGetFilesystemMask(DRFSObjectRef object, DRFilesystemMask *explicitMask,
                                                    DRFilesystemMask *effectiveMask);
extern void DRFSObjectSetBaseName(DRFSObjectRef object, CFStringRef baseName);
extern void DRFSObjectSetSpecificName(DRFSObjectRef object, CFStringRef fsKey, CFStringRef specificName);
extern void DRFSObjectSetSpecificNames(DRFSObjectRef object, CFDictionaryRef specificNames);
extern void DRFSObjectSetFilesystemProperty(DRFSObjectRef object, CFStringRef fsKey, CFStringRef propertyKey,
                                            CFTypeRef value);
extern void DRFSObjectSetFilesystemProperties(DRFSObjectRef object, CFStringRef fsKey, CFDictionaryRef properties);
extern void DRFSObjectSetFilesystemMask(DRFSObjectRef object, DRFilesystemMask newMask);

#ifdef __cplusplus
}
#endif

#endif
