/*
 * ICCameraDevice.h: a camera, its delegate protocols and the keys of
 * its capabilities and of the download options.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Capture Core documentation.
 */
#ifndef _IMAGECAPTURECORE_ICCAMERADEVICE_H
#define _IMAGECAPTURECORE_ICCAMERADEVICE_H

#import <ImageCaptureCore/ICDevice.h>

@class ICCameraDevice, ICCameraItem, ICCameraFile;

/* The capabilities of a camera. */
extern NSString *const ICCameraDeviceCanTakePicture;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
extern NSString *const ICCameraDeviceCanTakePictureUsingShutterReleaseOnCamera;
#endif
extern NSString *const ICCameraDeviceCanDeleteOneFile;
extern NSString *const ICCameraDeviceCanDeleteAllFiles;
extern NSString *const ICCameraDeviceCanSyncClock;
extern NSString *const ICCameraDeviceCanReceiveFile;
extern NSString *const ICCameraDeviceCanAcceptPTPCommands;

/* The keys of the options of a download. */
extern NSString *const ICDeleteAfterSuccessfulDownload;
extern NSString *const ICOverwrite;
extern NSString *const ICDownloadsDirectoryURL;
extern NSString *const ICSaveAsFilename;
extern NSString *const ICSavedFilename;
extern NSString *const ICSavedAncillaryFiles;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
extern NSString *const ICDownloadSidecarFiles;
#endif

/* The messages that the delegate of a camera gets. */
@protocol ICCameraDeviceDelegate <ICDeviceDelegate>
@optional
/* An item was added or removed. */
- (void)cameraDevice:(ICCameraDevice *)camera didAddItem:(ICCameraItem *)item;
- (void)cameraDevice:(ICCameraDevice *)camera didRemoveItem:(ICCameraItem *)item;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Items were added or removed. */
- (void)cameraDevice:(ICCameraDevice *)camera didAddItems:(NSArray *)items;
- (void)cameraDevice:(ICCameraDevice *)camera didRemoveItems:(NSArray *)items;
#endif
/* The thumbnail or the metadata of an item is available. */
- (void)cameraDevice:(ICCameraDevice *)camera didReceiveThumbnailForItem:(ICCameraItem *)item;
- (void)cameraDevice:(ICCameraDevice *)camera didReceiveMetadataForItem:(ICCameraItem *)item;
/* The capabilities of the camera changed. */
- (void)cameraDeviceDidChangeCapability:(ICCameraDevice *)camera;
/* The camera sent a PTP event. */
- (void)cameraDevice:(ICCameraDevice *)camera didReceivePTPEvent:(NSData *)eventData;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Items were renamed. */
- (void)cameraDevice:(ICCameraDevice *)camera didRenameItems:(NSArray *)items;
/* The camera is ready, and its list of items is complete. */
- (void)deviceDidBecomeReadyWithCompleteContentCatalog:(ICDevice *)device;
/* A delete of files is complete. */
- (void)cameraDevice:(ICCameraDevice *)camera didCompleteDeleteFilesWithError:(NSError *)error;
#endif
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The messages that the delegate of a download gets. */
@protocol ICCameraDeviceDownloadDelegate <NSObject>
@optional
/* The download of FILE is complete. */
- (void)didDownloadFile:(ICCameraFile *)file error:(NSError *)error options:(NSDictionary *)options
            contextInfo:(void *)contextInfo;
/* DOWNLOADEDBYTES of MAXBYTES of FILE are downloaded. */
- (void)didReceiveDownloadProgressForFile:(ICCameraFile *)file downloadedBytes:(off_t)downloadedBytes
                                 maxBytes:(off_t)maxBytes;
@end
#endif

/* A camera. */
@interface ICCameraDevice : ICDevice {
@private
	id _retro_ICCameraDevice_reserved[1];
}
/* The battery level (0 to 100), and if it is available. */
@property(readonly) NSUInteger batteryLevel;
@property(readonly) BOOL batteryLevelAvailable;
/* The top-level items and all the files of the camera. */
@property(readonly) NSArray *contents;
@property(readonly) NSArray *mediaFiles;
/* The percent of the list of items that is complete. */
@property(readonly) NSUInteger contentCatalogPercentCompleted;
/* The difference between the clock of the camera and the clock of the computer. */
@property(readonly) NSTimeInterval timeOffset;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Tell if the camera is an Apple device with restricted access. */
@property(readonly) BOOL isAccessRestrictedAppleDevice;
/* The mount point of a mass storage camera. */
@property(readonly) NSString *mountPoint;
/* Tell if tethered capture is enabled. */
@property(assign) BOOL tetheredCaptureEnabled;
#endif
/* Give the files of the type FILEUTTYPE. */
- (NSArray *)filesOfType:(NSString *)fileUTType;
/* Set the clock of the camera to the clock of the computer. */
- (void)requestSyncClock;
/* Take a picture. */
- (void)requestTakePicture;
/* Delete the files FILES, or stop a download. */
- (void)requestDeleteFiles:(NSArray *)files;
- (void)cancelDownload;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* Enable or disable tethered capture. */
- (void)requestEnableTethering;
- (void)requestDisableTethering;
/* Stop a delete. */
- (void)cancelDelete;
/* Download the file FILE. */
- (void)requestDownloadFile:(ICCameraFile *)file options:(NSDictionary *)options
           downloadDelegate:(id<ICCameraDeviceDownloadDelegate>)downloadDelegate
        didDownloadSelector:(SEL)selector contextInfo:(void *)contextInfo;
#else
/* Download the file FILE. */
- (void)requestDownloadFile:(ICCameraFile *)file options:(NSDictionary *)options
           downloadDelegate:(id)downloadDelegate
        didDownloadSelector:(SEL)selector contextInfo:(void *)contextInfo;
/* Eject or disconnect the camera. */
- (void)requestEjectOrDisconnect;
#endif
/* Upload the file at FILEURL to the camera. */
- (void)requestUploadFile:(NSURL *)fileURL options:(NSDictionary *)options uploadDelegate:(id)uploadDelegate
        didUploadSelector:(SEL)selector contextInfo:(void *)contextInfo;
/* Read LENGTH bytes at OFFSET of the file FILE. */
- (void)requestReadDataFromFile:(ICCameraFile *)file atOffset:(off_t)offset length:(off_t)length
                   readDelegate:(id)readDelegate didReadDataSelector:(SEL)selector
                    contextInfo:(void *)contextInfo;
/* Send a PTP command to the camera. */
- (void)requestSendPTPCommand:(NSData *)command outData:(NSData *)data sendCommandDelegate:(id)sendCommandDelegate
       didSendCommandSelector:(SEL)selector contextInfo:(void *)contextInfo;
@end

#endif /* _IMAGECAPTURECORE_ICCAMERADEVICE_H */
