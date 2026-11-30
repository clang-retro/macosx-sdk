/*
 * IKImageView.h: a view that shows one image and lets the user zoom,
 * rotate, crop and edit it.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Kit documentation.
 */
#import <AppKit/AppKit.h>
#import <QuartzCore/QuartzCore.h>

/* The tool modes. */
extern NSString * const IKToolModeNone;
extern NSString * const IKToolModeMove;
extern NSString * const IKToolModeSelect;
extern NSString * const IKToolModeSelectRect;
extern NSString * const IKToolModeSelectEllipse;
extern NSString * const IKToolModeSelectLasso;
extern NSString * const IKToolModeCrop;
extern NSString * const IKToolModeRotate;
extern NSString * const IKToolModeAnnotate;

/* The overlay types. */
extern NSString * const IKOverlayTypeBackground;
extern NSString * const IKOverlayTypeImage;

@interface IKImageView : NSView
{
@private
	void *_IKimageViewPrivateData;
}
- (id)delegate;
- (void)setDelegate:(id)delegate;

/* The image. */
- (void)setImage:(CGImageRef)image imageProperties:(NSDictionary *)metaData;
- (void)setImageWithURL:(NSURL *)url;
- (CGImageRef)image;
- (NSSize)imageSize;
- (NSDictionary *)imageProperties;

/* Zoom and rotation. */
- (CGFloat)zoomFactor;
- (void)setZoomFactor:(CGFloat)zoomFactor;
- (CGFloat)rotationAngle;
- (void)setRotationAngle:(CGFloat)rotationAngle;
- (void)setRotationAngle:(CGFloat)rotationAngle centerPoint:(NSPoint)centerPoint;
- (void)rotateImageLeft:(id)sender;
- (void)rotateImageRight:(id)sender;
- (void)setImageZoomFactor:(CGFloat)zoomFactor centerPoint:(NSPoint)centerPoint;
- (void)zoomImageToRect:(NSRect)rect;
- (void)zoomImageToFit:(id)sender;
- (void)zoomImageToActualSize:(id)sender;
- (void)zoomIn:(id)sender;
- (void)zoomOut:(id)sender;
- (void)flipImageHorizontal:(id)sender;
- (void)flipImageVertical:(id)sender;
- (void)crop:(id)sender;

/* Options. */
- (NSString *)currentToolMode;
- (void)setCurrentToolMode:(NSString *)toolMode;
- (BOOL)autoresizes;
- (void)setAutoresizes:(BOOL)flag;
- (BOOL)hasHorizontalScroller;
- (void)setHasHorizontalScroller:(BOOL)flag;
- (BOOL)hasVerticalScroller;
- (void)setHasVerticalScroller:(BOOL)flag;
- (BOOL)autohidesScrollers;
- (void)setAutohidesScrollers:(BOOL)flag;
- (BOOL)supportsDragAndDrop;
- (void)setSupportsDragAndDrop:(BOOL)flag;
- (BOOL)editable;
- (void)setEditable:(BOOL)flag;
- (BOOL)doubleClickOpensImageEditPanel;
- (void)setDoubleClickOpensImageEditPanel:(BOOL)flag;
- (CIFilter *)imageCorrection;
- (void)setImageCorrection:(CIFilter *)filter;
- (NSColor *)backgroundColor;
- (void)setBackgroundColor:(NSColor *)color;

/* Overlays. */
- (void)setOverlay:(CALayer *)layer forType:(NSString *)layerType;
- (CALayer *)overlayForType:(NSString *)layerType;

/* Scroll and coordinates. */
- (void)scrollToPoint:(NSPoint)point;
- (void)scrollToRect:(NSRect)rect;
- (NSPoint)convertViewPointToImagePoint:(NSPoint)viewPoint;
- (NSRect)convertViewRectToImageRect:(NSRect)viewRect;
- (NSPoint)convertImagePointToViewPoint:(NSPoint)imagePoint;
- (NSRect)convertImageRectToViewRect:(NSRect)imageRect;
@end
