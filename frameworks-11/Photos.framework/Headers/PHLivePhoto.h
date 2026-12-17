/*
 * PHLivePhoto.h: a Live Photo, which is a still image and a short
 * movie that the user can play (macOS 10.12 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Photos documentation.
 */
#import <Photos/PHImageManager.h>

@class NSImage;

/* The ID of a Live Photo request. */
typedef int32_t PHLivePhotoRequestID;
static const PHLivePhotoRequestID PHLivePhotoRequestIDInvalid = 0;

/* A Live Photo. */
@interface PHLivePhoto : NSObject <NSCopying, NSSecureCoding>
@property (readonly) CGSize size;
+ (PHLivePhotoRequestID)requestLivePhotoWithResourceFileURLs:(NSArray *)fileURLs
		placeholderImage:(NSImage *)image targetSize:(CGSize)targetSize
		contentMode:(PHImageContentMode)contentMode
		resultHandler:(void (^)(PHLivePhoto *livePhoto, NSDictionary *info))resultHandler;
+ (void)cancelLivePhotoRequestWithRequestID:(PHLivePhotoRequestID)requestID;
@end
