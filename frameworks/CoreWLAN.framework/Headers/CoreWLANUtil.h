/*
 * CoreWLANUtil.h: the keychain functions of Core WLAN and the merge of
 * scan results (Mac OS X 10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core WLAN documentation.
 */
#ifndef _CORE_WLAN_UTIL_H_
#define _CORE_WLAN_UTIL_H_

#import <Foundation/Foundation.h>
#import <Security/Security.h>
#import <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

#ifdef __cplusplus
extern "C" {
#endif

/* Give the password of the network with the SSID SSID from the keychain. */
OSStatus CWKeychainCopyPassword(CFDataRef ssid, CFStringRef *password);
/* Set the password of the network with the SSID SSID in the keychain. */
OSStatus CWKeychainSetPassword(CFDataRef ssid, CFStringRef password);
/* Delete the password of the network with the SSID SSID from the keychain. */
OSStatus CWKeychainDeletePassword(CFDataRef ssid);
/* Give the 802.1X user name and password of the network with the SSID SSID. */
OSStatus CWKeychainCopyEAPUsernameAndPassword(CFDataRef ssid, CFStringRef *username, CFStringRef *password);
/* Set the 802.1X user name and password of the network with the SSID SSID. */
OSStatus CWKeychainSetEAPUsernameAndPassword(CFDataRef ssid, CFStringRef username, CFStringRef password);
/* Delete the 802.1X user name and password of the network with the SSID SSID. */
OSStatus CWKeychainDeleteEAPUsernameAndPassword(CFDataRef ssid);
/* Give the 802.1X identity of the network with the SSID SSID. */
OSStatus CWKeychainCopyEAPIdentity(CFDataRef ssid, SecIdentityRef *identity);
/* Set the 802.1X identity of the network with the SSID SSID. */
OSStatus CWKeychainSetEAPIdentity(CFDataRef ssid, SecIdentityRef identity);
/* Give the identities that 802.1X can use. */
OSStatus CWKeychainCopyEAPIdentityList(CFArrayRef *list);
/* Merge the networks NETWORKS that have the same SSID and security
 * type, and keep the network with the best signal of each group. */
NSSet *CWMergeNetworks(NSSet *networks);

#ifdef __cplusplus
}
#endif

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1070 */

#endif /* _CORE_WLAN_UTIL_H_ */
