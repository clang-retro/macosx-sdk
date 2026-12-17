/*
 * PHPhotoLibrary.h: the shared Photos library: permission, changes and
 * change observers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Photos documentation.
 */
#import <Photos/PhotosTypes.h>

@class PHChange;

/* The state of the permission of the app. */
enum {
	PHAuthorizationStatusNotDetermined = 0,
	PHAuthorizationStatusRestricted = 1,
	PHAuthorizationStatusDenied = 2,
	PHAuthorizationStatusAuthorized = 3
};
typedef NSInteger PHAuthorizationStatus;

/* The object that gets the changes of the library. */
@protocol PHPhotoLibraryChangeObserver <NSObject>
- (void)photoLibraryDidChange:(PHChange *)changeInstance;
@end

@interface PHPhotoLibrary : NSObject
+ (PHPhotoLibrary *)sharedPhotoLibrary;
+ (PHAuthorizationStatus)authorizationStatus;
+ (void)requestAuthorization:(void (^)(PHAuthorizationStatus status))handler;
- (void)performChanges:(dispatch_block_t)changeBlock
		completionHandler:(void (^)(BOOL success, NSError *error))completionHandler;
- (BOOL)performChangesAndWait:(dispatch_block_t)changeBlock error:(NSError **)error;
- (void)registerChangeObserver:(id <PHPhotoLibraryChangeObserver>)observer;
- (void)unregisterChangeObserver:(id <PHPhotoLibraryChangeObserver>)observer;
@end

/* The error domain of Photos. */
PHOTOS_EXTERN NSString * const PHPhotosErrorDomain;
