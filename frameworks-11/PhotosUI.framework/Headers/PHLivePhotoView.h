/*
 * PHLivePhotoView.h: a view that shows and plays a Live Photo (macOS
 * 10.12 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Photos UI documentation.
 */
#import <AppKit/AppKit.h>
#import <Photos/Photos.h>

@protocol PHLivePhotoViewDelegate;

/* The style of Live Photo playback. */
enum {
	PHLivePhotoViewPlaybackStyleUndefined = 0,
	PHLivePhotoViewPlaybackStyleFull = 1,
	PHLivePhotoViewPlaybackStyleHint = 2
};
typedef NSInteger PHLivePhotoViewPlaybackStyle;

/* How the view fits the Live Photo in its bounds. */
enum {
	PHLivePhotoViewContentModeAspectFit = 0,
	PHLivePhotoViewContentModeAspectFill = 1
};
typedef NSInteger PHLivePhotoViewContentMode;

/* A view that plays a Live Photo. */
@interface PHLivePhotoView : NSView
+ (NSImage *)livePhotoBadgeImage;
@property (assign) id <PHLivePhotoViewDelegate> delegate;
@property (retain) PHLivePhoto *livePhoto;
@property PHLivePhotoViewContentMode contentMode;
@property (getter=isMuted) BOOL muted;
- (void)startPlaybackWithStyle:(PHLivePhotoViewPlaybackStyle)playbackStyle;
- (void)stopPlayback;
- (void)stopPlaybackAnimated:(BOOL)animated;
@end

/* The methods that tell the delegate when playback starts and ends. */
@protocol PHLivePhotoViewDelegate <NSObject>
@optional
- (void)livePhotoView:(PHLivePhotoView *)livePhotoView
		willBeginPlaybackWithStyle:(PHLivePhotoViewPlaybackStyle)playbackStyle;
- (void)livePhotoView:(PHLivePhotoView *)livePhotoView
		didEndPlaybackWithStyle:(PHLivePhotoViewPlaybackStyle)playbackStyle;
@end
