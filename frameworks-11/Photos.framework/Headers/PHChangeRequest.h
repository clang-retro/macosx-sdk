/*
 * PHChangeRequest.h: the requests that make, change and delete assets
 * and collections, in a change block of the library.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Photos documentation.
 */
#import <Photos/PHObject.h>

@class CLLocation, NSImage, PHAsset, PHAssetCollection, PHCollectionList, PHContentEditingOutput,
       PHFetchResult;

@interface PHAssetChangeRequest : NSObject
+ (instancetype)creationRequestForAssetFromImage:(NSImage *)image;
+ (instancetype)creationRequestForAssetFromImageAtFileURL:(NSURL *)fileURL;
+ (instancetype)creationRequestForAssetFromVideoAtFileURL:(NSURL *)fileURL;
@property (nonatomic, strong, readonly) PHObjectPlaceholder *placeholderForCreatedAsset;
+ (void)deleteAssets:(id <NSFastEnumeration>)assets;
+ (instancetype)changeRequestForAsset:(PHAsset *)asset;
@property (nonatomic, strong) NSDate *creationDate;
@property (nonatomic, strong) CLLocation *location;
@property (nonatomic, assign, getter=isFavorite) BOOL favorite;
@property (nonatomic, assign, getter=isHidden) BOOL hidden;
@property (nonatomic, strong) PHContentEditingOutput *contentEditingOutput;
- (void)revertAssetContentToOriginal;
@end

@interface PHAssetCollectionChangeRequest : NSObject
+ (instancetype)creationRequestForAssetCollectionWithTitle:(NSString *)title;
@property (nonatomic, strong, readonly) PHObjectPlaceholder *placeholderForCreatedAssetCollection;
+ (void)deleteAssetCollections:(id <NSFastEnumeration>)assetCollections;
+ (instancetype)changeRequestForAssetCollection:(PHAssetCollection *)assetCollection;
@property (nonatomic, strong) NSString *title;
- (void)addAssets:(id <NSFastEnumeration>)assets;
- (void)insertAssets:(id <NSFastEnumeration>)assets atIndexes:(NSIndexSet *)indexes;
- (void)removeAssets:(id <NSFastEnumeration>)assets;
- (void)removeAssetsAtIndexes:(NSIndexSet *)indexes;
@end

@interface PHCollectionListChangeRequest : NSObject
+ (instancetype)creationRequestForCollectionListWithTitle:(NSString *)title;
@property (nonatomic, strong, readonly) PHObjectPlaceholder *placeholderForCreatedCollectionList;
+ (void)deleteCollectionLists:(id <NSFastEnumeration>)collectionLists;
+ (instancetype)changeRequestForCollectionList:(PHCollectionList *)collectionList;
@property (nonatomic, strong) NSString *title;
- (void)addChildCollections:(id <NSFastEnumeration>)collections;
- (void)removeChildCollections:(id <NSFastEnumeration>)collections;
@end
