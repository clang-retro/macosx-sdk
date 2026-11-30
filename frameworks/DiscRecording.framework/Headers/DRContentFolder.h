/*
 * DRContentFolder.h: the folders of a file system track.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#ifndef _H_DRContentFolder
#define _H_DRContentFolder

#include <DiscRecording/DRContentObject.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern CFTypeID DRFolderGetTypeID(void);
#endif
extern DRFolderRef DRFolderCreateReal(const FSRef *fsRef);
extern DRFolderRef DRFolderCreateRealWithURL(CFURLRef urlRef);
extern DRFolderRef DRFolderCreateVirtual(CFStringRef baseName);
/* Make a real folder virtual: its children become objects of the folder. */
extern void DRFolderConvertRealToVirtual(DRFolderRef realFolder);
extern void DRFolderAddChild(DRFolderRef parent, DRFSObjectRef newChild);
extern void DRFolderRemoveChild(DRFolderRef parent, DRFSObjectRef child);
extern UInt32 DRFolderCountChildren(DRFolderRef folder);
extern CFArrayRef DRFolderCopyChildren(DRFolderRef folder);

#ifdef __cplusplus
}
#endif

#endif
