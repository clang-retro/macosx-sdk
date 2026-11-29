/*
 * appservices.c: include the Carbon headers of ApplicationServices (QD,
 * AE, LaunchServices, HIServices, ATS, ColorSync, PrintCore,
 * SpeechSynthesis, LangAnalysis,
 * FindByContent and CoreGraphics) and call some of their functions, so that the
 * program links against the stubs. It uses only functions of Mac OS X
 * 10.0, so that it links for each release, except in the blocks that
 * test MAC_OS_X_VERSION_MIN_REQUIRED.
 */
#include <ApplicationServices/ApplicationServices.h>

/* Return 0 when every call gives the expected result. */
int main(void)
{
	AEDesc desc;
	SInt32 value = 42;
	RgnHandle rgn;
	Rect r;
	CGrafPtr port;
	FSRef app;
	NumVersion v;
	PMPrintSession session;
	CMProfileRef prof;
	unsigned char pixels[16 * 16 * 4];
	CGColorSpaceRef space;
	CGContextRef ctx;

	if (AECreateDesc(typeSInt32, &value, sizeof value, &desc) != noErr)
		return 1;
	if (AEGetDescDataSize(&desc) != sizeof value)
		return 5;
	AEDisposeDesc(&desc);
	{
		AEBuildError err;
		AEDesc built, spec, app;
		AEInitializeDesc(&app);
		if (AEBuildDesc(&built, &err, "long(@)", (long)1) == noErr) {
			if (CreateObjSpecifier(cWindow, &app, formAbsolutePosition, &built, false, &spec) == noErr)
				AEDisposeDesc(&spec);
			AEDisposeDesc(&built);
		}
		(void)AEObjectInit();
		(void)AEGetRegisteredMachPort();
	}
	rgn = NewRgn();
	SetRectRgn(rgn, 0, 0, 10, 20);
	GetRegionBounds(rgn, &r);
	DisposeRgn(rgn);
	if (r.bottom != 20 || r.right != 10)
		return 2;
	port = CreateNewPort();
	GetPortBounds(port, &r);
	DisposePort(port);
	(void)LSGetApplicationForInfo(kLSUnknownType, kLSUnknownCreator, CFSTR("txt"),
	                              kLSRolesAll, &app, NULL);
	v = SpeechManagerVersion();
	(void)v;
	(void)ATSGetGeneration();
	(void)FMGetGeneration();
	if (CMGetSystemProfile(&prof) == noErr)
		CMCloseProfile(prof);
	if (PMCreateSession(&session) == noErr)
		PMRelease(session);
	space = CGColorSpaceCreateDeviceRGB();
	ctx = CGBitmapContextCreate(pixels, 16, 16, 8, 64, space, kCGImageAlphaPremultipliedLast);
	CGColorSpaceRelease(space);
	if (ctx == NULL)
		return 4;
	CGContextSetRGBFillColor(ctx, 1, 0, 0, 1);
	CGContextSetLineCap(ctx, kCGLineCapRound);
	CGContextBeginPath(ctx);
	CGContextAddArc(ctx, 8, 8, 4, 0, 6.2831853f, 0);
	CGContextDrawPath(ctx, kCGPathFillStroke);
	CGContextSelectFont(ctx, "Helvetica", 12, kCGEncodingMacRoman);
	CGContextShowTextAtPoint(ctx, 0, 0, "a", 1);
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		CGMutablePathRef path = CGPathCreateMutable();
		CGPathAddEllipseInRect(path, NULL, CGRectMake(0, 0, 8, 8));
		CGContextAddPath(ctx, path);
		CGContextFillPath(ctx);
		CGPathRelease(path);
	}
#endif
	CGContextRelease(ctx);
	{
		CGDirectDisplayID displays[4];
		CGDisplayCount count = 0;
		if (CGGetActiveDisplayList(4, displays, &count) == kCGErrorSuccess && count > 0)
			(void)CGDisplayBounds(displays[0]);
	}
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		CGEventSourceRef src = CGEventSourceCreate(kCGEventSourceStateHIDSystemState);
		CFArrayRef types = CGImageSourceCopyTypeIdentifiers();
		if (src != NULL)
			CFRelease(src);
		if (types != NULL)
			CFRelease(types);
		if (CGImageDestinationGetTypeID() == 0 || kCGImagePropertyPixelWidth == NULL)
			return 4;
	}
