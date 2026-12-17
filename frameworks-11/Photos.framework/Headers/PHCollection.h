/*
 * PHCollection.h: the collections of assets (albums and moments) and
 * the lists of collections (folders).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Photos documentation.
 */
#import <Photos/PHObject.h>

@class PHAsset, PHFetchOptions, PHFetchResult;

@interface PHCollection : PHObject
@property (nonatomic, assign, readonly) BOOL canContainAssets;
@property (nonatomic, assign, readonly) BOOL canContainCollections;
@property (nonatomic, strong, readonly) NSString *localizedTitle;
- (BOOL)canPerformEditOperation:(PHCollectionEditOperation)anOperation;
+ (PHFetchResult *)fetchTopLevelUserCollectionsWithOptions:(PHFetchOptions *)options;
@end

@interface PHAssetCollection : PHCollection
@property (nonatomic, assign, readonly) PHAssetCollectionType assetCollectionType;
@property (nonatomic, assign, readonly) PHAssetCollectionSubtype assetCollectionSubtype;
@property (nonatomic, assign, readonly) NSUInteger estimatedAssetCount;
@property (nonatomic, strong, readonly) NSDate *startDate;
@property (nonatomic, strong, readonly) NSDate *endDate;
@property (nonatomic, strong, readonly) NSArray *localizedLocationNames;
+ (PHFetchResult *)fetchAssetCollectionsWithLocalIdentifiers:(NSArray *)identifiers
		options:(PHFetchOptions *)options;
+ (PHFetchResult *)fetchAssetCollectionsWithType:(PHAssetCollectionType)type
		subtype:(PHAssetCollectionSubtype)subtype options:(PHFetchOptions *)options;
+ (PHFetchResult *)fetchAssetCollectionsContainingAsset:(PHAsset *)asset
		withType:(PHAssetCollectionType)type options:(PHFetchOptions *)options;
@end

@interface PHCollectionList : PHCollection
@property (nonatomic, assign, readonly) PHCollectionListType collectionListType;
@property (nonatomic, assign, readonly) PHCollectionListSubtype collectionListSubtype;
@property (nonatomic, strong, readonly) NSDate *startDate;
@property (nonatomic, strong, readonly) NSDate *endDate;
+ (PHFetchResult *)fetchCollectionListsWithType:(PHCollectionListType)collectionListType
		subtype:(PHCollectionListSubtype)subtype options:(PHFetchOptions *)options;
+ (PHFetchResult *)fetchCollectionListsWithLocalIdentifiers:(NSArray *)identifiers
		options:(PHFetchOptions *)options;
@end
