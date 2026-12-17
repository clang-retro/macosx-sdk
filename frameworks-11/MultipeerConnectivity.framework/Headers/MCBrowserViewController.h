/*
 * MCBrowserViewController.h: the standard user interface to find and
 * invite nearby peers, and the advertiser assistant.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Multipeer Connectivity documentation.
 */
#import <AppKit/AppKit.h>
#import <MultipeerConnectivity/MCNearbyService.h>

@protocol MCBrowserViewControllerDelegate, MCAdvertiserAssistantDelegate;

/* A view controller that shows nearby peers. */
@interface MCBrowserViewController : NSViewController <MCNearbyServiceBrowserDelegate>
- (instancetype)initWithServiceType:(NSString *)serviceType session:(MCSession *)session;
- (instancetype)initWithBrowser:(MCNearbyServiceBrowser *)browser session:(MCSession *)session;
@property (assign) id <MCBrowserViewControllerDelegate> delegate;
@property (readonly) MCNearbyServiceBrowser *browser;
@property (readonly) MCSession *session;
@property NSUInteger minimumNumberOfPeers;
@property NSUInteger maximumNumberOfPeers;
@end

/* The methods that tell the delegate when the user is done. */
@protocol MCBrowserViewControllerDelegate <NSObject>
- (void)browserViewControllerDidFinish:(MCBrowserViewController *)browserViewController;
- (void)browserViewControllerWasCancelled:(MCBrowserViewController *)browserViewController;
@optional
- (BOOL)browserViewController:(MCBrowserViewController *)browserViewController
		shouldPresentNearbyPeer:(MCPeerID *)peerID withDiscoveryInfo:(NSDictionary *)info;
@end

/* An object that advertises this peer and shows the invitations. */
@interface MCAdvertiserAssistant : NSObject
- (instancetype)initWithServiceType:(NSString *)serviceType discoveryInfo:(NSDictionary *)info
		session:(MCSession *)session;
- (void)start;
- (void)stop;
@property (assign) id <MCAdvertiserAssistantDelegate> delegate;
@property (readonly) MCSession *session;
@property (readonly) NSDictionary *discoveryInfo;
@property (readonly) NSString *serviceType;
@end

/* The methods that tell the delegate when an invitation shows. */
@protocol MCAdvertiserAssistantDelegate <NSObject>
@optional
- (void)advertiserAssistantWillPresentInvitation:(MCAdvertiserAssistant *)advertiserAssistant;
- (void)advertiserAssistantDidDismissInvitation:(MCAdvertiserAssistant *)advertiserAssistant;
@end
