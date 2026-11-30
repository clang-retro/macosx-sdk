/*
 * corefoundation.c: include the CoreFoundation headers and call some of
 * the functions that CF-368.28 does not have, so that the program links
 * against the stub of CoreFoundation. The block that tests
 * MAC_OS_X_VERSION_MIN_REQUIRED uses the interfaces of the release.
 */
#include <CoreFoundation/CoreFoundation.h>

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	CFErrorRef err;
	CFStringTokenizerRef tok;
	CFReadStreamRef rs = NULL;
	CFWriteStreamRef ws = NULL;
	CFArrayRef langs;
	CFStringRef s = CFSTR("Hello world");
	CFRange found;
	CFIndex begin, end, contents;

	err = CFErrorCreate(kCFAllocatorDefault, kCFErrorDomainPOSIX, 2, NULL);
	if (err == NULL || CFErrorGetCode(err) != 2)
		return 1;
	CFRelease(err);
	tok = CFStringTokenizerCreate(kCFAllocatorDefault, s, CFRangeMake(0, CFStringGetLength(s)),
	                              kCFStringTokenizerUnitWord, NULL);
	if (tok != NULL) {
		if (CFStringTokenizerAdvanceToNextToken(tok) == kCFStringTokenizerTokenNone)
			return 1;
		CFRelease(tok);
	}
	if (!CFStringFindWithOptionsAndLocale(s, CFSTR("WORLD"), CFRangeMake(0, CFStringGetLength(s)),
	                                      kCFCompareCaseInsensitive, NULL, &found))
		return 1;
	CFStringGetParagraphBounds(s, CFRangeMake(0, 1), &begin, &end, &contents);
	CFStreamCreateBoundPair(kCFAllocatorDefault, &rs, &ws, 1024);
	if (rs != NULL)
		CFRelease(rs);
	if (ws != NULL)
		CFRelease(ws);
	langs = CFLocaleCopyPreferredLanguages();
	if (langs != NULL)
		CFRelease(langs);
	if (CFFileDescriptorGetTypeID() == 0)
		return 1;
	(void)CFTimeZoneGetDaylightSavingTimeOffset(CFTimeZoneCopySystem(), CFAbsoluteTimeGetCurrent());
	(void)kCFNumberFormatterIsLenient;
	(void)kCFDateFormatterQuarterSymbols;
	(void)kCFTimeZoneSystemTimeZoneDidChangeNotification;
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1020
	(void)CFPreferencesAppValueIsForced(CFSTR("key"), kCFPreferencesCurrentApplication);
#endif
	return CFStringGetLength(CFSTR("ok")) == 2 ? 0 : 1;
}
