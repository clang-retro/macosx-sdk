/*
 * DRContentFile.h: the files of a file system track: real files, files
 * with data in memory or from a callback, and links.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#ifndef _H_DRContentFile
#define _H_DRContentFile

#include <DiscRecording/DRContentObject.h>

#ifdef __cplusplus
extern "C" {
#endif

/* The messages that a file callback gets. */
typedef UInt32 DRFileMessage;
enum {
	kDRFileMessageForkSize = 0x6673697A,           /* 'fsiz' */
	kDRFileMessagePreBurn = 0x70726520,            /* 'pre ' */
	kDRFileMessageProduceData = 0x70726F64,        /* 'prod' */
	kDRFileMessageVerificationStarting = 0x76737472, /* 'vstr' */
	kDRFileMessagePostBurn = 0x706F7374,           /* 'post' */
	kDRFileMessageRelease = 0x62796520             /* 'bye ' */
};

/* The forks of a file. */
typedef UInt32 DRFileForkIndex;
enum {
	kDRFileForkData = 0,
	kDRFileForkResource = 1
};

/* The kind of size that kDRFileMessageForkSize asks for. */
typedef UInt32 DRFileForkSizeQuery;
enum {
	kDRFileForkSizeActual = 0,
	kDRFileForkSizeEstimate = 1
};

/* The parameter of kDRFileMessageForkSize. */
typedef struct DRFileForkSizeInfo {
	DRFileForkIndex fork;
	DRFileForkSizeQuery query;
	UInt64 size;
} DRFileForkSizeInfo;

/* The parameter of kDRFileMessageProduceData. */
typedef struct DRFileProductionInfo {
	UInt64 requestedAddress;
	void *buffer;
	UInt32 reqCount;
	UInt32 actCount;
	UInt32 blockSize;
	DRFileForkIndex fork;
} DRFileProductionInfo;

/* The kinds of a link. */
typedef UInt32 DRLinkType;
enum {
	kDRLinkTypeHardLink = 1,
	kDRLinkTypeSymbolicLink = 2,
	kDRLinkTypeFinderAlias = 3
};

/* The file callback. */
typedef OSStatus (*DRFileProc)(void *refCon, DRFileRef file, DRFileMessage message, void *ioParam);

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern CFTypeID DRFileGetTypeID(void);
#endif
extern DRFileRef DRFileCreateReal(const FSRef *fsRef);
extern DRFileRef DRFileCreateRealWithURL(CFURLRef urlRef);
extern DRFileRef DRFileCreateVirtualWithData(CFStringRef baseName, void *fileData, UInt32 fileDataLength);
extern DRFileRef DRFileCreateVirtualWithCallback(CFStringRef baseName, DRFileProc fileProc, void *fileProcRefCon);
extern DRFileRef DRFileCreateVirtualLink(DRFSObjectRef original, DRLinkType linkType, CFStringRef fsKey);

#ifdef __cplusplus
}
#endif

#endif
