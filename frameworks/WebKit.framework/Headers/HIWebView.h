/*
 * HIWebView.h: a WebView in an HIView, for Carbon programs.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Web Kit documentation.
 */
#ifndef __WEBKIT_HIWEBVIEW_H__
#define __WEBKIT_HIWEBVIEW_H__

#include <Carbon/Carbon.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Make an HIView that holds a WebView. */
extern OSStatus HIWebViewCreate(HIViewRef *outControl);

#ifdef __OBJC__
@class WebView;
/* Return the WebView of an HIWebView. */
extern WebView *HIWebViewGetWebView(HIViewRef inView);
#endif

#ifdef __cplusplus
}
#endif

#endif
