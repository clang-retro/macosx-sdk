/*
 * PHImageManager.h: get images, image data and videos of assets.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Photos documentation.
 */
#import <Photos/PhotosTypes.h>

@class AVAsset, AVPlayerItem, NSImage, PHAsset;

/* How an image fits in the target size. */
enum {
	PHImageContentModeAspectFit = 0,
	PHImageContentModeAspectFill = 1,
	PHImageContentModeDefault = PHImageContentModeAspectFit
};
typedef NSInteger PHImageContentMode;

/* The version of an asset to get. */
enum {
	PHImageRequestOptionsVersionCurrent = 0,
	PHImageRequestOptionsVersionUnadjusted = 1,
	PHImageRequestOptionsVersionOriginal = 2
};
typedef NSInteger PHImageRequestOptionsVersion;

/* The quality and speed of an image request. */
enum {
	PHImageRequestOptionsDeliveryModeOpportunistic = 0,
	PHImageRequestOptionsDeliveryModeHighQualityFormat = 1,
	PHImageRequestOptionsDeliveryModeFastFormat = 2
};
typedef NSInteger PHImageRequestOptionsDeliveryMode;

/* How the manager resizes an image. */
enum {
	PHImageRequestOptionsResizeModeNone = 0,
	PHImageRequestOptionsResizeModeFast = 1,
	PHImageRequestOptionsResizeModeExact = 2
};
typedef NSInteger PHImageRequestOptionsResizeMode;

/* The identifier of a request. */
typedef int32_t PHImageRequestID;
#define PHInvalidImageRequestID ((PHImageRequestID)0)

/* The block that gets the download progress of an asset from iCloud. */
typedef void (^PHAssetImageProgressHandler)(double progress, NSError *error, BOOL *stop,
	NSDictionary *info);

@interface PHImageRequestOptions : NSObject <NSCopying>
@property (nonatomic, assign) PHImageRequestOptionsVersion version;
@property (nonatomic, assign) PHImageRequestOptionsDeliveryMode deliveryMode;
@property (nonatomic, assign) PHImageRequestOptionsResizeMode resizeMode;
@property (nonatomic, assign) CGRect normalizedCropRect;
@property (nonatomic, assign, getter=isNetworkAccessAllowed) BOOL networkAccessAllowed;
@property (nonatomic, assign, getter=isSynchronous) BOOL synchronous;
@property (nonatomic, copy) PHAssetImageProgressHandler progressHandler;
@end

/* The largest size of an image of an asset. */
PHOTOS_EXTERN CGSize const PHImageManagerMaximumSize;

/* The keys of the info dictionary of a result. */
PHOTOS_EXTERN NSString * const PHImageResultIsInCloudKey;
PHOTOS_EXTERN NSString * const PHImageResultIsDegradedKey;
PHOTOS_EXTERN NSString * const PHImageResultRequestIDKey;
PHOTOS_EXTERN NSString * const PHImageCancelledKey;
PHOTOS_EXTERN NSString * const PHImageErrorKey;

@interface PHImageManager : NSObject
+ (PHImageManager *)defaultManager;
- (PHImageRequestID)requestImageForAsset:(PHAsset *)asset targetSize:(CGSize)targetSize
		contentMode:(PHImageContentMode)contentMode options:(PHImageRequestOptions *)options
		resultHandler:(void (^)(NSImage *result, NSDictionary *info))resultHandler;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101200
/* CGImagePropertyOrientation is in the ImageIO headers of 10.12 and later. */
- (PHImageRequestID)requestImageDataForAsset:(PHAsset *)asset options:(PHImageRequestOptions *)options
		resultHandler:(void (^)(NSData *imageData, NSString *dataUTI, CGImagePropertyOrientation orientation,
			NSDictionary *info))resultHandler;
#endif
- (void)cancelImageRequest:(PHImageRequestID)requestID;
@end