#endif
	{
		ATSUStyle style;
		ATSUAttributeTag tag = kATSUSizeTag;
		Fixed size = Long2Fix(12);
		ByteCount len = sizeof size;
		ATSUAttributeValuePtr val = &size;
		if (ATSUCreateStyle(&style) == noErr) {
			(void)ATSUSetAttributes(style, 1, &tag, &len, &val);
			ATSUDisposeStyle(style);
		}
	}
	{
		FNSSysInfo info;
		DragGrayRgnUPP upp = NewDragGrayRgnUPP(NULL);
		info.iSysInfoVersion = kFNSCurSysInfoVersion;
		FNSSysInfoGet(&info);
		DisposeDragGrayRgnUPP(upp);
	}
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030
	(void)QDSwapTextFlags(kQDDontChangeFlags);
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	{
		CTFontRef font = CTFontCreateWithName(CFSTR("Helvetica"), 12, NULL);
		CFStringRef keys[1];
		CFTypeRef values[1];
		CFDictionaryRef attrs;
		CFAttributedStringRef str;
		keys[0] = kCTFontAttributeName;
		values[0] = font;
		attrs = CFDictionaryCreate(kCFAllocatorDefault, (const void **)keys, values, 1,
		                           &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
		str = CFAttributedStringCreate(kCFAllocatorDefault, CFSTR("a"), attrs);
		if (str != NULL) {
			CTLineRef line = CTLineCreateWithAttributedString(str);
			if (line != NULL)
				CFRelease(line);
			CFRelease(str);
		}
		if (attrs != NULL)
			CFRelease(attrs);
		if (font != NULL)
			CFRelease(font);
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1020
	if (AXAPIEnabled()) {
		AXUIElementRef sys = AXUIElementCreateSystemWide();
		CFTypeRef focused = NULL;
		if (sys != NULL) {
			if (AXUIElementCopyAttributeValue(sys, kAXFocusedApplicationAttribute, &focused) == kAXErrorSuccess)
				CFRelease(focused);
			CFRelease(sys);
		}
	}
#endif
	{
		SpeechDoneUPP done = NewSpeechDoneUPP(NULL);
		CMSearchRecord search;
		CMProfileSearchRef found;
		UInt32 nfound = 0;
		DisposeSpeechDoneUPP(done);
		search.searchMask = cmMatchAnyProfile;
		search.filter = NULL;
		if (CMNewProfileSearch(&search, NULL, &nfound, &found) == noErr)
			CMDisposeProfileSearch(found);
	}
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		float px[3] = {0.5f, 0.5f, 0.5f};
		CMFloatBitmap fb = CMFloatBitmapMakeChunky(px, 1, 1, cmRGBData);
		if (fb.width != 1 || kCMIlluminantD50[1] == 0)
			return 6;
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	{
		IconRef icon;
		if (GetIconRefFromTypeInfo(0, 0, CFSTR("txt"), NULL, kIconServicesNormalUsageFlag, &icon) == noErr)
			ReleaseIconRef(icon);
		if (kSpeechRateProperty == NULL)
			return 6;
	}
#endif
	(void)LALibraryVersion();
	(void)DCMLibraryVersion();
/* The i386 releases have no FindByContent library. */
#if defined(__FINDBYCONTENT__) && defined(__ppc__)
	{
		FBCSearchSession fbc;
		if (FBCCreateSearchSession(&fbc) == noErr)
			FBCDestroySearchSession(fbc);
	}
#endif
#ifdef __PROCESSES__
	{
		ProcessSerialNumber psn;
		if (GetCurrentProcess(&psn) != noErr)
			return 3;
	}
#endif
	return 0;
}
