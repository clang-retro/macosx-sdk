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

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Return the proxy settings of the system, in the format of the
   SystemConfiguration proxy dictionary. The caller releases it (10.6). */
extern CFDictionaryRef CFNetworkCopySystemProxySettings(void) AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The keys of the proxy settings dictionary (10.6). */
extern const CFStringRef kCFNetworkProxiesExceptionsList AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesExcludeSimpleHostnames AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesFTPEnable AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesFTPPassive AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesFTPPort AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesFTPProxy AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesGopherEnable AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesGopherPort AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesGopherProxy AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesHTTPEnable AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesHTTPPort AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesHTTPProxy AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesHTTPSEnable AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesHTTPSPort AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesHTTPSProxy AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesRTSPEnable AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesRTSPPort AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesRTSPProxy AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesSOCKSEnable AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesSOCKSPort AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesSOCKSProxy AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesProxyAutoConfigEnable AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesProxyAutoConfigURLString AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFNetworkProxiesProxyAutoDiscoveryEnable AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The key of a proxy auto-configuration script as JavaScript source,
   and the proxy type that uses it (10.7). */
extern const CFStringRef kCFProxyAutoConfigurationJavaScriptKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
extern const CFStringRef kCFProxyTypeAutoConfigurationJavaScript AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif /* __CFPROXYSUPPORT__ */
