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
#if !__LP64__
	/* The QuickDraw ports, the Font Manager, the font sync functions,
	 * the old ColorSync profile search and matching functions and the
	 * region bits are not in the x86_64 libraries of Mac OS X 10.6. */
	port = CreateNewPort();
	GetPortBounds(port, &r);
	DisposePort(port);
#endif
	(void)LSGetApplicationForInfo(kLSUnknownType, kLSUnknownCreator, CFSTR("txt"),
	                              kLSRolesAll, &app, NULL);
	v = SpeechManagerVersion();
	(void)v;
	(void)ATSGetGeneration();
#if !__LP64__
	(void)FMGetGeneration();
#endif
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
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1090 || !__LP64__
		DragGrayRgnUPP upp = NewDragGrayRgnUPP(NULL);
#endif
		info.iSysInfoVersion = kFNSCurSysInfoVersion;
#if !__LP64__
		FNSSysInfoGet(&info);
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1090 || !__LP64__
		/* Mac OS X 10.9 removed it from the x86_64 library. */
		DisposeDragGrayRgnUPP(upp);
#endif
	}
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1030 && !__LP64__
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
		DisposeSpeechDoneUPP(done);
#if !__LP64__
		{
			/* The 64-bit SDK does not have the profile search. */
			CMSearchRecord search;
			CMProfileSearchRef found;
			UInt32 nfound = 0;
			search.searchMask = cmMatchAnyProfile;
			search.filter = NULL;
			if (CMNewProfileSearch(&search, NULL, &nfound, &found) == noErr)
				CMDisposeProfileSearch(found);
		}
#endif
	}
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		float px[3] = {0.5f, 0.5f, 0.5f};
		CMFloatBitmap fb = CMFloatBitmapMakeChunky(px, 1, 1, cmRGBData);
		if (fb.width != 1)
			return 6;
#if __LP64__ || MAC_OS_X_VERSION_MIN_REQUIRED < 101300
		/* From 10.13, ColorSyncLegacy has no i386 library. */
		if (kCMIlluminantD50[1] == 0)
			return 6;
#endif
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
	/* Flattened regions, region bits, the QuickDraw functions of
	   ColorSync, low memory accessors and print tickets. */
	{
		RgnHandle rgn2 = NewRgn();
		Handle flat = NewHandle(0), bits;
		PMTicketRef ticket;
		CMMatchRef match;
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1010 && (MAC_OS_X_VERSION_MIN_REQUIRED < 1090 || !__LP64__)
		/* Mac OS X 10.9 removed it from the x86_64 library. */
		RgnToHandle(rgn2, flat);
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED < 1090 || !__LP64__
		/* Mac OS X 10.9 removed it from the x86_64 library. */
		HandleToRgn(flat, rgn2);
#endif
#if !__LP64__
		bits = QDSaveRegionBits(rgn2);
		if (bits != NULL) {
			(void)QDRestoreRegionBits(rgn2, bits);
			(void)QDDisposeRegionBits(bits);
		}
#else
		(void)bits;
#endif
		DisposeHandle(flat);
		DisposeRgn(rgn2);
#if !__LP64__
		if (NCMBeginMatching(NULL, NULL, &match) == noErr)
			CMEndMatching(match);
		(void)LMGetQDColors();
#else
		(void)match;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
		if (PMTicketCreate(kCFAllocatorDefault, kPMPageFormatTicket, &ticket) == noErr) {
			(void)PMTicketSetSInt32(ticket, CFSTR("test"), CFSTR("key"), 1, kPMUnlocked);
			(void)PMTicketRelease(ticket);
		}
#else
		/* The SDK of 10.6 and later does not declare the ticket functions. */
		(void)ticket;
#endif
	}
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1020
	/* Internet Config, Icon Services and the font query source. */
	{
		ICInstance ic;
		CFRunLoopSourceRef src;
		if (ICStart(&ic, 'Test') == noErr)
			(void)ICStop(ic);
		/* The i386 exports of 10.4 do not have the icon functions of 10.1. */
#if defined(__ppc__) || MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
		(void)IsDataAvailableInIconRef('il32', NULL);
#endif
		src = ATSCreateFontQueryRunLoopSource(0, 0, NULL, NULL);
		if (src != NULL)
			CFRelease(src);
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050
	/* The gradients and the generic colors of Quartz 2D. */
	{
		CGFloat loc[2] = { 0, 1 }, comp[8] = { 0, 0, 0, 1, 1, 1, 1, 1 };
		CGColorSpaceRef rgb = CGColorSpaceCreateWithName(kCGColorSpaceGenericRGB);
		CGGradientRef grad = CGGradientCreateWithColorComponents(rgb, comp, loc, 2);
		CGColorRef color = CGColorCreateGenericRGB(1, 0, 0, 1);
		CGGradientRelease(grad);
		CGColorRelease(color);
		CGColorSpaceRelease(rgb);
		if (kCGImagePropertyDNGDictionary == NULL)
			return 7;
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
