/*
 * vpn.m: use the clean-room headers of Network Extension, Media
 * Toolbox, Audio Video Bridging and Intents of the macOS 11 sysroot,
 * and NSUserActivity and NSDateInterval. The program makes one object
 * of each framework and prints a short report.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <NetworkExtension/NetworkExtension.h>
#import <MediaToolbox/MediaToolbox.h>
#import <AudioVideoBridging/AudioVideoBridging.h>
#import <Intents/Intents.h>
#include <stdio.h>

/* A packet tunnel provider that sets one IPv4 address. */
@interface Tunnel : NEPacketTunnelProvider
@end

@implementation Tunnel
/* Set the network settings of the tunnel and report the result. */
- (void)startTunnelWithOptions:(NSDictionary *)options completionHandler:(void (^)(NSError *error))completionHandler
{
	(void)options;
	NEPacketTunnelNetworkSettings *settings =
	    [[NEPacketTunnelNetworkSettings alloc] initWithTunnelRemoteAddress:@"192.0.2.1"];
	settings.IPv4Settings = [[NEIPv4Settings alloc] initWithAddresses:@[ @"10.0.0.2" ]
	    subnetMasks:@[ @"255.255.255.0" ]];
	settings.IPv4Settings.includedRoutes = @[ [NEIPv4Route defaultRoute] ];
	settings.DNSSettings = [[NEDNSSettings alloc] initWithServers:@[ @"10.0.0.1" ]];
	[self setTunnelNetworkSettings:settings completionHandler:completionHandler];
}
@end

/* Keep the frame count of the tap in its storage. */
static void tap_init(MTAudioProcessingTapRef tap, void *clientInfo, void **storage)
{
	(void)tap;
	*storage = clientInfo;
}

/* Pass the source audio through without a change. */
static void tap_process(MTAudioProcessingTapRef tap, CMItemCount frames,
    MTAudioProcessingTapFlags flags, AudioBufferList *buffers, CMItemCount *framesOut,
    MTAudioProcessingTapFlags *flagsOut)
{
	(void)flags;
	MTAudioProcessingTapGetSourceAudio(tap, frames, buffers, flagsOut, NULL, framesOut);
}

/* Make an audio processing tap. Return its status. */
static OSStatus make_tap(void)
{
	MTAudioProcessingTapCallbacks callbacks = { kMTAudioProcessingTapCallbacksVersion_0,
	    NULL, tap_init, NULL, NULL, NULL, tap_process };
	MTAudioProcessingTapRef tap = NULL;
	OSStatus status = MTAudioProcessingTapCreate(kCFAllocatorDefault, &callbacks,
	    kMTAudioProcessingTapCreationFlag_PostEffects, &tap);
	if (tap != NULL)
		CFRelease(tap);
	return status;
}

/* Make a send message intent and the interaction that records it. */
static INInteraction *make_interaction(void)
{
	INPersonHandle *handle = [[INPersonHandle alloc] initWithValue:@"ada@example.com"
	    type:INPersonHandleTypeEmailAddress];
	NSPersonNameComponents *name = [NSPersonNameComponents new];
	name.givenName = @"Ada";
	INPerson *person = [[INPerson alloc] initWithPersonHandle:handle nameComponents:name
	    displayName:@"Ada" image:nil contactIdentifier:nil customIdentifier:nil];
	INSendMessageIntent *intent = [[INSendMessageIntent alloc] initWithRecipients:@[ person ]
	    content:@"Hello" speakableGroupName:nil conversationIdentifier:nil serviceName:nil
	    sender:nil];
	INSendMessageIntentResponse *response = [[INSendMessageIntentResponse alloc]
	    initWithCode:INSendMessageIntentResponseCodeSuccess userActivity:nil];
	INInteraction *interaction = [[INInteraction alloc] initWithIntent:intent response:response];
	interaction.direction = INInteractionDirectionOutgoing;
	interaction.dateInterval = [[NSDateInterval alloc] initWithStartDate:[NSDate date] duration:1];
	return interaction;
}

int main(void)
{
	@autoreleasepool {
		NETunnelProviderProtocol *proto = [NETunnelProviderProtocol new];
		proto.providerBundleIdentifier = @"org.example.tunnel";
		proto.serverAddress = @"vpn.example.org";
		NETunnelProviderManager *manager = [NETunnelProviderManager new];
		manager.protocolConfiguration = proto;
		manager.onDemandRules = @[ [NEOnDemandRuleConnect new] ];
		NWHostEndpoint *endpoint = [NWHostEndpoint endpointWithHostname:@"example.org" port:@"443"];
		NSUserActivity *activity = [[NSUserActivity alloc]
		    initWithActivityType:NSUserActivityTypeBrowsingWeb];
		AVBMACAddress *mac = [[AVBMACAddress alloc] initWithBytes:(const uint8_t *)"\x91\xe0\xf0\x00\xfe\x00"];
		INInteraction *interaction = make_interaction();
		printf("vpn %s, endpoint %s, tap %d\n", proto.serverAddress.UTF8String,
		    endpoint.hostname.UTF8String, (int)make_tap());
		printf("activity %s, mac %d, interaction %ld\n", activity.activityType.UTF8String,
		    mac != nil, (long)interaction.direction);
		(void)[Tunnel new];
	}
	return 0;
}
