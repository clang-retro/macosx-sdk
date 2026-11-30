/*
 * CFProxySupport.h: find the proxies to use for a URL, and run proxy
 * auto-configuration (PAC) scripts. Mac OS X 10.5 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CFNetwork documentation.
 */
#ifndef __CFPROXYSUPPORT__
#define __CFPROXYSUPPORT__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/*
 * Give the proxies to try for URL, in order, from the proxy settings
 * PROXYSETTINGS (as from SCDynamicStoreCopyProxies). Each item is a
 * dictionary with the keys below.
 */
extern CFArrayRef CFNetworkCopyProxiesForURL(CFURLRef url, CFDictionaryRef proxySettings) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/*
 * The function that a PAC script calls when it completes. PROXYLIST is
 * NULL if ERROR is set. ERROR is a CFErrorRef.
 */
typedef void (*CFProxyAutoConfigurationResultCallback)(void *client, CFArrayRef proxyList, struct __CFError *error);

/* Run the PAC script text and give the proxies for TARGETURL. */
extern CFArrayRef CFNetworkCopyProxiesForAutoConfigurationScript(CFStringRef proxyAutoConfigurationScript, CFURLRef targetURL) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/*
 * Run the PAC script text, or the script at a URL, without blocking.
 * Add the run loop source to a run loop; CB gets the result.
 */
extern CFRunLoopSourceRef CFNetworkExecuteProxyAutoConfigurationScript(CFStringRef proxyAutoConfigurationScript, CFURLRef targetURL, CFProxyAutoConfigurationResultCallback cb, CFStreamClientContext *clientContext) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern CFRunLoopSourceRef CFNetworkExecuteProxyAutoConfigurationURL(CFURLRef proxyAutoConfigURL, CFURLRef targetURL, CFProxyAutoConfigurationResultCallback cb, CFStreamClientContext *clientContext) AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The keys of a proxy dictionary. */
extern const CFStringRef kCFProxyTypeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kCFProxyHostNameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kCFProxyPortNumberKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kCFProxyAutoConfigurationURLKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kCFProxyUsernameKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kCFProxyPasswordKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The values of kCFProxyTypeKey. */
extern const CFStringRef kCFProxyTypeNone AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kCFProxyTypeHTTP AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kCFProxyTypeHTTPS AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kCFProxyTypeSOCKS AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kCFProxyTypeFTP AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kCFProxyTypeAutoConfigurationURL AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */

#ifdef __cplusplus
}
#endif

#endif /* __CFPROXYSUPPORT__ */
