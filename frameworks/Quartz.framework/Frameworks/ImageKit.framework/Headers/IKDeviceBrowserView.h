/*
 * IKDeviceBrowserView.h: a view that shows the cameras and scanners
 * (Mac OS X 10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Kit documentation.
 */
#import <AppKit/AppKit.h>
#import <ImageCaptureCore/ImageCaptureCore.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@class IKDeviceBrowserView;

/* The display modes of the view. */
enum {
	IKDeviceBrowserViewDisplayModeTable = 0,
	IKDeviceBrowserViewDisplayModeOutline = 1,
	IKDeviceBrowserViewDisplayModeIcon = 2
};
typedef NSInteger IKDeviceBrowserViewDisplayMode;

/* The messages that the delegate of the view gets. */
@protocol IKDeviceBrowserViewDelegate <NSObject>
@required
- (void)deviceBrowserView:(IKDeviceBrowserView *)deviceBrowserView selectionDidChange:(ICDevice *)device;
@optional
- (void)deviceBrowserView:(IKDeviceBrowserView *)deviceBrowserView didEncounterError:(NSError *)error;
@end

/* The device browser view. Do not make a subclass of it on i386. */
@interface IKDeviceBrowserView : NSView {
	void *_retro_IKDeviceBrowserView_reserved[4];
}
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (BOOL)displaysLocalCameras;
- (void)setDisplaysLocalCameras:(BOOL)flag;
- (BOOL)displaysNetworkCameras;
- (void)setDisplaysNetworkCameras:(BOOL)flag;
- (BOOL)displaysLocalScanners;
- (void)setDisplaysLocalScanners:(BOOL)flag;
- (BOOL)displaysNetworkScanners;
- (void)setDisplaysNetworkScanners:(BOOL)flag;
- (IKDeviceBrowserViewDisplayMode)mode;
- (void)setMode:(IKDeviceBrowserViewDisplayMode)mode;
- (ICDevice *)selectedDevice;
@end
#endif
