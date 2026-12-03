/*
 * CWNetworkProfile.h: the settings of a preferred network (Mac OS X
 * 10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core WLAN documentation.
 */
#ifndef _CORE_WLAN_NETWORK_PROFILE_H_
#define _CORE_WLAN_NETWORK_PROFILE_H_

#import <Foundation/Foundation.h>
#import <CoreWLAN/CoreWLANTypes.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* The SSID and the security type of a preferred network. */
@interface CWNetworkProfile : NSObject <NSCopying, NSMutableCopying, NSCoding>
{
@private
	id _retro_CWNetworkProfile_reserved[1];
}
/* The SSID as a string, or nil when it is not a valid string. */
@property(readonly, copy) NSString *ssid;
/* The SSID as bytes. */
@property(readonly, copy) NSData *ssidData;
/* The security type. */
@property(readonly, assign) CWSecurity security;

/* Make an empty profile. */
+ (id)networkProfile;
/* Initialize an empty profile. */
- (id)init;
/* Make a profile with the settings of NETWORKPROFILE. */
+ (id)networkProfileWithNetworkProfile:(CWNetworkProfile *)networkProfile;
/* Initialize a profile with the settings of NETWORKPROFILE. */
- (id)initWithNetworkProfile:(CWNetworkProfile *)networkProfile;
/* Tell if the profile is equal to NETWORKPROFILE. */
- (BOOL)isEqualToNetworkProfile:(CWNetworkProfile *)networkProfile;
@end

/* A network profile that can change. */
@interface CWMutableNetworkProfile : CWNetworkProfile
/* The SSID as bytes. */
@property(copy) NSData *ssidData;
/* The security type. */
@property(assign) CWSecurity security;
@end

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1070 */

#endif /* _CORE_WLAN_NETWORK_PROFILE_H_ */
