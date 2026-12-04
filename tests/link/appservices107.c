/*
 * appservices107.c: use the ApplicationServices interfaces of Mac OS X
 * 10.6 and 10.7 (display modes, paths, the Core Text font manager, the
 * ColorSync profiles and transforms, and the color world properties), so that the program
 * links against the stubs of ApplicationServices.
 */
#include <ApplicationServices/ApplicationServices.h>

/* Read the display mode, make paths, list the fonts and make a color transform. */
int main(void)
{
	CGDisplayModeRef mode = CGDisplayCopyDisplayMode(CGMainDisplayID());
	CGPathRef rect = CGPathCreateWithRect(CGRectMake(0, 0, 10, 10), NULL);
	CFArrayRef names = CTFontManagerCopyAvailableFontFamilyNames();
	CGRect box = CGPathGetPathBoundingBox(rect);
	CGColorSpaceRef gray = CGColorSpaceCreateWithName(kCGColorSpaceGenericGrayGamma2_2);
	CFStringRef name = CGColorSpaceCopyName(gray);

	(void)box;
	(void)CGDisplayModeGetWidth(mode);
	CGDisplayModeRelease(mode);
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	CGPathRelease(CGPathCreateWithEllipseInRect(CGRectMake(0, 0, 10, 10), NULL));
#endif
	{
		ColorSyncProfileRef srgb = ColorSyncProfileCreateWithName(kColorSyncSRGBProfile);
		const void *keys[3] = { kColorSyncProfile, kColorSyncRenderingIntent, kColorSyncTransformTag };
		const void *values[3] = { srgb, kColorSyncRenderingIntentPerceptual, kColorSyncTransformDeviceToPCS };
		CFDictionaryRef step = CFDictionaryCreate(NULL, keys, values, 3, &kCFTypeDictionaryKeyCallBacks,
		                                          &kCFTypeDictionaryValueCallBacks);
		CFArrayRef sequence = CFArrayCreate(NULL, (const void **)&step, 1, &kCFTypeArrayCallBacks);
		ColorSyncTransformRef transform = ColorSyncTransformCreate(sequence, NULL);

		if (transform != NULL)
			CFRelease(transform);
		CFRelease(sequence);
		CFRelease(step);
		CFRelease(srgb);
		(void)CWGetCMMSignature(NULL);
		(void)CWColorWorldGetProperty(NULL, kColorSyncProfile);
#if !__LP64__
		(void)CMSetPreferredCMM(0);
#endif
	}
	if (name != NULL)
		CFRelease(name);
	CGColorSpaceRelease(gray);
	CFRelease(names);
	CGPathRelease(rect);
	return 0;
}
