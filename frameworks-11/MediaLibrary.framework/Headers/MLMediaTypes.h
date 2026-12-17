/*
 * MLMediaTypes.h: the linkage macro, the media types and the keys of
 * Media Library.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Media Library documentation.
 */
#ifndef MLMediaTypes_h
#define MLMediaTypes_h

#import <Foundation/Foundation.h>

#ifdef __cplusplus
#define ML_EXPORT extern "C"
#else
#define ML_EXPORT extern
#endif

/* The kinds of media that a library loads. */
enum {
	MLMediaTypeAudio = 1 << 0,
	MLMediaTypeImage = 1 << 1,
	MLMediaTypeMovie = 1 << 2
};
typedef NSUInteger MLMediaType;

/* The sources and the options of a library. */
ML_EXPORT NSString * const MLApertureAllPhotosTypeIdentifier;
ML_EXPORT NSString * const MLApertureAllProjectsTypeIdentifier;
ML_EXPORT NSString * const MLApertureFacebookAlbumTypeIdentifier;
ML_EXPORT NSString * const MLApertureFacebookGroupTypeIdentifier;
ML_EXPORT NSString * const MLApertureFacesAlbumTypeIdentifier;
ML_EXPORT NSString * const MLApertureFlaggedTypeIdentifier;
ML_EXPORT NSString * const MLApertureFlickrAlbumTypeIdentifier;
ML_EXPORT NSString * const MLApertureFlickrGroupTypeIdentifier;
ML_EXPORT NSString * const MLApertureFolderAlbumTypeIdentifier;
ML_EXPORT NSString * const MLApertureLastImportAlbumTypeIdentifier;
ML_EXPORT NSString * const MLApertureLastNMonthsAlbumTypeIdentifier;
ML_EXPORT NSString * const MLApertureLastViewedEventAlbumTypeIdentifier;
ML_EXPORT NSString * const MLApertureLightTableTypeIdentifier;
ML_EXPORT NSString * const MLAperturePhotoStreamAlbumTypeIdentifier;
ML_EXPORT NSString * const MLAperturePlacesAlbumTypeIdentifier;
ML_EXPORT NSString * const MLAperturePlacesCityAlbumTypeIdentifier;
ML_EXPORT NSString * const MLAperturePlacesCountryAlbumTypeIdentifier;
ML_EXPORT NSString * const MLAperturePlacesPointOfInterestAlbumTypeIdentifier;
ML_EXPORT NSString * const MLAperturePlacesProvinceAlbumTypeIdentifier;
ML_EXPORT NSString * const MLApertureProjectAlbumTypeIdentifier;
ML_EXPORT NSString * const MLApertureProjectFolderAlbumTypeIdentifier;
ML_EXPORT NSString * const MLApertureRootGroupTypeIdentifier;
ML_EXPORT NSString * const MLApertureSlideShowTypeIdentifier;
ML_EXPORT NSString * const MLApertureSmugMugAlbumTypeIdentifier;
ML_EXPORT NSString * const MLApertureSmugMugGroupTypeIdentifier;
ML_EXPORT NSString * const MLApertureUserAlbumTypeIdentifier;
ML_EXPORT NSString * const MLApertureUserSmartAlbumTypeIdentifier;
ML_EXPORT NSString * const MLFinalCutEventCalendarGroupTypeIdentifier;
ML_EXPORT NSString * const MLFinalCutEventGroupTypeIdentifier;
ML_EXPORT NSString * const MLFinalCutEventLibraryGroupTypeIdentifier;
ML_EXPORT NSString * const MLFinalCutFolderGroupTypeIdentifier;
ML_EXPORT NSString * const MLFinalCutProjectGroupTypeIdentifier;
ML_EXPORT NSString * const MLFinalCutRootGroupTypeIdentifier;
ML_EXPORT NSString * const MLFolderGroupTypeIdentifier;
ML_EXPORT NSString * const MLFolderRootGroupTypeIdentifier;
ML_EXPORT NSString * const MLGarageBandFolderGroupTypeIdentifier;
ML_EXPORT NSString * const MLGarageBandRootGroupTypeIdentifier;
ML_EXPORT NSString * const MLLogicBouncesGroupTypeIdentifier;
ML_EXPORT NSString * const MLLogicProjectTypeIdentifier;
ML_EXPORT NSString * const MLLogicProjectsGroupTypeIdentifier;
ML_EXPORT NSString * const MLLogicRootGroupTypeIdentifier;
ML_EXPORT NSString * const MLMediaLoadAppFoldersKey;
ML_EXPORT NSString * const MLMediaLoadAppleLoops;
ML_EXPORT NSString * const MLMediaLoadExcludeSourcesKey;
ML_EXPORT NSString * const MLMediaLoadFoldersKey;
ML_EXPORT NSString * const MLMediaLoadIncludeSourcesKey;
ML_EXPORT NSString * const MLMediaLoadMoviesFolder;
ML_EXPORT NSString * const MLMediaLoadSourceTypesKey;
ML_EXPORT NSString * const MLMediaObjectAlbumKey;
ML_EXPORT NSString * const MLMediaObjectArtistKey;
ML_EXPORT NSString * const MLMediaObjectBitRateKey;
ML_EXPORT NSString * const MLMediaObjectChannelCountKey;
ML_EXPORT NSString * const MLMediaObjectCommentsKey;
ML_EXPORT NSString * const MLMediaObjectDurationKey;
ML_EXPORT NSString * const MLMediaObjectGenreKey;
ML_EXPORT NSString * const MLMediaObjectKeywordsKey;
ML_EXPORT NSString * const MLMediaObjectKindKey;
ML_EXPORT NSString * const MLMediaObjectProtectedKey;
ML_EXPORT NSString * const MLMediaObjectResolutionStringKey;
ML_EXPORT NSString * const MLMediaObjectSampleRateKey;
ML_EXPORT NSString * const MLMediaObjectTrackNumberKey;
ML_EXPORT NSString * const MLMediaSourceApertureIdentifier;
ML_EXPORT NSString * const MLMediaSourceAppDefinedFoldersIdentifier;
ML_EXPORT NSString * const MLMediaSourceCustomFoldersIdentifier;
ML_EXPORT NSString * const MLMediaSourceFinalCutIdentifier;
ML_EXPORT NSString * const MLMediaSourceGarageBandIdentifier;
ML_EXPORT NSString * const MLMediaSourceLogicIdentifier;
ML_EXPORT NSString * const MLMediaSourceMoviesFolderIdentifier;
ML_EXPORT NSString * const MLMediaSourcePhotoBoothIdentifier;
ML_EXPORT NSString * const MLMediaSourcePhotosIdentifier;
ML_EXPORT NSString * const MLMediaSourceiMovieIdentifier;
ML_EXPORT NSString * const MLMediaSourceiPhotoIdentifier;
ML_EXPORT NSString * const MLMediaSourceiTunesIdentifier;
ML_EXPORT NSString * const MLPhotosAlbumTypeIdentifier;
ML_EXPORT NSString * const MLPhotosAlbumsGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosAllCollectionsGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosAllMomentsGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosAllPhotosAlbumTypeIdentifier;
ML_EXPORT NSString * const MLPhotosAllYearsGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosAnimatedGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosBurstGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosCollectionGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosDepthEffectGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosFacesAlbumTypeIdentifier;
ML_EXPORT NSString * const MLPhotosFavoritesGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosFolderTypeIdentifier;
ML_EXPORT NSString * const MLPhotosFrontCameraGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosLastImportGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosLivePhotosGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosLongExposureGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosMomentGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosMyPhotoStreamTypeIdentifier;
ML_EXPORT NSString * const MLPhotosPanoramasGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosPublishedAlbumTypeIdentifier;
ML_EXPORT NSString * const MLPhotosRootGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosScreenshotGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosSharedGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosSharedPhotoStreamTypeIdentifier;
ML_EXPORT NSString * const MLPhotosSloMoGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosSmartAlbumTypeIdentifier;
ML_EXPORT NSString * const MLPhotosTimelapseGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosVideosGroupTypeIdentifier;
ML_EXPORT NSString * const MLPhotosYearGroupTypeIdentifier;
ML_EXPORT NSString * const MLiMovieEventCalendarGroupTypeIdentifier;
ML_EXPORT NSString * const MLiMovieEventGroupTypeIdentifier;
ML_EXPORT NSString * const MLiMovieEventLibraryGroupTypeIdentifier;
ML_EXPORT NSString * const MLiMovieFolderGroupTypeIdentifier;
ML_EXPORT NSString * const MLiMovieProjectGroupTypeIdentifier;
ML_EXPORT NSString * const MLiMovieRootGroupTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoEventAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoEventsFolderTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoFacebookAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoFacebookGroupTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoFacesAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoFlaggedAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoFlickrAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoFlickrGroupTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoFolderAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoLastImportAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoLastNMonthsAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoLastViewedEventAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoLibraryAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoPhotoStreamAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoPlacesAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoPlacesCityAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoPlacesCountryAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoPlacesPointOfInterestAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoPlacesProvinceAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoRootGroupTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoSlideShowAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoSmartAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiPhotoSubscribedAlbumTypeIdentifier;
ML_EXPORT NSString * const MLiTunesAudioBooksPlaylistTypeIdentifier;
ML_EXPORT NSString * const MLiTunesFolderPlaylistTypeIdentifier;
ML_EXPORT NSString * const MLiTunesGeniusPlaylistTypeIdentifier;
ML_EXPORT NSString * const MLiTunesMoviesPlaylistTypeIdentifier;
ML_EXPORT NSString * const MLiTunesMusicPlaylistTypeIdentifier;
ML_EXPORT NSString * const MLiTunesMusicVideosPlaylistTypeIdentifier;
ML_EXPORT NSString * const MLiTunesPlaylistTypeIdentifier;
ML_EXPORT NSString * const MLiTunesPodcastPlaylistTypeIdentifier;
ML_EXPORT NSString * const MLiTunesPurchasedPlaylistTypeIdentifier;
ML_EXPORT NSString * const MLiTunesRootGroupTypeIdentifier;
ML_EXPORT NSString * const MLiTunesSavedGeniusPlaylistTypeIdentifier;
ML_EXPORT NSString * const MLiTunesSmartPlaylistTypeIdentifier;
ML_EXPORT NSString * const MLiTunesTVShowsPlaylistTypeIdentifier;
ML_EXPORT NSString * const MLiTunesVideoPlaylistTypeIdentifier;
ML_EXPORT NSString * const MLiTunesiTunesUPlaylistTypeIdentifier;

#endif
