/*
 * WebPolicyDelegate.h: the delegate that decides what a WebView does
 * with a navigation, a new window or a MIME type.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#import <Foundation/Foundation.h>

@class NSError;
@class NSURLRequest;
@class NSURLResponse;
@class WebFrame;
@class WebView;

/* The kinds of navigation (the value of WebActionNavigationTypeKey). */
typedef enum {
	WebNavigationTypeLinkClicked,
	WebNavigationTypeFormSubmitted,
	WebNavigationTypeBackForward,
	WebNavigationTypeReload,
	WebNavigationTypeFormResubmitted,
	WebNavigationTypeOther
} WebNavigationType;

/* The keys of an action information dictionary. */
extern NSString *WebActionNavigationTypeKey;
extern NSString *WebActionElementKey;
extern NSString *WebActionButtonKey;
extern NSString *WebActionModifierFlagsKey;
extern NSString *WebActionOriginalURLKey;

/* The listener that gets the decision of the delegate. */
@protocol WebPolicyDecisionListener <NSObject>
- (void)use;
- (void)download;
- (void)ignore;
@end

/* The methods of a policy delegate. All of them are optional. */
@interface NSObject (WebPolicyDelegate)
- (void)webView:(WebView *)webView decidePolicyForNavigationAction:(NSDictionary *)actionInformation request:(NSURLRequest *)request frame:(WebFrame *)frame decisionListener:(id <WebPolicyDecisionListener>)listener;
- (void)webView:(WebView *)webView decidePolicyForNewWindowAction:(NSDictionary *)actionInformation request:(NSURLRequest *)request newFrameName:(NSString *)frameName decisionListener:(id <WebPolicyDecisionListener>)listener;
- (void)webView:(WebView *)webView decidePolicyForMIMEType:(NSString *)type request:(NSURLRequest *)request frame:(WebFrame *)frame decisionListener:(id <WebPolicyDecisionListener>)listener;
- (void)webView:(WebView *)webView unableToImplementPolicyWithError:(NSError *)error frame:(WebFrame *)frame;
@end
