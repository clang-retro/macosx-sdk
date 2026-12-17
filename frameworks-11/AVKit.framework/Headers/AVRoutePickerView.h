/*
 * AVRoutePickerView.h: a button that lets the user pick a playback
 * route, such as an AirPlay device (macOS 10.15 SDK; class present in
 * macOS 10.14).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVKit documentation.
 */
#import <AVKit/AVKitDefines.h>

@protocol AVRoutePickerViewDelegate;

/* The parts of the route picker button that have a color. */
enum {
	AVRoutePickerViewButtonStateNormal = 0,
	AVRoutePickerViewButtonStateNormalHighlighted = 1,
	AVRoutePickerViewButtonStateActive = 2,
	AVRoutePickerViewButtonStateActiveHighlighted = 3
};
typedef NSInteger AVRoutePickerViewButtonState;

/* A view that shows the playback route picker. */
@interface AVRoutePickerView : NSView
@property (assign) id <AVRoutePickerViewDelegate> delegate;
@property (retain) AVPlayer *player;
@property BOOL isRoutePickerButtonBordered;
- (NSColor *)routePickerButtonColorForState:(AVRoutePickerViewButtonState)state;
- (void)setRoutePickerButtonColor:(NSColor *)color forState:(AVRoutePickerViewButtonState)state;
@end

/* The methods that tell when the route picker opens and closes. */
@protocol AVRoutePickerViewDelegate <NSObject>
@optional
- (void)routePickerViewWillBeginPresentingRoutes:(AVRoutePickerView *)routePickerView;
- (void)routePickerViewDidEndPresentingRoutes:(AVRoutePickerView *)routePickerView;
@end
