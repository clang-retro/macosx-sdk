/*
 * NetworkExtension.h: the umbrella header of Network Extension (macOS
 * 10.11 and later). An app configures VPNs, and an extension of the app
 * provides a packet tunnel or an app proxy.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Network Extension documentation.
 */
#import <NetworkExtension/NEDefines.h>
#import <NetworkExtension/NWEndpoint.h>
#import <NetworkExtension/NEVPNConnection.h>
#import <NetworkExtension/NEVPNProtocol.h>
#import <NetworkExtension/NEOnDemandRule.h>
#import <NetworkExtension/NEVPNManager.h>
#import <NetworkExtension/NETunnelProviderManager.h>
#import <NetworkExtension/NETunnelNetworkSettings.h>
#import <NetworkExtension/NEProvider.h>
