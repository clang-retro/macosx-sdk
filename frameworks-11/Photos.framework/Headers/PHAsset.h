/*
 * PHAsset.h: an image, a video or a Live Photo of the library.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Photos documentation.
 */
#import <Photos/PHObject.h>

@class CLLocation, PHAssetCollection, PHFetchOptions, PHFetchResult;

@interface PHAsset : PHObject
@property (nonatomic, assign, readonly) PHAssetMediaType mediaType;
@property (nonatomic, assign, readonly) PHAssetMediaSubtype mediaSubtypes;
@property (nonatomic, assign, readonly) NSUInteger pixelWidth;
@property (nonatomic, assign, readonly) NSUInteger pixelHeight;
@property (nonatomic, strong, readonly) NSDate *creationDate;
@property (nonatomic, strong, readonly) NSDate *modificationDate;
@property (nonatomic, strong, readonly) CLLocation *location;
@property (nonatomic, assign, readonly) NSTimeInterval duration;
@property (nonatomic, assign, readonly, getter=isHidden) BOOL hidden;
@property (nonatomic, assign, readonly, getter=isFavorite) BOOL favorite;
@property (nonatomic, strong, readonly) NSString *burstIdentifier;
@property (nonatomic, assign, readonly) BOOL representsBurst;
@property (nonatomic, assign, readonly) PHAssetSourceType sourceType;
- (BOOL)canPerformEditOperation:(PHCollectionEditOperation)editOperation;
+ (PHFetchResult *)fetchAssetsInAssetCollection:(PHAssetCollection *)assetCollection
		options:(PHFetchOptions *)options;
+ (PHFetchResult *)fetchAssetsWithLocalIdentifiers:(NSArray *)identifiers
		options:(PHFetchOptions *)options;
+ (PHFetchResult *)fetchAssetsWithMediaType:(PHAssetMediaType)mediaType
		options:(PHFetchOptions *)options;
+ (PHFetchResult *)fetchAssetsWithOptions:(PHFetchOptions *)options;
+ (PHFetchResult *)fetchAssetsWithBurstIdentifier:(NSString *)burstIdentifier
		options:(PHFetchOptions *)options;
@end
