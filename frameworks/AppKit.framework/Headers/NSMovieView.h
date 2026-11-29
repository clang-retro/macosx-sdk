/*
 * NSMovieView.h: a view that plays a QuickTime movie.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 *
 * Use QTKit in new programs. NSMovieView is deprecated in Mac OS X 10.5.
 */
#import <AppKit/NSView.h>
#import <AppKit/NSUserInterfaceValidation.h>

@class NSMovie;

/* How a movie plays when it gets to its end. */
typedef enum {
	NSQTMovieNormalPlayback,
	NSQTMovieLoopingPlayback,
	NSQTMovieLoopingBackAndForthPlayback
} NSQTMovieLoopMode;

/* A view that shows a movie, and the controller of QuickTime. */
@interface NSMovieView : NSView <NSUserInterfaceValidations> {
@private
	void *_retro_NSMovieView_reserved[8];
}
- (void)setMovie:(NSMovie *)movie;
- (NSMovie *)movie;
- (void *)movieController;
- (NSRect)movieRect;
- (void)start:(id)sender;
- (void)stop:(id)sender;
- (BOOL)isPlaying;
- (void)gotoPosterFrame:(id)sender;
- (void)gotoBeginning:(id)sender;
- (void)gotoEnd:(id)sender;
- (void)stepForward:(id)sender;
- (void)stepBack:(id)sender;
- (void)setRate:(float)rate;
- (float)rate;
- (void)setVolume:(float)volume;
- (float)volume;
- (void)setMuted:(BOOL)mute;
- (BOOL)isMuted;
- (void)setLoopMode:(NSQTMovieLoopMode)mode;
- (NSQTMovieLoopMode)loopMode;
- (void)setPlaysSelectionOnly:(BOOL)flag;
- (BOOL)playsSelectionOnly;
- (void)setPlaysEveryFrame:(BOOL)flag;
- (BOOL)playsEveryFrame;
- (void)showController:(BOOL)show adjustingSize:(BOOL)adjustSize;
- (BOOL)isControllerVisible;
- (void)resizeWithMagnification:(float)magnification;
- (NSSize)sizeForMagnification:(float)magnification;
- (void)setEditable:(BOOL)editable;
- (BOOL)isEditable;
- (void)cut:(id)sender;
- (void)copy:(id)sender;
- (void)paste:(id)sender;
- (void)delete:(id)sender;
- (void)selectAll:(id)sender;
- (void)clear:(id)sender;
@end
