/*
 * CMIOSampleBuffer.h: the Core Media I/O additions to sample buffers:
 * sequence numbers, discontinuity flags and attachments.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Media I/O documentation.
 */
#ifndef CMIOSAMPLEBUFFER_H
#define CMIOSAMPLEBUFFER_H

#include <AvailabilityMacros.h>
#include <CoreMedia/CMSampleBuffer.h>
#include <CoreMedia/CMAttachment.h>
#include <CoreVideo/CoreVideo.h>

#if defined(__cplusplus)
extern "C" {
#endif

/* The attachment keys of sample buffers. */
extern CFStringRef kCMIOSampleBufferAttachmentKey_DiscontinuityFlags AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern CFStringRef kCMIOSampleBufferAttachmentKey_SequenceNumber AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern CFStringRef kCMIOSampleBufferAttachmentKey_HDV1_PackData AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern CFStringRef kCMIOSampleBufferAttachmentKey_HDV2_VAUX AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern CFStringRef kCMIOSampleBufferAttachmentKey_CAAudioTimeStamp AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern CFStringRef kCMIOSampleBufferAttachmentKey_SMPTETime AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern CFStringRef kCMIOSampleBufferAttachmentKey_NativeSMPTEFrameCount AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern CFStringRef kCMIOSampleBufferAttachmentKey_NumberOfVideoFramesInBuffer AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern CFStringRef kCMIOSampleBufferAttachmentKey_NumberOfVideoFramesInGOP AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern CFStringRef kCMIOSampleBufferAttachmentKey_MuxedSourcePresentationTimeStamp AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern CFStringRef kCMIOSampleBufferAttachmentKey_HostTime AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern CFStringRef kCMIOSampleBufferAttachmentKey_RepeatedBufferContents AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern CFStringRef kCMIOSampleBufferAttachmentKey_SourceAudioFormatDescription AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern CFStringRef kCMIOSampleBufferAttachmentKey_PulldownCadenceInfo AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern CFStringRef kCMIOSampleBufferAttachmentKey_ClosedCaptionSampleBuffer AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern CFStringRef kCMIOSampleBufferAttachmentKey_NoDataMarker AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The attachment key of the pixel buffer that a block buffer holds. */
extern CFStringRef kCMIOBlockBufferAttachmentKey_CVPixelBufferReference AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The bits of the discontinuity flags of a sample buffer. */
enum {
	kCMIOSampleBufferNoDiscontinuities = 0,
	kCMIOSampleBufferDiscontinuityFlag_UnknownDiscontinuity = 1L << 0,
	kCMIOSampleBufferDiscontinuityFlag_TimecodeDiscontinuity = 1L << 1,
	kCMIOSampleBufferDiscontinuityFlag_PacketError = 1L << 2,
	kCMIOSampleBufferDiscontinuityFlag_StreamDiscontinuity = 1L << 3,
	kCMIOSampleBufferDiscontinuityFlag_MalformedData = 1L << 4,
	kCMIOSampleBufferDiscontinuityFlag_DataWasFlushed = 1L << 5,
	kCMIOSampleBufferDiscontinuityFlag_DataWasDropped = 1L << 6,
	kCMIOSampleBufferDiscontinuityFlag_BufferOverrun = 1L << 7,
	kCMIOSampleBufferDiscontinuityFlag_DiscontinuityInDTS = 1L << 8,
	kCMIOSampleBufferDiscontinuityFlag_RelatedToDiscontinuity = 1L << 9,
	kCMIOSampleBufferDiscontinuityFlag_ClientSyncDiscontinuity = 1L << 10,
	kCMIOSampleBufferDiscontinuityFlag_TrickPlay = 1L << 11,
	kCMIOSampleBufferDiscontinuityFlag_NoDataMarker = 1L << 12,
	kCMIOSampleBufferDiscontinuityFlag_DataFormatChanged = 1L << 13,
	kCMIOSampleBufferDiscontinuityFlag_TimingReferenceJumped = 1L << 14,
	kCMIOSampleBufferDiscontinuityFlag_DurationWasExtended = 1L << 15,
	kCMIOSampleBufferDiscontinuityFlag_SleepWakeCycle = 1L << 16
};

/* The events of a no-data marker buffer. */
enum {
	kCMIOSampleBufferNoDataEvent_Unknown = 0,
	kCMIOSampleBufferNoDataEvent_NoMedia = 1,
	kCMIOSampleBufferNoDataEvent_DeviceDidNotSync = 2,
	kCMIOSampleBufferNoDataEvent_DeviceInWrongMode = 3,
	kCMIOSampleBufferNoDataEvent_ProcessingError = 4,
	kCMIOSampleBufferNoDataEvent_SleepWakeCycle = 5
};

/* The sequence number of no buffer. */
#define kCMIOInvalidSequenceNumber ((UInt64)~0)

/* Return the sequence number that follows X. */
#define CMIOGetNextSequenceNumber(x) (((UInt64)kCMIOInvalidSequenceNumber == (x)) ? 0 : ((x) + 1))

/* Return the flags FLAGS without the flag that only tells of a longer duration (not zero: a hard discontinuity). */
#define CMIODiscontinuityFlagsHaveHardDiscontinuities(flags) ( ( flags ) & ~kCMIOSampleBufferDiscontinuityFlag_DurationWasExtended )

/* Make a sample buffer with a sequence number and discontinuity flags. */
extern OSStatus CMIOSampleBufferCreate(CFAllocatorRef allocator, CMBlockBufferRef dataBuffer,
                                       CMFormatDescriptionRef formatDescription, UInt32 numSamples,
                                       UInt32 numSampleTimingEntries, const CMSampleTimingInfo *sampleTimingArray,
                                       UInt32 numSampleSizeEntries, const size_t *sampleSizeArray,
                                       UInt64 sequenceNumber, UInt32 discontinuityFlags,
                                       CMSampleBufferRef *sBufOut) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Make a sample buffer that holds an image buffer. */
extern OSStatus CMIOSampleBufferCreateForImageBuffer(CFAllocatorRef allocator, CVImageBufferRef imageBuffer,
                                                     CMVideoFormatDescriptionRef formatDescription,
                                                     const CMSampleTimingInfo *sampleTiming, UInt64 sequenceNumber,
                                                     UInt32 discontinuityFlags, CMSampleBufferRef *sBufOut)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Make a sample buffer that holds no data and tells of an event. */
extern OSStatus CMIOSampleBufferCreateNoDataMarker(CFAllocatorRef allocator, UInt32 noDataEvent,
                                                   CMFormatDescriptionRef formatDescription, UInt64 sequenceNumber,
                                                   UInt32 discontinuityFlags, CMSampleBufferRef *sBufOut)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Change the sequence number of a sample buffer. */
extern void CMIOSampleBufferSetSequenceNumber(CFAllocatorRef allocator, CMSampleBufferRef sbuf,
                                              UInt64 sequenceNumber) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the sequence number of a sample buffer. */
extern UInt64 CMIOSampleBufferGetSequenceNumber(CMSampleBufferRef sbuf) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Change the discontinuity flags of a sample buffer. */
extern void CMIOSampleBufferSetDiscontinuityFlags(CFAllocatorRef allocator, CMSampleBufferRef sbuf,
                                                  UInt32 discontinuityFlags) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Return the discontinuity flags of a sample buffer. */
extern UInt32 CMIOSampleBufferGetDiscontinuityFlags(CMSampleBufferRef sbuf) AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Copy the attachments of a source buffer that are not required to a destination buffer. */
extern OSStatus CMIOSampleBufferCopyNonRequiredAttachments(CMSampleBufferRef sourceSBuf,
                                                           CMSampleBufferRef destSBuf, CMAttachmentMode attachmentMode)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* Copy the sample attachments of a source buffer to a destination buffer. */
extern OSStatus CMIOSampleBufferCopySampleAttachments(CMSampleBufferRef sourceSBuf, CMSampleBufferRef destSBuf)
	AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

#if defined(__cplusplus)
}
#endif

#endif /* CMIOSAMPLEBUFFER_H */
