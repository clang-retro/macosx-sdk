/*
 * coremedia.c: use the Core Media functions of Mac OS X 10.7 (time,
 * time range, block buffer, format description, sample buffer, buffer
 * queue, simple queue and attachments), so that the program links
 * against the CoreMedia stub of 10.7.
 */
#include <CoreMedia/CoreMedia.h>

/* Return 0 when the time functions give the expected results. */
static int times(void)
{
	CMTime one = CMTimeMake(1, 1);
	CMTime two = CMTimeAdd(one, one);
	CMTimeRange range = CMTimeRangeMake(kCMTimeZero, two);

	if (CMTimeCompare(two, one) <= 0 || CMTIME_IS_INVALID(two))
		return 1;
	if (!CMTimeRangeContainsTime(range, one) || CMTimeGetSeconds(CMTimeRangeGetEnd(range)) != 2.0)
		return 2;
	return 0;
}

/* Return 0 when a sample buffer can be made from a block buffer and a format description. */
static int samples(void)
{
	static char bytes[16];
	CMBlockBufferRef block = NULL;
	CMFormatDescriptionRef format = NULL;
	CMSampleBufferRef sample = NULL;
	CMBufferQueueRef queue = NULL;
	CMSimpleQueueRef simple = NULL;
	size_t size = sizeof bytes;

	if (CMBlockBufferCreateWithMemoryBlock(NULL, bytes, sizeof bytes, kCFAllocatorNull, NULL, 0, sizeof bytes, 0,
	                                       &block) != kCMBlockBufferNoErr)
		return 3;
	if (CMFormatDescriptionCreate(NULL, kCMMediaType_Muxed, kCMMuxedStreamType_MPEG2Transport, NULL, &format) != 0)
		return 4;
	if (CMSampleBufferCreate(NULL, block, true, NULL, NULL, format, 1, 1, &kCMTimingInfoInvalid, 1, &size,
	                         &sample) != 0)
		return 5;
	CMSetAttachment(sample, kCMSampleBufferAttachmentKey_Reverse, kCFBooleanTrue, kCMAttachmentMode_ShouldPropagate);
	if (CMBufferQueueCreate(NULL, 0, CMBufferQueueGetCallbacksForUnsortedSampleBuffers(), &queue) != 0)
		return 6;
	if (CMBufferQueueEnqueue(queue, sample) != 0 || CMSimpleQueueCreate(NULL, 4, &simple) != 0)
		return 7;
	if (CMSampleBufferGetTotalSampleSize(sample) != sizeof bytes || CMSimpleQueueGetFullness(simple) != 0.0F)
		return 8;
	CFRelease(simple);
	CFRelease(queue);
	CFRelease(sample);
	CFRelease(format);
	CFRelease(block);
	return 0;
}

/* Return 0 when every call gives the expected result. */
int main(void)
{
	int rc = times();

	return rc ? rc : samples();
}
