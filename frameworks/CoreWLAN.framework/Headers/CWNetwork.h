/*
 * CWNetwork.h: a Wi-Fi network that a scan found.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core WLAN documentation.
 */
#ifndef _CORE_WLAN_NETWORK_H_
#define _CORE_WLAN_NETWORK_H_

#import <Foundation/Foundation.h>
#import <CoreWLAN/CWGlobals.h>

@class CWWirelessProfile;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class CWChannel;
#endif

/* A network that a scan found. */
@interface CWNetwork : NSObject <NSCopying, NSCoding>
/* The SSID as a string, or nil when it is not a valid string. */
@property(readonly) NSString *ssid;
/* The BSSID as a string. */
@property(readonly) NSString *bssid;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The SSID as bytes. */
@property(readonly) NSData *ssidData;
/* The channel of the network. */
@property(readonly) CWChannel *wlanChannel;
/* The signal strength and the noise in dBm. */
@property(readonly) NSInteger rssiValue;
@property(readonly) NSInteger noiseMeasurement;
/* The information elements of the beacon or of the probe response. */
@property(readonly) NSData *informationElementData;
/* The country code of the network. */
@property(readonly) NSString *countryCode;
/* The beacon interval in time units of 1024 microseconds. */
@property(readonly) NSUInteger beaconInterval;
/* Tell if the network is an IBSS (computer-to-computer) network. */
@property(readonly) BOOL ibss;

/* Tell if the network supports the security type SECURITY. */
- (BOOL)supportsSecurity:(CWSecurity)security;
/* Tell if the network supports the PHY mode PHYMODE. */
- (BOOL)supportsPHYMode:(CWPHYMode)phyMode;
#endif
/* Tell if the network is equal to NETWORK. */
- (BOOL)isEqualToNetwork:(CWNetwork *)network;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@end

/* The properties of Core WLAN 1.0 (deprecated). */
@interface CWNetwork (Deprecated)
#endif
/* The BSSID as bytes. */
@property(readonly) NSData *bssidData;
/* The security mode (a CWSecurityMode value). */
@property(readonly) NSNumber *securityMode;
/* The PHY mode (a CWPHYMode value). */
@property(readonly) NSNumber *phyMode;
/* The channel number. */
@property(readonly) NSNumber *channel;
/* The signal strength and the noise in dBm. */
@property(readonly) NSNumber *rssi;
@property(readonly) NSNumber *noise;
/* The information elements of the beacon or of the probe response. */
@property(readonly) NSData *ieData;
/* Tell if the network is an IBSS (computer-to-computer) network. */
@property(readonly) BOOL isIBSS;
/* The remembered settings of the network. */
@property(readonly) CWWirelessProfile *wirelessProfile;
@end

#endif /* _CORE_WLAN_NETWORK_H_ */
