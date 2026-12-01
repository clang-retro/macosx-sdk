/*
 * CMSampleBuffer.h: a buffer of media samples, with their format,
 * their timing, their sizes and their attachments.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media documentation.
 */
#ifndef CMSAMPLEBUFFER_H
#define CMSAMPLEBUFFER_H

#include <CoreMedia/CMBase.h>
#include <CoreMedia/CMTime.h>
#include <CoreMedia/CMFormatDescription.h>
#include <CoreMedia/CMBlockBuffer.h>
#include <CoreAudio/CoreAudioTypes.h>
#include <CoreVideo/CVImageBuffer.h>

#if defined(__cplusplus)
extern "C" {
#endif

#pragma pack(push, 4)

/* The error codes of the sample buffer functions. */
enum {
	kCMSampleBufferError_AllocationFailed = -12730,
	kCMSampleBufferError_RequiredParameterMissing = -12731,
	kCMSampleBufferError_AlreadyHasDataBuffer = -12732,
	kCMSampleBufferError_BufferNotReady = -12733,
	kCMSampleBufferError_SampleIndexOutOfRange = -12734,
	kCMSampleBufferError_BufferHasNoSampleSizes = -12735,
	kCMSampleBufferError_BufferHasNoSampleTimingInfo = -12736,
	kCMSampleBufferError_ArrayTooSmall = -12737,
	kCMSampleBufferError_InvalidEntryCount = -12738,
	kCMSampleBufferError_CannotSubdivide = -12739,
	kCMSampleBufferError_SampleTimingInfoInvalid = -12740,
	kCMSampleBufferError_InvalidMediaTypeForOperation = -12741,
	kCMSampleBufferError_InvalidSampleData = -12742,
	kCMSampleBufferError_InvalidMediaFormat = -12743,
	kCMSampleBufferError_Invalidated = -12744
};

/* The flags of the audio buffer list functions. */
enum {
	kCMSampleBufferFlag_AudioBufferList_Assure16ByteAlignment = (1L << 0)
};

/* A reference to a sample buffer. */
typedef struct opaqueCMSampleBuffer *CMSampleBufferRef;

/* The timing of a sample. */
typedef struct {
	CMTime duration;
	CMTime presentationTimeStamp;
	CMTime decodeTimeStamp;
} CMSampleTimingInfo;

/* A timing with all three times invalid. */
CM_EXPORT const CMSampleTimingInfo kCMTimingInfoInvalid CM_AVAILABLE_10_7;

/* The function that makes the data of a sample buffer ready. */
typedef OSStatus (*CMSampleBufferMakeDataReadyCallback)(CMSampleBufferRef sbuf, void *makeDataReadyRefcon);

/* Make a sample buffer. */
CM_EXPORT OSStatus CMSampleBufferCreate(CFAllocatorRef allocator, CMBlockBufferRef dataBuffer, Boolean dataReady,
                                        CMSampleBufferMakeDataReadyCallback makeDataReadyCallback,
                                        void *makeDataReadyRefcon, CMFormatDescriptionRef formatDescription,
                                        CMItemCount numSamples, CMItemCount numSampleTimingEntries,
                                        const CMSampleTimingInfo *sampleTimingArray,
                                        CMItemCount numSampleSizeEntries, const size_t *sampleSizeArray,
                                        CMSampleBufferRef *sBufOut) CM_AVAILABLE_10_7;

/* Make an audio sample buffer from packet descriptions. */
CM_EXPORT OSStatus CMAudioSampleBufferCreateWithPacketDescriptions(
    CFAllocatorRef allocator, CMBlockBufferRef dataBuffer, Boolean dataReady,
    CMSampleBufferMakeDataReadyCallback makeDataReadyCallback, void *makeDataReadyRefcon,
    CMFormatDescriptionRef formatDescription, CMItemCount numSamples, CMTime sbufPTS,
    const AudioStreamPacketDescription *packetDescriptions, CMSampleBufferRef *sBufOut) CM_AVAILABLE_10_7;

/* Make a sample buffer that holds an image buffer. */
CM_EXPORT OSStatus CMSampleBufferCreateForImageBuffer(CFAllocatorRef allocator, CVImageBufferRef imageBuffer,
                                                      Boolean dataReady,
                                                      CMSampleBufferMakeDataReadyCallback makeDataReadyCallback,
                                                      void *makeDataReadyRefcon,
                                                      CMVideoFormatDescriptionRef formatDescription,
                                                      const CMSampleTimingInfo *sampleTiming,
                                                      CMSampleBufferRef *sBufOut) CM_AVAILABLE_10_7;

/* Make a copy of a sample buffer. */
CM_EXPORT OSStatus CMSampleBufferCreateCopy(CFAllocatorRef allocator, CMSampleBufferRef sbuf,
                                            CMSampleBufferRef *sbufCopyOut) CM_AVAILABLE_10_7;

/* Make a copy of a sample buffer with new timing. */
CM_EXPORT OSStatus CMSampleBufferCreateCopyWithNewTiming(CFAllocatorRef allocator, CMSampleBufferRef originalSBuf,
                                                         CMItemCount numSampleTimingEntries,
                                                         const CMSampleTimingInfo *sampleTimingArray,
                                                         CMSampleBufferRef *sBufCopyOut) CM_AVAILABLE_10_7;

/* Make a sample buffer that holds a range of the samples of another sample buffer. */
CM_EXPORT OSStatus CMSampleBufferCopySampleBufferForRange(CFAllocatorRef allocator, CMSampleBufferRef sbuf,
                                                          CFRange sampleRange,
                                                          CMSampleBufferRef *sBufOut) CM_AVAILABLE_10_7;

/* Return the Core Foundation type ID of sample buffers. */
CM_EXPORT CFTypeID CMSampleBufferGetTypeID(void) CM_AVAILABLE_10_7;

/* Set the block buffer of a sample buffer that has none. */
CM_EXPORT OSStatus CMSampleBufferSetDataBuffer(CMSampleBufferRef sbuf, CMBlockBufferRef dataBuffer) CM_AVAILABLE_10_7;

/* Return the block buffer of a sample buffer. */
CM_EXPORT CMBlockBufferRef CMSampleBufferGetDataBuffer(CMSampleBufferRef sbuf) CM_AVAILABLE_10_7;

/* Return the image buffer of a sample buffer. */
CM_EXPORT CVImageBufferRef CMSampleBufferGetImageBuffer(CMSampleBufferRef sbuf) CM_AVAILABLE_10_7;

/* Make the block buffer of a sample buffer from a copy of an audio buffer list. */
CM_EXPORT OSStatus CMSampleBufferSetDataBufferFromAudioBufferList(CMSampleBufferRef sbuf,
                                                                  CFAllocatorRef bbufStructAllocator,
                                                                  CFAllocatorRef bbufMemoryAllocator, uint32_t flags,
                                                                  const AudioBufferList *bufferList)
    CM_AVAILABLE_10_7;

/* Fill an audio buffer list that points into the data of a sample buffer. */
CM_EXPORT OSStatus CMSampleBufferGetAudioBufferListWithRetainedBlockBuffer(
    CMSampleBufferRef sbuf, size_t *bufferListSizeNeededOut, AudioBufferList *bufferListOut, size_t bufferListSize,
    CFAllocatorRef bbufStructAllocator, CFAllocatorRef bbufMemoryAllocator, uint32_t flags,
    CMBlockBufferRef *blockBufferOut) CM_AVAILABLE_10_7;

/* Copy the packet descriptions of an audio sample buffer. */
CM_EXPORT OSStatus CMSampleBufferGetAudioStreamPacketDescriptions(CMSampleBufferRef sbuf,
                                                                  size_t packetDescriptionsSize,
                                                                  AudioStreamPacketDescription *packetDescriptionsOut,
                                                                  size_t *packetDescriptionsSizeNeededOut)
    CM_AVAILABLE_10_7;

/* Get a pointer to the packet descriptions of an audio sample buffer. */
CM_EXPORT OSStatus CMSampleBufferGetAudioStreamPacketDescriptionsPtr(
    CMSampleBufferRef sbuf, const AudioStreamPacketDescription **packetDescriptionsPtrOut,
    size_t *packetDescriptionsSizeOut) CM_AVAILABLE_10_7;

/* Mark the data of a sample buffer as ready. */
CM_EXPORT OSStatus CMSampleBufferSetDataReady(CMSampleBufferRef sbuf) CM_AVAILABLE_10_7;

/* Return true when the data of a sample buffer is ready. */
CM_EXPORT Boolean CMSampleBufferDataIsReady(CMSampleBufferRef sbuf) CM_AVAILABLE_10_7;

/* Make the data of a sample buffer ready (call its callback). */
CM_EXPORT OSStatus CMSampleBufferMakeDataReady(CMSampleBufferRef sbuf) CM_AVAILABLE_10_7;

/* Make a sample buffer get ready when another sample buffer gets ready. */
CM_EXPORT OSStatus CMSampleBufferTrackDataReadiness(CMSampleBufferRef sbuf,
                                                    CMSampleBufferRef sbufToTrack) CM_AVAILABLE_10_7;

/* Make a sample buffer not valid, and call its invalidate callback. */
CM_EXPORT OSStatus CMSampleBufferInvalidate(CMSampleBufferRef sbuf) CM_AVAILABLE_10_7;

/* The function that a sample buffer calls when it becomes not valid. */
typedef void (*CMSampleBufferInvalidateCallback)(CMSampleBufferRef sbuf, uint64_t invalidateRefCon);

/* Set the function that a sample buffer calls when it becomes not valid. */
CM_EXPORT OSStatus CMSampleBufferSetInvalidateCallback(CMSampleBufferRef sbuf,
                                                       CMSampleBufferInvalidateCallback invalidateCallback,
                                                       uint64_t invalidateRefCon) CM_AVAILABLE_10_7;

/* Return true when a sample buffer is valid. */
CM_EXPORT Boolean CMSampleBufferIsValid(CMSampleBufferRef sbuf) CM_AVAILABLE_10_7;

/* The notifications of sample buffers. */
CM_EXPORT const CFStringRef kCMSampleBufferNotification_DataBecameReady CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferConsumerNotification_BufferConsumed CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferConduitNotification_InhibitOutputUntil CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferConduitNotificationParameter_ResumeTag CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferConduitNotification_ResetOutput CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferConduitNotification_UpcomingOutputPTSRangeChanged CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferConduitNotificationParameter_UpcomingOutputPTSRangeMayOverlapQueuedOutputPTSRange
    CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferConduitNotificationParameter_MinUpcomingOutputPTS CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferConduitNotificationParameter_StartPresentationTimeStamp CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferConduitNotificationParameter_EndPresentationTimeStamp CM_AVAILABLE_10_7;

/* Return the number of samples of a sample buffer. */
CM_EXPORT CMItemCount CMSampleBufferGetNumSamples(CMSampleBufferRef sbuf) CM_AVAILABLE_10_7;

/* Return the total duration of a sample buffer. */
CM_EXPORT CMTime CMSampleBufferGetDuration(CMSampleBufferRef sbuf) CM_AVAILABLE_10_7;

/* Return the presentation time stamp of the first sample of a sample buffer. */
CM_EXPORT CMTime CMSampleBufferGetPresentationTimeStamp(CMSampleBufferRef sbuf) CM_AVAILABLE_10_7;

/* Return the decode time stamp of the first sample of a sample buffer. */
CM_EXPORT CMTime CMSampleBufferGetDecodeTimeStamp(CMSampleBufferRef sbuf) CM_AVAILABLE_10_7;

/* Return the output duration (after trims and speed changes) of a sample buffer. */
CM_EXPORT CMTime CMSampleBufferGetOutputDuration(CMSampleBufferRef sbuf) CM_AVAILABLE_10_7;

/* Return the output presentation time stamp of a sample buffer. */
CM_EXPORT CMTime CMSampleBufferGetOutputPresentationTimeStamp(CMSampleBufferRef sbuf) CM_AVAILABLE_10_7;

/* Set the output presentation time stamp of a sample buffer. */
CM_EXPORT OSStatus CMSampleBufferSetOutputPresentationTimeStamp(CMSampleBufferRef sbuf,
                                                                CMTime outputPresentationTimeStamp) CM_AVAILABLE_10_7;

/* Return the output decode time stamp of a sample buffer. */
CM_EXPORT CMTime CMSampleBufferGetOutputDecodeTimeStamp(CMSampleBufferRef sbuf) CM_AVAILABLE_10_7;

/* Copy the timing array of a sample buffer. */
CM_EXPORT OSStatus CMSampleBufferGetSampleTimingInfoArray(CMSampleBufferRef sbuf, CMItemCount timingArrayEntries,
                                                          CMSampleTimingInfo *timingArrayOut,
                                                          CMItemCount *timingArrayEntriesNeededOut) CM_AVAILABLE_10_7;

/* Copy the output timing array of a sample buffer. */
CM_EXPORT OSStatus CMSampleBufferGetOutputSampleTimingInfoArray(CMSampleBufferRef sbuf,
                                                                CMItemCount timingArrayEntries,
                                                                CMSampleTimingInfo *timingArrayOut,
                                                                CMItemCount *timingArrayEntriesNeededOut)
    CM_AVAILABLE_10_7;

/* Get the timing of one sample of a sample buffer. */
CM_EXPORT OSStatus CMSampleBufferGetSampleTimingInfo(CMSampleBufferRef sbuf, CMItemIndex sampleIndex,
                                                     CMSampleTimingInfo *timingInfoOut) CM_AVAILABLE_10_7;

/* Copy the sample size array of a sample buffer. */
CM_EXPORT OSStatus CMSampleBufferGetSampleSizeArray(CMSampleBufferRef sbuf, CMItemCount sizeArrayEntries,
                                                    size_t *sizeArrayOut,
                                                    CMItemCount *sizeArrayEntriesNeededOut) CM_AVAILABLE_10_7;

/* Return the size of one sample of a sample buffer. */
CM_EXPORT size_t CMSampleBufferGetSampleSize(CMSampleBufferRef sbuf, CMItemIndex sampleIndex) CM_AVAILABLE_10_7;

/* Return the total size of the samples of a sample buffer. */
CM_EXPORT size_t CMSampleBufferGetTotalSampleSize(CMSampleBufferRef sbuf) CM_AVAILABLE_10_7;

/* Return the format description of a sample buffer. */
CM_EXPORT CMFormatDescriptionRef CMSampleBufferGetFormatDescription(CMSampleBufferRef sbuf) CM_AVAILABLE_10_7;

/* Return the array of the attachment dictionaries of the samples of a sample buffer. */
CM_EXPORT CFArrayRef CMSampleBufferGetSampleAttachmentsArray(CMSampleBufferRef sbuf,
                                                             Boolean createIfNecessary) CM_AVAILABLE_10_7;

/* The keys of the attachments of each sample. */
CM_EXPORT const CFStringRef kCMSampleAttachmentKey_NotSync CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleAttachmentKey_PartialSync CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleAttachmentKey_HasRedundantCoding CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleAttachmentKey_IsDependedOnByOthers CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleAttachmentKey_DependsOnOthers CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleAttachmentKey_EarlierDisplayTimesAllowed CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleAttachmentKey_DisplayImmediately CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleAttachmentKey_DoNotDisplay CM_AVAILABLE_10_7;

/* The keys of the attachments of a sample buffer. */
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_ResetDecoderBeforeDecoding CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_DrainAfterDecoding CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_PostNotificationWhenConsumed CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_ResumeOutput CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_TransitionID CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_TrimDurationAtStart CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_TrimDurationAtEnd CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_SpeedMultiplier CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_Reverse CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_FillDiscontinuitiesWithSilence CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_EmptyMedia CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_PermanentEmptyMedia CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_DisplayEmptyMediaImmediately CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_EndsPreviousSampleDuration CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_SampleReferenceURL CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_SampleReferenceByteOffset CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_GradualDecoderRefresh CM_AVAILABLE_10_7;
CM_EXPORT const CFStringRef kCMSampleBufferAttachmentKey_EmptyMediaBeforeBeginning CM_AVAILABLE_10_7;

/* Call a function for each sample of a sample buffer; stop when it returns an error. */
CM_EXPORT OSStatus CMSampleBufferCallForEachSample(CMSampleBufferRef sbuf,
                                                   OSStatus (*callback)(CMSampleBufferRef sampleBuffer,
                                                                        CMItemCount index, void *refcon),
                                                   void *refcon) CM_AVAILABLE_10_7;

#pragma pack(pop)

#if defined(__cplusplus)
}
#endif

#endif /* CMSAMPLEBUFFER_H */
