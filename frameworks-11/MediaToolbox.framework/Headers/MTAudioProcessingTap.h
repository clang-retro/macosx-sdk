/*
 * MTAudioProcessingTap.h: an audio processing tap, which lets an app
 * read and change the audio of an AVPlayerItem (macOS 10.9 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Media Toolbox documentation.
 */
#ifndef MTAudioProcessingTap_h
#define MTAudioProcessingTap_h

#include <CoreFoundation/CoreFoundation.h>
#include <CoreAudio/CoreAudioTypes.h>
#include <CoreMedia/CoreMedia.h>

#ifdef __cplusplus
#define MT_EXPORT extern "C"
#else
#define MT_EXPORT extern
#endif

typedef const struct opaqueMTAudioProcessingTap *MTAudioProcessingTapRef;

/* The version of the callback structure. */
enum {
	kMTAudioProcessingTapCallbacksVersion_0 = 0
};

/* Where the tap is in the audio chain. */
typedef uint32_t MTAudioProcessingTapCreationFlags;
enum {
	kMTAudioProcessingTapCreationFlag_PreEffects = (1 << 0),
	kMTAudioProcessingTapCreationFlag_PostEffects = (1 << 1)
};

/* The flags of a process call. */
typedef uint32_t MTAudioProcessingTapFlags;
enum {
	kMTAudioProcessingTapFlag_StartOfStream = (1 << 8),
	kMTAudioProcessingTapFlag_EndOfStream = (1 << 9)
};

typedef void (*MTAudioProcessingTapInitCallback)(MTAudioProcessingTapRef tap,
		void *clientInfo, void **tapStorageOut);
typedef void (*MTAudioProcessingTapFinalizeCallback)(MTAudioProcessingTapRef tap);
typedef void (*MTAudioProcessingTapPrepareCallback)(MTAudioProcessingTapRef tap,
		CMItemCount maxFrames, const AudioStreamBasicDescription *processingFormat);
typedef void (*MTAudioProcessingTapUnprepareCallback)(MTAudioProcessingTapRef tap);
typedef void (*MTAudioProcessingTapProcessCallback)(MTAudioProcessingTapRef tap,
		CMItemCount numberFrames, MTAudioProcessingTapFlags flags,
		AudioBufferList *bufferListInOut, CMItemCount *numberFramesOut,
		MTAudioProcessingTapFlags *flagsOut);

/* The callbacks of a tap. */
typedef struct {
	int version;
	void *clientInfo;
	MTAudioProcessingTapInitCallback init;
	MTAudioProcessingTapFinalizeCallback finalize;
	MTAudioProcessingTapPrepareCallback prepare;
	MTAudioProcessingTapUnprepareCallback unprepare;
	MTAudioProcessingTapProcessCallback process;
} MTAudioProcessingTapCallbacks;

MT_EXPORT CFTypeID MTAudioProcessingTapGetTypeID(void);
MT_EXPORT OSStatus MTAudioProcessingTapCreate(CFAllocatorRef allocator,
		const MTAudioProcessingTapCallbacks *callbacks, MTAudioProcessingTapCreationFlags flags,
		MTAudioProcessingTapRef *tapOut);
MT_EXPORT void *MTAudioProcessingTapGetStorage(MTAudioProcessingTapRef tap);
MT_EXPORT OSStatus MTAudioProcessingTapGetSourceAudio(MTAudioProcessingTapRef tap,
		CMItemCount numberFrames, AudioBufferList *bufferListInOut,
		MTAudioProcessingTapFlags *flagsOut, CMTimeRange *timeRangeOut,
		CMItemCount *numberFramesOut);

#endif
