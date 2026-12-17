/*
 * extensions.m: use the clean-room headers of Finder Sync, Ad Support,
 * AppleScriptObjC, Multipeer Connectivity, Safari Services,
 * Notification Center, Business Chat, iTunes Library, Media Library,
 * CryptoTokenKit, Media Accessibility and Video Subscriber Account of
 * the macOS 11 sysroot, and NSProgress. The program
 * makes one object of each framework and prints a short report.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <FinderSync/FinderSync.h>
#import <AdSupport/AdSupport.h>
#import <AppleScriptObjC/AppleScriptObjC.h>
#import <MultipeerConnectivity/MultipeerConnectivity.h>
#import <SafariServices/SafariServices.h>
#import <NotificationCenter/NotificationCenter.h>
#import <BusinessChat/BusinessChat.h>
#import <iTunesLibrary/iTunesLibrary.h>
#import <MediaLibrary/MediaLibrary.h>
#import <CryptoTokenKit/CryptoTokenKit.h>
#import <MediaAccessibility/MediaAccessibility.h>
#import <VideoSubscriberAccount/VideoSubscriberAccount.h>
#include <stdio.h>

/* A Finder Sync extension that gives one menu item. */
@interface SyncExtension : FIFinderSync
@end

@implementation SyncExtension
/* Give the menu for the menu kind that the Finder asks for. */
- (NSMenu *)menuForMenuKind:(FIMenuKind)menuKind
{
	NSMenu *menu = [[NSMenu alloc] initWithTitle:@""];
	if (menuKind == FIMenuKindContextualMenuForItems)
		[menu addItemWithTitle:@"Sync now" action:NULL keyEquivalent:@""];
	return menu;
}
@end

/* A widget view controller that reports no new data. */
@interface Widget : NSViewController <NCWidgetProviding>
@end

@implementation Widget
/* Tell Notification Center that the widget has no new data. */
- (void)widgetPerformUpdateWithCompletionHandler:(void (^)(NCUpdateResult result))completionHandler
{
	completionHandler(NCUpdateResultNoData);
}
@end

/* Parse a BER-TLV record and return its tag. */
static unsigned long long parse_tlv(void)
{
	const uint8_t bytes[] = { 0x5a, 0x02, 0x12, 0x34 };
	TKTLVRecord *record = [TKBERTLVRecord recordFromData:[NSData dataWithBytes:bytes
	    length:sizeof bytes]];
	return record.tag;
}

int main(void)
{
	@autoreleasepool {
		NSProgress *progress = [NSProgress progressWithTotalUnitCount:4];
		progress.completedUnitCount = 1;
		MCPeerID *peer = [[MCPeerID alloc] initWithDisplayName:@"retro"];
		MCSession *session = [[MCSession alloc] initWithPeer:peer
		    securityIdentity:nil encryptionPreference:MCEncryptionRequired];
		SyncExtension *sync = [SyncExtension new];
		NSMenu *menu = [sync menuForMenuKind:FIMenuKindContextualMenuForItems];
		NSDictionary *options = @{ MLMediaLoadSourceTypesKey : @(MLMediaTypeImage) };
		MLMediaLibrary *media = [[MLMediaLibrary alloc] initWithOptions:options];
		NSError *error = nil;
		ITLibrary *library = [ITLibrary libraryWithAPIVersion:@"1.0" error:&error];
		[SFContentBlockerManager reloadContentBlockerWithIdentifier:@"org.example.blocker"
		    completionHandler:^(NSError *e) { (void)e; }];
		NSUUID *ad = [ASIdentifierManager sharedManager].advertisingIdentifier;
		[[NSBundle mainBundle] loadAppleScriptObjectiveCScripts];
		BCChatButton *chat = [[BCChatButton alloc] initWithStyle:BCChatButtonStyleLight];
		printf("progress %.2f, peers %lu, menu items %ld, tag 0x%llx\n",
		    progress.fractionCompleted, (unsigned long)session.connectedPeers.count,
		    (long)menu.numberOfItems, parse_tlv());
		MACaptionAppearanceDisplayType captions =
		    MACaptionAppearanceGetDisplayType(kMACaptionAppearanceDomainUser);
		VSAccountMetadataRequest *request = [VSAccountMetadataRequest new];
		request.includeAccountProviderIdentifier = YES;
		printf("media %d, library %d, ad %d, chat %d, captions %ld, request %d\n",
		    media != nil, library != nil, ad != nil, chat != nil, (long)captions,
		    (int)request.includeAccountProviderIdentifier);
		(void)[Widget new];
	}
	return 0;
}
