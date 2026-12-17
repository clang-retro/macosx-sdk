/*
 * PhotosTypes.h: the common types and the linkage macro of Photos.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Photos documentation.
 */
#ifndef PhotosTypes_h
#define PhotosTypes_h

#import <Foundation/Foundation.h>
#import <ApplicationServices/ApplicationServices.h>

#ifdef __cplusplus
#define PHOTOS_EXTERN extern "C"
#else
#define PHOTOS_EXTERN extern
#endif

/* The kind of the media of an asset. */
enum {
	PHAssetMediaTypeUnknown = 0,
	PHAssetMediaTypeImage = 1,
	PHAssetMediaTypeVideo = 2,
	PHAssetMediaTypeAudio = 3
};
typedef NSInteger PHAssetMediaType;

/* The subtypes of the media of an asset. */
enum {
	PHAssetMediaSubtypeNone = 0,
	PHAssetMediaSubtypePhotoPanorama = (1UL << 0),
	PHAssetMediaSubtypePhotoHDR = (1UL << 1),
	PHAssetMediaSubtypePhotoScreenshot = (1UL << 2),
	PHAssetMediaSubtypePhotoLive = (1UL << 3),
	PHAssetMediaSubtypePhotoDepthEffect = (1UL << 4),
	PHAssetMediaSubtypeVideoStreamed = (1UL << 16),
	PHAssetMediaSubtypeVideoHighFrameRate = (1UL << 17),
	PHAssetMediaSubtypeVideoTimelapse = (1UL << 18)
};
typedef NSUInteger PHAssetMediaSubtype;

/* How the user made an asset visible in the library. */
enum {
	PHAssetSourceTypeNone = 0,
	PHAssetSourceTypeUserLibrary = (1UL << 0),
	PHAssetSourceTypeCloudShared = (1UL << 1),
	PHAssetSourceTypeiTunesSynced = (1UL << 2)
};
typedef NSUInteger PHAssetSourceType;

/* The kind of a collection of assets. */
enum {
	PHAssetCollectionTypeAlbum = 1,
	PHAssetCollectionTypeSmartAlbum = 2,
	PHAssetCollectionTypeMoment = 3
};
typedef NSInteger PHAssetCollectionType;

/* The subtypes of a collection of assets. */
enum {
	PHAssetCollectionSubtypeAlbumRegular = 2,
	PHAssetCollectionSubtypeAlbumSyncedEvent = 3,
	PHAssetCollectionSubtypeAlbumSyncedFaces = 4,
	PHAssetCollectionSubtypeAlbumSyncedAlbum = 5,
	PHAssetCollectionSubtypeAlbumImported = 6,
	PHAssetCollectionSubtypeAlbumMyPhotoStream = 100,
	PHAssetCollectionSubtypeAlbumCloudShared = 101,
	PHAssetCollectionSubtypeSmartAlbumGeneric = 200,
	PHAssetCollectionSubtypeSmartAlbumPanoramas = 201,
	PHAssetCollectionSubtypeSmartAlbumVideos = 202,
	PHAssetCollectionSubtypeSmartAlbumFavorites = 203,
	PHAssetCollectionSubtypeSmartAlbumTimelapses = 204,
	PHAssetCollectionSubtypeSmartAlbumAllHidden = 205,
	PHAssetCollectionSubtypeSmartAlbumRecentlyAdded = 206,
	PHAssetCollectionSubtypeSmartAlbumBursts = 207,
	PHAssetCollectionSubtypeSmartAlbumSlomoVideos = 208,
	PHAssetCollectionSubtypeSmartAlbumUserLibrary = 209,
	PHAssetCollectionSubtypeSmartAlbumSelfPortraits = 210,
	PHAssetCollectionSubtypeSmartAlbumScreenshots = 211,
	PHAssetCollectionSubtypeSmartAlbumDepthEffect = 212,
	PHAssetCollectionSubtypeSmartAlbumLivePhotos = 213,
	PHAssetCollectionSubtypeSmartAlbumAnimated = 214,
	PHAssetCollectionSubtypeSmartAlbumLongExposures = 215,
	PHAssetCollectionSubtypeAny = 0x7FFFFFFF
};
typedef NSInteger PHAssetCollectionSubtype;

/* The kind of a list of collections. */
enum {
	PHCollectionListTypeMomentList = 1,
	PHCollectionListTypeFolder = 2,
	PHCollectionListTypeSmartFolder = 3
};
typedef NSInteger PHCollectionListType;

/* The subtypes of a list of collections. */
enum {
	PHCollectionListSubtypeMomentListCluster = 1,
	PHCollectionListSubtypeMomentListYear = 2,
	PHCollectionListSubtypeRegularFolder = 100,
	PHCollectionListSubtypeSmartFolderEvents = 200,
	PHCollectionListSubtypeSmartFolderFaces = 201,
	PHCollectionListSubtypeAny = 0x7FFFFFFF
};
typedef NSInteger PHCollectionListSubtype;

/* The changes that the user can do to an asset or a collection. */
enum {
	PHCollectionEditOperationDeleteContent = 1,
	PHCollectionEditOperationRemoveContent = 2,
	PHCollectionEditOperationAddContent = 3,
	PHCollectionEditOperationCreateContent = 4,
	PHCollectionEditOperationRearrangeContent = 5,
	PHCollectionEditOperationDelete = 6,
	PHCollectionEditOperationRename = 7
};
typedef NSInteger PHCollectionEditOperation;

#endif
