/*
 * CoreWLAN.h: the Core WLAN framework (Mac OS X 10.6 and later). It
 * controls the Wi-Fi interfaces, scans for networks and joins them.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core WLAN documentation.
 */
#ifndef _CORE_WLAN_H_
#define _CORE_WLAN_H_

#import <Foundation/Foundation.h>
#import <AvailabilityMacros.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The version of Core WLAN. */
#define CoreWLANFrameworkVersionNumber2_0 200

/* The version number of the framework. */
extern double CoreWLANFrameworkVersionNumber;

#import <CoreWLAN/CoreWLANTypes.h>
#import <CoreWLAN/CoreWLANConstants.h>
#import <CoreWLAN/CoreWLANUtil.h>
#import <CoreWLAN/CWChannel.h>
#import <CoreWLAN/CWNetworkProfile.h>
#endif
#import <CoreWLAN/CWGlobals.h>
#import <CoreWLAN/CWInterface.h>
#import <CoreWLAN/CWConfiguration.h>
#import <CoreWLAN/CWNetwork.h>
#import <CoreWLAN/CWWirelessProfile.h>
#import <CoreWLAN/CW8021XProfile.h>

#endif /* _CORE_WLAN_H_ */
