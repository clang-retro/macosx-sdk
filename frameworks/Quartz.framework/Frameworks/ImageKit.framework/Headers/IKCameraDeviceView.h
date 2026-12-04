/*
 * IKCameraDeviceView.h: a view that shows the items of a camera and
 * downloads them (Mac OS X 10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Kit documentation.
 */
#import <AppKit/AppKit.h>
#import <ImageCaptureCore/ImageCaptureCore.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@class IKCameraDeviceView;

/* The display modes of the view. */
enum {
	IKCameraDeviceViewDisplayModeTable = 0,
	IKCameraDeviceViewDisplayModeIcon = 1
};
typedef NSInteger IKCameraDeviceViewDisplayMode;

/* The transfer modes of the view. */
enum {
	IKCameraDeviceViewTransferModeFileBased = 0,
	IKCameraDeviceViewTransferModeMemoryBased = 1
};
typedef NSInteger IKCameraDeviceViewTransferMode;

/* The messages that the delegate of the view gets. */
@protocol IKCameraDeviceViewDelegate <NSObject>
@optional
- (void)cameraDeviceViewSelectionDidChange:(IKCameraDeviceView *)cameraDeviceView;
- (void)cameraDeviceView:(IKCameraDeviceView *)cameraDeviceView didDownloadFile:(ICCameraFile *)file
    location:(NSURL *)url fileData:(NSData *)data error:(NSError *)error;
- (void)cameraDeviceView:(IKCameraDeviceView *)cameraDeviceView didEncounterError:(NSError *)error;
@end

/* The camera device view. Do not make a subclass of it on i386. */
@interface IKCameraDeviceView : NSView {
	void *_retro_IKCameraDeviceView_reserved[4];
}
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (ICCameraDevice *)cameraDevice;
- (void)setCameraDevice:(ICCameraDevice *)cameraDevice;
- (IKCameraDeviceViewDisplayMode)mode;
- (void)setMode:(IKCameraDeviceViewDisplayMode)mode;
- (BOOL)hasDisplayModeTable;
- (void)setHasDisplayModeTable:(BOOL)flag;
- (BOOL)hasDisplayModeIcon;
- (void)setHasDisplayModeIcon:(BOOL)flag;
- (NSString *)downloadAllControlLabel;
- (void)setDownloadAllControlLabel:(NSString *)label;
- (NSString *)downloadSelectedControlLabel;
- (void)setDownloadSelectedControlLabel:(NSString *)label;
- (NSUInteger)iconSize;
- (void)setIconSize:(NSUInteger)size;
- (IKCameraDeviceViewTransferMode)transferMode;
- (void)setTransferMode:(IKCameraDeviceViewTransferMode)mode;
- (BOOL)displaysDownloadsDirectoryControl;
- (void)setDisplaysDownloadsDirectoryControl:(BOOL)flag;
- (NSURL *)downloadsDirectory;
- (void)setDownloadsDirectory:(NSURL *)url;
- (BOOL)displaysPostProcessApplicationControl;
- (void)setDisplaysPostProcessApplicationControl:(BOOL)flag;
- (NSURL *)postProcessApplication;
- (void)setPostProcessApplication:(NSURL *)url;
- (BOOL)canRotateSelectedItemsLeft;
- (BOOL)canRotateSelectedItemsRight;
- (BOOL)canDeleteSelectedItems;
- (BOOL)canDownloadSelectedItems;
- (NSIndexSet *)selectedIndexes;
- (void)selectIndexes:(NSIndexSet *)indexes byExtendingSelection:(BOOL)extend;
- (IBAction)rotateLeft:(id)sender;
- (IBAction)rotateRight:(id)sender;
- (IBAction)deleteSelectedItems:(id)sender;
- (IBAction)downloadSelectedItems:(id)sender;
- (IBAction)downloadAllItems:(id)sender;
@end
#endif
