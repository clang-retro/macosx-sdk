/*
 * CFNetworkErrors.h: the error domains, the error codes and the user
 * info keys of the CFNetwork errors (CFErrorRef). Mac OS X 10.5 and later.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CFNetwork documentation.
 */
#ifndef __CFNETWORKERRORS__
#define __CFNETWORKERRORS__

#include <AvailabilityMacros.h>
#include <CoreFoundation/CoreFoundation.h>

#ifdef __cplusplus
extern "C" {
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The error domains. */
extern const CFStringRef kCFErrorDomainCFNetwork AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kCFErrorDomainWinSock AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

/* The error codes of the kCFErrorDomainCFNetwork domain. */
typedef enum CFNetworkErrors {
    kCFHostErrorHostNotFound = 1,
    kCFHostErrorUnknown = 2,
    kCFSOCKSErrorUnknownClientVersion = 100,
    kCFSOCKSErrorUnsupportedServerVersion = 101,
    kCFSOCKS4ErrorRequestFailed = 110,
    kCFSOCKS4ErrorIdentdFailed = 111,
    kCFSOCKS4ErrorIdConflict = 112,
    kCFSOCKS4ErrorUnknownStatusCode = 113,
    kCFSOCKS5ErrorBadState = 120,
    kCFSOCKS5ErrorBadResponseAddr = 121,
    kCFSOCKS5ErrorBadCredentials = 122,
    kCFSOCKS5ErrorUnsupportedNegotiationMethod = 123,
    kCFSOCKS5ErrorNoAcceptableMethod = 124,
    kCFNetServiceErrorUnknown = -72000,
    kCFNetServiceErrorCollision = -72001,
    kCFNetServiceErrorNotFound = -72002,
    kCFNetServiceErrorInProgress = -72003,
    kCFNetServiceErrorBadArgument = -72004,
    kCFNetServiceErrorCancel = -72005,
    kCFNetServiceErrorInvalid = -72006,
    kCFNetServiceErrorTimeout = -72007,
    kCFNetServiceErrorDNSServiceFailure = -73000,
    kCFFTPErrorUnexpectedStatusCode = 200,
    kCFErrorHTTPAuthenticationTypeUnsupported = 300,
    kCFErrorHTTPBadCredentials = 301,
    kCFErrorHTTPConnectionLost = 302,
    kCFErrorHTTPParseFailure = 303,
    kCFErrorHTTPRedirectionLoopDetected = 304,
    kCFErrorHTTPBadURL = 305,
    kCFErrorHTTPProxyConnectionFailure = 306,
    kCFErrorHTTPBadProxyCredentials = 307
} CFNetworkErrors;

/* The keys of the user info dictionary of an error. */
extern const CFStringRef kCFGetAddrInfoFailureKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kCFSOCKSStatusCodeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kCFSOCKSVersionKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kCFSOCKSNegotiationMethodKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kCFDNSServiceFailureKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern const CFStringRef kCFFTPStatusCodeKey AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The user info keys of the URL that failed, as a CFURL and as a
   string (10.6). */
extern const CFStringRef kCFURLErrorFailingURLErrorKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
extern const CFStringRef kCFURLErrorFailingURLStringErrorKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#ifdef __cplusplus
}
#endif

#endif /* __CFNETWORKERRORS__ */
