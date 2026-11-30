/*
 * corevideo.c: include the Quartz Core umbrella header and call the Core
 * Video functions of pixel buffers, pools, attachments, the host clock
 * and display links, so that the program links against the stubs of
 * the Quartz Core framework (Mac OS X 10.4 and later).
 */
#include <QuartzCore/QuartzCore.h>

/* Return 0 when every call gives the expected result. */
int main(void)
{
	CVPixelBufferRef buffer = NULL;
	CVPixelBufferPoolRef pool = NULL;
	CVDisplayLinkRef link = NULL;

	if (CVPixelBufferCreate(kCFAllocatorDefault, 64, 32, kCVPixelFormatType_32ARGB, NULL,
	                        &buffer) != kCVReturnSuccess)
		return 1;
	if (CVPixelBufferLockBaseAddress(buffer, 0) != kCVReturnSuccess)
		return 2;
	if (CVPixelBufferGetWidth(buffer) != 64 || CVPixelBufferGetBaseAddress(buffer) == NULL)
		return 3;
	CVPixelBufferUnlockBaseAddress(buffer, 0);
	CVBufferSetAttachment(buffer, kCVImageBufferFieldCountKey, kCFBooleanTrue,
	                      kCVAttachmentMode_ShouldPropagate);
	(void)CVImageBufferIsFlipped(buffer);
	CVPixelBufferRelease(buffer);
	(void)CVPixelBufferPoolCreate(kCFAllocatorDefault, NULL, NULL, &pool);
	if (CVGetHostClockFrequency() <= 0)
		return 4;
	(void)CVGetCurrentHostTime();
	if (CVDisplayLinkCreateWithActiveCGDisplays(&link) == kCVReturnSuccess)
		CVDisplayLinkRelease(link);
	return 0;
}
