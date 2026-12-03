/*
 * CWInterface.h: a Wi-Fi interface. It scans for networks, joins and
 * leaves them, and gives the state of the interface.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core WLAN documentation.
 */
#ifndef _CORE_WLAN_INTERFACE_H_
#define _CORE_WLAN_INTERFACE_H_

#import <Foundation/Foundation.h>
#import <Security/Security.h>
#import <CoreWLAN/CWGlobals.h>

@class CWConfiguration, CWNetwork, SFAuthorization;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class CWChannel;
#endif

/* A Wi-Fi interface. */
@interface CWInterface : NSObject
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
{
@private
	id _retro_CWInterface_reserved[1];
}
/* Tell if the power of the interface is on. */
@property(readonly, assign) BOOL powerOn;
/* The BSD name of the interface, for example "en1". */
@property(readonly, copy) NSString *interfaceName;
/* The channels that the interface supports (CWChannel objects). */
@property(readonly) NSSet *supportedWLANChannels;
/* The current channel. */
@property(readonly) CWChannel *wlanChannel;
/* The current PHY mode. */
@property(readonly) CWPHYMode activePHYMode;
/* The SSID of the current network as bytes. */
@property(readonly) NSData *ssidData;
/* The signal strength and the noise in dBm. */
@property(readonly) NSInteger rssiValue;
@property(readonly) NSInteger noiseMeasurement;
/* The security type of the current network. */
@property(readonly) CWSecurity security;
/* The transmit rate in Mbit/s and the transmit power in mW. */
@property(readonly) double transmitRate;
@property(readonly) NSUInteger transmitPower;
/* The mode of the interface. */
@property(readonly) CWInterfaceMode interfaceMode;
/* The hardware (MAC) address of the interface. */
@property(readonly) NSString *hardwareAddress;
/* Tell if the hardware of the interface is attached. */
@property(readonly, assign) BOOL deviceAttached;
/* Tell if the network service of the interface is active. */
@property(readonly) BOOL serviceActive;
/* The networks of the last scans. */
@property(readonly) NSSet *cachedScanResults;
#endif
/* The SSID and the BSSID of the current network. */
@property(readonly) NSString *ssid;
@property(readonly) NSString *bssid;
/* The country code of the interface. */
@property(readonly) NSString *countryCode;
/* The configuration of the interface. */
@property(readonly) CWConfiguration *configuration;
/* The authorization that the interface uses for privileged operations. */
@property(retain) SFAuthorization *authorization;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Give the BSD names of all the Wi-Fi interfaces. */
+ (NSSet *)interfaceNames;
#endif
/* Give the default Wi-Fi interface. */
+ (CWInterface *)interface;
/* Give the Wi-Fi interface with the BSD name NAME. */
+ (CWInterface *)interfaceWithName:(NSString *)name;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Initialize the interface with the BSD name NAME. */
- (id)initWithInterfaceName:(NSString *)name;
#else
/* Initialize the default Wi-Fi interface. */
- (CWInterface *)init;
/* Initialize the interface with the BSD name NAME. */
- (CWInterface *)initWithInterfaceName:(NSString *)name;
#endif
/* Tell if the interface is equal to INTERFACE. */
- (BOOL)isEqualToInterface:(CWInterface *)interface;
/* Set the power of the interface on or off. */
- (BOOL)setPower:(BOOL)power error:(NSError **)error;
/* Set the channel number of the interface. */
- (BOOL)setChannel:(NSUInteger)channel error:(NSError **)error;
/* Leave the current network. */
- (void)disassociate;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Set the channel of the interface. */
- (BOOL)setWLANChannel:(CWChannel *)channel error:(NSError **)error;
/* Set the pairwise master key of the current network. */
- (BOOL)setPairwiseMasterKey:(NSData *)key error:(NSError **)error;
/* Set the WEP key KEY at the index INDEX with the flags FLAGS. */
- (BOOL)setWEPKey:(NSData *)key flags:(CWCipherKeyFlags)flags index:(NSUInteger)index error:(NSError **)error;
/* Scan for the networks with the SSID SSID, or with the name NETWORKNAME.
 * Give nil to scan for all networks. */
