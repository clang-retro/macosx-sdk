/*
 * ITLibMediaEntity.h: the base class of the media items and the
 * playlists, and the property keys of both.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published iTunes Library documentation.
 */
#import <iTunesLibrary/ITLibDefines.h>

ITLIB_EXPORT NSString * const ITLibMediaEntityPropertyPersistentID;

/* The base class of a media item and a playlist. */
@interface ITLibMediaEntity : NSObject
@property (readonly, retain) NSNumber *persistentID;
- (id)valueForProperty:(NSString *)property;
- (void)enumerateValuesForProperties:(NSSet *)properties
		usingBlock:(void (^)(NSString *property, id value, BOOL *stop))block;
- (void)enumerateValuesExceptForProperties:(NSSet *)properties
		usingBlock:(void (^)(NSString *property, id value, BOOL *stop))block;
@end

/* The property keys of a media item. */
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyAddedDate;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyAlbumArtist;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyAlbumDiscCount;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyAlbumDiscNumber;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyAlbumIsCompilation;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyAlbumIsGapless;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyAlbumRating;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyAlbumRatingComputed;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyAlbumTitle;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyAlbumTrackCount;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyArtistName;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyArtwork;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyBeatsPerMinute;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyBitRate;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyCategory;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyComments;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyComposer;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyContentRating;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyDescription;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyFileSize;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyFileType;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyGenre;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyGrouping;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyHasArtwork;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyIsDRMProtected;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyIsPurchased;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyIsUserDisabled;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyIsVideo;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyKind;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyLastPlayDate;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyLocation;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyLocationType;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyLyricsContentRating;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyMediaKind;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyModifiedDate;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyMovementCount;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyMovementName;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyMovementNumber;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyPlayCount;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyPlayStatus;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyRating;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyRatingComputed;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyReleaseDate;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertySampleRate;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertySize;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertySkipDate;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertySortAlbumArtist;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertySortAlbumTitle;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertySortArtistName;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertySortComposer;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertySortTitle;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyStartTime;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyStopTime;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyTitle;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyTotalTime;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyTrackNumber;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyUserSkipCount;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyVideoEpisode;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyVideoEpisodeOrder;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyVideoHeight;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyVideoIsHD;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyVideoSeason;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyVideoSeries;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyVideoSortSeries;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyVideoWidth;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyVoiceOverLanguage;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyVolumeAdjustment;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyVolumeNormalizationEnergy;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyWork;
ITLIB_EXPORT NSString * const ITLibMediaItemPropertyYear;

/* The property keys of a playlist. */
ITLIB_EXPORT NSString * const ITLibPlaylistPropertyAllItemsPlaylist;
ITLIB_EXPORT NSString * const ITLibPlaylistPropertyDistinguisedKind;
ITLIB_EXPORT NSString * const ITLibPlaylistPropertyItems;
ITLIB_EXPORT NSString * const ITLibPlaylistPropertyKind;
ITLIB_EXPORT NSString * const ITLibPlaylistPropertyMaster;
ITLIB_EXPORT NSString * const ITLibPlaylistPropertyName;
ITLIB_EXPORT NSString * const ITLibPlaylistPropertyParentPersistentID;
ITLIB_EXPORT NSString * const ITLibPlaylistPropertyVisible;
