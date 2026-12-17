/*
 * AVPlayerView.h: a view that shows the visual contents of a player
 * and the standard playback controls (macOS 10.9 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVKit documentation.
 */
#import <AVKit/AVKitDefines.h>
#import <AVFoundation/AVFoundation.h>

/* The style of the playback controls. */
enum {
	AVPlayerViewControlsStyleNone = 0,
	AVPlayerViewControlsStyleInline = 1,
	AVPlayerViewControlsStyleFloating = 2,
	AVPlayerViewControlsStyleMinimal = 3,
	AVPlayerViewControlsStyleDefault = AVPlayerViewControlsStyleInline
};
typedef NSInteger AVPlayerViewControlsStyle;

/* The result of a trim operation. */
enum {
	AVPlayerViewTrimOKButton = 0,
	AVPlayerViewTrimCancelButton = 1
};
typedef NSInteger AVPlayerViewTrimResult;

@protocol AVPlayerViewPictureInPictureDelegate;

/* A view that shows a player and its controls. */
@interface AVPlayerView : NSView
@property (retain) AVPlayer *player;
@property AVPlayerViewControlsStyle controlsStyle;
@property (copy) NSString *videoGravity;
@property (readonly, getter=isReadyForDisplay) BOOL readyForDisplay;
@property (readonly) NSRect videoBounds;
@property (readonly) NSView *contentOverlayView;
@property BOOL showsFrameSteppingButtons;
@property BOOL showsSharingServiceButton;
@property (retain) NSMenu *actionPopUpButtonMenu;
@property BOOL showsFullScreenToggleButton;
@property BOOL showsTimecodes;
@property BOOL updatesNowPlayingInfoCenter;
@property BOOL allowsPictureInPicturePlayback;
@property (assign) id <AVPlayerViewPictureInPictureDelegate> pictureInPictureDelegate;
@property (readonly) BOOL canBeginTrimming;
- (void)beginTrimmingWithCompletionHandler:(void (^)(AVPlayerViewTrimResult result))handler;
- (void)flashChapterNumber:(NSUInteger)chapterNumber chapterTitle:(NSString *)chapterTitle;
@end

/* The methods that tell when picture in picture starts and stops. */
@protocol AVPlayerViewPictureInPictureDelegate <NSObject>
@optional
- (void)playerViewWillStartPictureInPicture:(AVPlayerView *)playerView;
- (void)playerViewDidStartPictureInPicture:(AVPlayerView *)playerView;
- (void)playerViewWillStopPictureInPicture:(AVPlayerView *)playerView;
- (void)playerViewDidStopPictureInPicture:(AVPlayerView *)playerView;
- (BOOL)playerViewShouldAutomaticallyDismissAtPictureInPictureStart:(AVPlayerView *)playerView;
- (void)playerView:(AVPlayerView *)playerView failedToStartPictureInPictureWithError:(NSError *)error;
- (void)playerView:(AVPlayerView *)playerView
		restoreUserInterfaceForPictureInPictureStopWithCompletionHandler:(void (^)(BOOL restored))completionHandler;
@end
