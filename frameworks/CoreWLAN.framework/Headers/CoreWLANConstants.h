/*
 * CoreWLANConstants.h: the error domain, the notifications and the
 * keys of Core WLAN 2.0 (Mac OS X 10.7). Before 10.7, CWGlobals.h has
 * the keys of Core WLAN 1.0.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core WLAN documentation.
 */
#ifndef _CORE_WLAN_CONSTANTS_H_
#define _CORE_WLAN_CONSTANTS_H_

#import <Foundation/Foundation.h>
#import <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED < 1070

#import <CoreWLAN/CWGlobals.h>

#else

/* The error domain of Core WLAN. */
extern NSString * const CWErrorDomain;

/* The notifications of an interface. */
extern NSString * const CWPowerDidChangeNotification;
extern NSString * const CWSSIDDidChangeNotification;
extern NSString * const CWBSSIDDidChangeNotification;
extern NSString * const CWLinkDidChangeNotification;
extern NSString * const CWLinkQualityDidChangeNotification;
extern NSString * const CWModeDidChangeNotification;
extern NSString * const CWCountryCodeDidChangeNotification;
extern NSString * const CWScanCacheDidUpdateNotification;
extern NSString * const CWServiceDidChangeNotification;

/* The keys of the user information of CWLinkQualityDidChangeNotification. */
extern NSString * const CWLinkQualityNotificationRSSIKey;
extern NSString * const CWLinkQualityNotificationTransmitRateKey;

/* The names of Core WLAN 1.0 (deprecated). */
extern NSString * const kCWErrorDomain;
extern NSString * const kCWPowerDidChangeNotification;
extern NSString * const kCWSSIDDidChangeNotification;
extern NSString * const kCWBSSIDDidChangeNotification;
extern NSString * const kCWLinkDidChangeNotification;
extern NSString * const kCWModeDidChangeNotification;
extern NSString * const kCWCountryCodeDidChangeNotification;
extern NSString * const kCWAssocKeyPassphrase;
extern NSString * const kCWAssocKey8021XProfile;
extern NSString * const kCWIBSSKeySSID;
extern NSString * const kCWIBSSKeyChannel;
extern NSString * const kCWIBSSKeyPassphrase;
extern NSString * const kCWScanKeySSID;
extern NSString * const kCWScanKeyBSSID;
extern NSString * const kCWScanKeyMerge;
extern NSString * const kCWScanKeyScanType;
extern NSString * const kCWScanKeyDwellTime;
extern NSString * const kCWScanKeyRestTime;

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED < 1070 */

#endif /* _CORE_WLAN_CONSTANTS_H_ */
