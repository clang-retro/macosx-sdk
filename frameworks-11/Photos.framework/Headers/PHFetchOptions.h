/*
 * PHFetchOptions.h: the filter, the order and the limit of a fetch.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Photos documentation.
 */
#import <Photos/PhotosTypes.h>

@interface PHFetchOptions : NSObject <NSCopying>
@property (nonatomic, strong) NSPredicate *predicate;
@property (nonatomic, strong) NSArray *sortDescriptors;
@property (nonatomic, assign) BOOL includeHiddenAssets;
@property (nonatomic, assign) BOOL includeAllBurstAssets;
@property (nonatomic, assign) PHAssetSourceType includeAssetSourceTypes;
@property (nonatomic, assign, readwrite) NSUInteger fetchLimit;
@property (nonatomic, assign) BOOL wantsIncrementalChangeDetails;
@end
