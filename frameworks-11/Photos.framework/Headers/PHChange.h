/*
 * PHChange.h: the changes of the library and of fetch results.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Photos documentation.
 */
#import <Photos/PhotosTypes.h>

@class PHFetchResult, PHObject, PHObjectChangeDetails, PHFetchResultChangeDetails;

@interface PHChange : NSObject
- (PHObjectChangeDetails *)changeDetailsForObject:(PHObject *)object;
- (PHFetchResultChangeDetails *)changeDetailsForFetchResult:(PHFetchResult *)object;
@end

@interface PHObjectChangeDetails : NSObject
@property (atomic, strong, readonly) id objectBeforeChanges;
@property (atomic, strong, readonly) id objectAfterChanges;
@property (atomic, readonly) BOOL assetContentChanged;
@property (atomic, readonly) BOOL objectWasDeleted;
@end

@interface PHFetchResultChangeDetails : NSObject
@property (atomic, strong, readonly) PHFetchResult *fetchResultBeforeChanges;
@property (atomic, strong, readonly) PHFetchResult *fetchResultAfterChanges;
@property (atomic, readonly) BOOL hasIncrementalChanges;
@property (atomic, strong, readonly) NSIndexSet *removedIndexes;
@property (atomic, strong, readonly) NSArray *removedObjects;
@property (atomic, strong, readonly) NSIndexSet *insertedIndexes;
@property (atomic, strong, readonly) NSArray *insertedObjects;
@property (atomic, strong, readonly) NSIndexSet *changedIndexes;
@property (atomic, strong, readonly) NSArray *changedObjects;
@property (atomic, readonly) BOOL hasMoves;
- (void)enumerateMovesWithBlock:(void (^)(NSUInteger fromIndex, NSUInteger toIndex))handler;
+ (instancetype)changeDetailsFromFetchResult:(PHFetchResult *)fromResult
		toFetchResult:(PHFetchResult *)toResult changedObjects:(NSArray *)changedObjects;
@end