- (NSSet *)scanForNetworksWithSSID:(NSData *)ssid error:(NSError **)error;
- (NSSet *)scanForNetworksWithName:(NSString *)networkName error:(NSError **)error;
/* Join the network NETWORK with the password PASSWORD. */
- (BOOL)associateToNetwork:(CWNetwork *)network password:(NSString *)password error:(NSError **)error;
/* Join the enterprise network NETWORK with an identity, or with a user
 * name and a password. */
- (BOOL)associateToEnterpriseNetwork:(CWNetwork *)network identity:(SecIdentityRef)identity
                            username:(NSString *)username password:(NSString *)password error:(NSError **)error;
/* Start an IBSS network with the SSID SSIDDATA, the security type
 * SECURITY, the channel CHANNEL and the password PASSWORD. */
- (BOOL)startIBSSModeWithSSID:(NSData *)ssidData security:(CWIBSSModeSecurity)security channel:(NSUInteger)channel
                     password:(NSString *)password error:(NSError **)error;
/* Save the configuration CONFIGURATION with the authorization AUTHORIZATION. */
- (BOOL)commitConfiguration:(CWConfiguration *)configuration authorization:(SFAuthorization *)authorization
                      error:(NSError **)error;
@end

/* The interface of Core WLAN 1.0 (deprecated). */
@interface CWInterface (Deprecated)
#endif
/* Give the BSD names of all the Wi-Fi interfaces. */
+ (NSArray *)supportedInterfaces;
/* The BSD name of the interface. */
@property(readonly) NSString *name;
/* Tell if the power is on, and if power save is on. */
@property(readonly) BOOL power;
@property(readonly) BOOL powerSave;
/* The capabilities of the interface. */
@property(readonly) BOOL supportsWoW;
@property(readonly) BOOL supportsWEP;
@property(readonly) BOOL supportsAES_CCM;
@property(readonly) BOOL supportsIBSS;
@property(readonly) BOOL supportsTKIP;
@property(readonly) BOOL supportsPMGT;
@property(readonly) BOOL supportsHostAP;
@property(readonly) BOOL supportsMonitorMode;
@property(readonly) BOOL supportsWPA;
@property(readonly) BOOL supportsWPA2;
@property(readonly) BOOL supportsWME;
@property(readonly) BOOL supportsShortGI40MHz;
@property(readonly) BOOL supportsShortGI20MHz;
@property(readonly) BOOL supportsTSN;
/* The supported PHY modes and channels (NSNumber objects). */
@property(readonly) NSArray *supportedPHYModes;
@property(readonly) NSArray *supportedChannels;
/* The values of the interface as NSNumber objects: the state, the
 * operating mode, the PHY mode, the security mode, the channel, the
 * signal strength, the noise, the transmit rate and the transmit power. */
@property(readonly) NSNumber *interfaceState;
@property(readonly) NSNumber *opMode;
@property(readonly) NSNumber *phyMode;
@property(readonly) NSNumber *securityMode;
@property(readonly) NSNumber *channel;
@property(readonly) NSNumber *rssi;
@property(readonly) NSNumber *noise;
@property(readonly) NSNumber *txRate;
@property(readonly) NSNumber *txPower;
/* The BSSID of the current network as bytes. */
@property(readonly) NSData *bssidData;
/* Scan for networks with the parameters PARAMETERS (kCWScanKey keys). */
- (NSArray *)scanForNetworksWithParameters:(NSDictionary *)parameters error:(NSError **)error;
/* Join the network NETWORK with the parameters PARAMETERS (kCWAssocKey keys). */
- (BOOL)associateToNetwork:(CWNetwork *)network parameters:(NSDictionary *)parameters error:(NSError **)error;
/* Start an IBSS network with the parameters PARAMETERS (kCWIBSSKey keys). */
- (BOOL)enableIBSSWithParameters:(NSDictionary *)parameters error:(NSError **)error;
/* Save the configuration CONFIGURATION. */
- (BOOL)commitConfiguration:(CWConfiguration *)configuration error:(NSError **)error;
@end

#endif /* _CORE_WLAN_INTERFACE_H_ */
