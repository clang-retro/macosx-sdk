/*
 * QTMovieView.h: a view that shows a QuickTime movie and its controller.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published QTKit documentation.
 */
#import <AppKit/AppKit.h>
#import <QTKit/QTKitDefines.h>

@class QTMovie, CIImage;

/* The bindings of a movie view. */
QTKIT_EXTERN NSString *const QTMovieViewMovieBinding;
QTKIT_EXTERN NSString *const QTMovieViewControllerVisibleBinding;
QTKIT_EXTERN NSString *const QTMovieViewPreservesAspectRatioBinding;
QTKIT_EXTERN NSString *const QTMovieViewFillColorBinding;

/* A movie view. The size of the instance variables was not measured on
 * a real system: do not make subclasses with instance variables. */
@interface QTMovieView : NSView <NSUserInterfaceValidations> {
@private
	void *_retro_QTMovieView_reserved[8];
}
- (QTMovie *)movie;
- (void)setMovie:(QTMovie *)movie;
- (BOOL)isControllerVisible;
- (void)setControllerVisible:(BOOL)controllerVisible;
- (BOOL)isEditable;
- (void)setEditable:(BOOL)editable;
- (BOOL)preservesAspectRatio;
- (void)setPreservesAspectRatio:(BOOL)preservesAspectRatio;
- (NSColor *)fillColor;
- (void)setFillColor:(NSColor *)fillColor;
- (NSRect)movieBounds;
- (NSRect)movieControllerBounds;
- (void)setShowsResizeIndicator:(BOOL)show;
- (BOOL)isBackButtonVisible;
- (void)setBackButtonVisible:(BOOL)state;
- (BOOL)isCustomButtonVisible;
- (void)setCustomButtonVisible:(BOOL)state;
- (BOOL)isHotSpotButtonVisible;
- (void)setHotSpotButtonVisible:(BOOL)state;
- (BOOL)areStepButtonsVisible;
- (void)setStepButtonsVisible:(BOOL)state;
- (BOOL)isTranslateButtonVisible;
- (void)setTranslateButtonVisible:(BOOL)state;
- (BOOL)isVolumeButtonVisible;
- (void)setVolumeButtonVisible:(BOOL)state;
- (BOOL)areZoomButtonsVisible;
- (void)setZoomButtonsVisible:(BOOL)state;
- (id)delegate;
- (void)setDelegate:(id)delegate;

/* The actions of a movie view. */
- (IBAction)play:(id)sender;
- (IBAction)pause:(id)sender;
- (IBAction)gotoBeginning:(id)sender;
- (IBAction)gotoEnd:(id)sender;
- (IBAction)gotoNextSelectionPoint:(id)sender;
- (IBAction)gotoPreviousSelectionPoint:(id)sender;
- (IBAction)gotoPosterFrame:(id)sender;
- (IBAction)stepForward:(id)sender;
- (IBAction)stepBackward:(id)sender;
- (IBAction)cut:(id)sender;
- (IBAction)copy:(id)sender;
- (IBAction)paste:(id)sender;
- (IBAction)selectAll:(id)sender;
- (IBAction)selectNone:(id)sender;
- (IBAction)delete:(id)sender;
- (IBAction)add:(id)sender;
- (IBAction)addScaled:(id)sender;
- (IBAction)replace:(id)sender;
- (IBAction)trim:(id)sender;
@end

/* The methods of the delegate of a movie view. */
@interface NSObject (QTMovieViewDelegate)
- (CIImage *)view:(QTMovieView *)view willDisplayImage:(CIImage *)image;
@end
