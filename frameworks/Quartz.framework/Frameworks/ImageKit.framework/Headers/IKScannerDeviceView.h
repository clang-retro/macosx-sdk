/*
 * IKScannerDeviceView.h: a view that controls a scanner (Mac OS X 10.6
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Kit documentation.
 */
#import <AppKit/AppKit.h>
#import <ImageCaptureCore/ImageCaptureCore.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@class IKScannerDeviceView;

/* The transfer modes of the view. */
enum {
	IKScannerDeviceViewTransferModeFileBased = 0,
	IKScannerDeviceViewTransferModeMemoryBased = 1
};
typedef NSInteger IKScannerDeviceViewTransferMode;

/* The display modes of the view. */
enum {
	IKScannerDeviceViewDisplayModeNone = -1,
	IKScannerDeviceViewDisplayModeSimple = 0,
	IKScannerDeviceViewDisplayModeAdvanced = 1
};
typedef NSInteger IKScannerDeviceViewDisplayMode;

/* The messages that the delegate of the view gets. */
@protocol IKScannerDeviceViewDelegate <NSObject>
@optional
- (void)scannerDeviceView:(IKScannerDeviceView *)scannerDeviceView didScanToURL:(NSURL *)url
    fileData:(NSData *)data error:(NSError *)error;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (void)scannerDeviceView:(IKScannerDeviceView *)scannerDeviceView didScanToBandData:(ICScannerBandData *)data
    scanInfo:(NSDictionary *)scanInfo error:(NSError *)error;
#endif
- (void)scannerDeviceView:(IKScannerDeviceView *)scannerDeviceView didEncounterError:(NSError *)error;
@end

/* The scanner device view. Do not make a subclass of it on i386. */
@interface IKScannerDeviceView : NSView {
	void *_retro_IKScannerDeviceView_reserved[4];
}
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (ICScannerDevice *)scannerDevice;
- (void)setScannerDevice:(ICScannerDevice *)scannerDevice;
- (IKScannerDeviceViewDisplayMode)mode;
- (void)setMode:(IKScannerDeviceViewDisplayMode)mode;
- (BOOL)hasDisplayModeSimple;
- (void)setHasDisplayModeSimple:(BOOL)flag;
- (BOOL)hasDisplayModeAdvanced;
- (void)setHasDisplayModeAdvanced:(BOOL)flag;
- (IKScannerDeviceViewTransferMode)transferMode;
- (void)setTransferMode:(IKScannerDeviceViewTransferMode)mode;
- (NSString *)scanControlLabel;
- (void)setScanControlLabel:(NSString *)label;
- (NSString *)overviewControlLabel;
- (void)setOverviewControlLabel:(NSString *)label;
- (BOOL)displaysDownloadsDirectoryControl;
- (void)setDisplaysDownloadsDirectoryControl:(BOOL)flag;
- (NSURL *)downloadsDirectory;
- (void)setDownloadsDirectory:(NSURL *)url;
- (NSString *)documentName;
- (void)setDocumentName:(NSString *)name;
- (BOOL)displaysPostProcessApplicationControl;
- (void)setDisplaysPostProcessApplicationControl:(BOOL)flag;
- (NSURL *)postProcessApplication;
- (void)setPostProcessApplication:(NSURL *)url;
@end
#endif
