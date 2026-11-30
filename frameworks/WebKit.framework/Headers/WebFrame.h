/*
 * WebFrame.h: a frame of a web page: the main frame of a WebView or one
 * of its child frames.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>

@class DOMDocument;
@class DOMHTMLElement;
@class NSURLRequest;
@class WebArchive;
@class WebDataSource;
@class WebFramePrivate;
@class WebFrameView;
@class WebScriptObject;
@class WebView;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The global JavaScript context of a frame (JavaScriptCore). */
typedef struct OpaqueJSContext *JSGlobalContextRef;
#endif

@interface WebFrame : NSObject
{
@private
	WebFramePrivate *_private;
}
- (id)initWithName:(NSString *)name webFrameView:(WebFrameView *)view webView:(WebView *)webView;
- (NSString *)name;
- (WebView *)webView;
- (WebFrameView *)frameView;
- (DOMDocument *)DOMDocument AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (DOMHTMLElement *)frameElement AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* Loading. */
- (void)loadRequest:(NSURLRequest *)request;
- (void)loadData:(NSData *)data MIMEType:(NSString *)MIMEType textEncodingName:(NSString *)encodingName baseURL:(NSURL *)URL;
- (void)loadHTMLString:(NSString *)string baseURL:(NSURL *)URL;
- (void)loadAlternateHTMLString:(NSString *)string baseURL:(NSURL *)baseURL forUnreachableURL:(NSURL *)unreachableURL;
- (void)loadArchive:(WebArchive *)archive AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (WebDataSource *)dataSource;
- (WebDataSource *)provisionalDataSource;
- (void)stopLoading;
- (void)reload;

/* The tree of frames. */
- (WebFrame *)findFrameNamed:(NSString *)name;
- (WebFrame *)parentFrame;
- (NSArray *)childFrames;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* JavaScript (Mac OS X 10.5 and later). */
- (WebScriptObject *)windowObject AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (JSGlobalContextRef)globalContext AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
