/*
 * webkit.m: make a WebView, load a page and read the DOM, so that the
 * program links against the stubs of WebKit (Mac OS X 10.3 and later).
 * The DOM part is for 10.4 and later.
 */
#import <WebKit/WebKit.h>
#include <WebKit/CarbonUtils.h>

/* A frame load delegate that does nothing. */
@interface TestLoadDelegate : NSObject
@end

@implementation TestLoadDelegate
/* Print nothing when a frame finishes loading. */
- (void)webView:(WebView *)sender didFinishLoadForFrame:(WebFrame *)frame
{
}
@end

/* Return 0 when the calls succeed or fail cleanly. */
int main(void)
{
	NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
	WebView *view = [[WebView alloc] initWithFrame:NSMakeRect(0, 0, 100, 100) frameName:nil groupName:nil];
	TestLoadDelegate *delegate = [[TestLoadDelegate alloc] init];
	WebPreferences *prefs = [WebPreferences standardPreferences];

	[prefs setJavaScriptEnabled:NO];
	[view setFrameLoadDelegate:delegate];
	[[view mainFrame] loadHTMLString:@"<p>test</p>" baseURL:nil];
	[[NSNotificationCenter defaultCenter] postNotificationName:WebViewProgressFinishedNotification object:view];
	if ([WebView canShowMIMEType:@"text/html"] && WebKitErrorDomain == nil)
		return 1;
	(void)[WebHistory optionalSharedHistory];
	(void)[[WebBackForwardList alloc] init];
#if !__LP64__
	/* Carbon WebKit is not in the x86_64 library of Mac OS X 10.6. */
	WebInitForCarbon();
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1040
	{
		DOMDocument *doc = [[view mainFrame] DOMDocument];
		DOMNodeList *list = [doc getElementsByTagName:@"p"];
		DOMRange *range = [doc createRange];
		WebArchive *archive = [[[view mainFrame] dataSource] webArchive];

		if ([list length] > 0)
			[range selectNode:[list item:0]];
		[view setSelectedDOMRange:range affinity:NSSelectionAffinityDownstream];
		(void)[archive data];
		(void)[[view windowScriptObject] evaluateWebScript:@"1"];
		(void)[DOMHTMLElement class];
		(void)WebElementDOMNodeKey;
	}
#endif
#if MAC_OS_X_VERSION_MIN_REQUIRED >= 1050 && MAC_OS_X_VERSION_MIN_REQUIRED < 101100
	/* 10.11 removed this notification. */
	(void)WebPluginWillPresentNativeUserInterfaceNotification;
#endif
	[view release];
	[delegate release];
	[pool release];
	return 0;
}
