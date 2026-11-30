/*
 * DRContentTrack.h: tracks made from content: a file system track of
 * a folder, and an audio track of a sound file.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#ifndef _H_DRContentTrack
#define _H_DRContentTrack

#include <DiscRecording/DRCoreTrack.h>
#include <DiscRecording/DRContentObject.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Make a track with the file systems of a root folder. */
extern DRTrackRef DRFilesystemTrackCreate(DRFolderRef rootFolder);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
/* The number of blocks that the file systems add to numBlocks of data. */
extern UInt64 DRFilesystemTrackEstimateOverhead(UInt64 numBlocks, UInt32 blockSize, DRFilesystemMask fsMask);
/* Make an audio track of a sound file that QuickTime can read. */
extern DRTrackRef DRAudioTrackCreate(const FSRef *file);
extern DRTrackRef DRAudioTrackCreateWithURL(CFURLRef url);
#endif

#ifdef __cplusplus
}
#endif

#endif
