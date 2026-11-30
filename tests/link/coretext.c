/*
 * coretext.c: include the ApplicationServices umbrella header and call
 * the Core Text functions of fonts, font descriptors, collections,
 * attributed strings, typesetters, lines, runs, frames, framesetters and
 * paragraph styles, so that the program links against the stubs of the
 * Core Text framework (Mac OS X 10.5 and later).
 */
#include <ApplicationServices/ApplicationServices.h>

#if !defined(kCTVersionNumber10_5)
#error "ApplicationServices.h does not include CoreText.h"
#endif

/* Return 0 when every call gives the expected result. */
int main(void)
{
	CTFontRef font;
	CTFontDescriptorRef desc;
	CTFontCollectionRef coll;
	CFAttributedStringRef text;
	CTTypesetterRef setter;
	CTFramesetterRef framesetter;
	CTLineRef line;
	CTParagraphStyleRef style;
	CTTextAlignment align = kCTCenterTextAlignment;
	CTParagraphStyleSetting setting = {kCTParagraphStyleSpecifierAlignment, sizeof(align), &align};
	CFStringRef keys[2];
	CFTypeRef values[2];
	CFDictionaryRef attrs;
	CGFloat ascent, descent, leading;
	CFArrayRef runs;
	CGMutablePathRef path;
	CTFrameRef frame;

	if (CTGetCoreTextVersion() < kCTVersionNumber10_5)
		return 1;
	font = CTFontCreateWithName(CFSTR("Helvetica"), 12.0, NULL);
	if (font == NULL || CFGetTypeID(font) != CTFontGetTypeID())
		return 2;
	if (CTFontGetSize(font) != 12.0)
		return 3;
	(void)CTFontGetSymbolicTraits(font);
	(void)CTFontGetAscent(font);
	desc = CTFontCopyFontDescriptor(font);
	if (desc != NULL)
		CFRelease(desc);
	desc = CTFontDescriptorCreateWithNameAndSize(CFSTR("Times-Roman"), 10.0);
	coll = CTFontCollectionCreateFromAvailableFonts(NULL);
	if (coll != NULL)
		CFRelease(coll);

	style = CTParagraphStyleCreate(&setting, 1);
	keys[0] = kCTFontAttributeName;
	values[0] = font;
	keys[1] = kCTParagraphStyleAttributeName;
	values[1] = style;
	attrs = CFDictionaryCreate(kCFAllocatorDefault, (const void **)keys, (const void **)values, 2,
	                           &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
	text = CFAttributedStringCreate(kCFAllocatorDefault, CFSTR("Hello, world"), attrs);

	line = CTLineCreateWithAttributedString(text);
	if (line == NULL)
		return 4;
	(void)CTLineGetTypographicBounds(line, &ascent, &descent, &leading);
	runs = CTLineGetGlyphRuns(line);
	if (CFArrayGetCount(runs) > 0)
		(void)CTRunGetGlyphCount((CTRunRef)CFArrayGetValueAtIndex(runs, 0));
	(void)CTLineGetGlyphCount(line);
	CFRelease(line);

	setter = CTTypesetterCreateWithAttributedString(text);
	if (setter != NULL) {
		(void)CTTypesetterSuggestLineBreak(setter, 0, 100.0);
		CFRelease(setter);
	}
	framesetter = CTFramesetterCreateWithAttributedString(text);
	path = CGPathCreateMutable();
	CGPathAddRect(path, NULL, CGRectMake(0, 0, 200, 100));
	frame = CTFramesetterCreateFrame(framesetter, CFRangeMake(0, 0), path, NULL);
	if (frame != NULL) {
		(void)CTFrameGetLines(frame);
		CFRelease(frame);
	}
	CGPathRelease(path);
	CFRelease(framesetter);
	CFRelease(text);
	CFRelease(attrs);
	CFRelease(style);
	if (desc != NULL)
		CFRelease(desc);
	CFRelease(font);
	return 0;
}
