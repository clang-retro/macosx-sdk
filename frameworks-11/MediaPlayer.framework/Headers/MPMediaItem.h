/*
 * MPMediaItem.h: a media item, its property keys and its artwork.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Media Player documentation.
 */
#import <MediaPlayer/MediaPlayerDefines.h>
#import <AppKit/AppKit.h>

/* The kinds of media of an item. */
enum {
	MPMediaTypeMusic = 1 << 0,
	MPMediaTypePodcast = 1 << 1,
	MPMediaTypeAudioBook = 1 << 2,
	MPMediaTypeAudioITunesU = 1 << 3,
	MPMediaTypeAnyAudio = 0x00ff,
	MPMediaTypeMovie = 1 << 8,
	MPMediaTypeTVShow = 1 << 9,
	MPMediaTypeVideoPodcast = 1 << 10,
	MPMediaTypeMusicVideo = 1 << 11,
	MPMediaTypeVideoITunesU = 1 << 12,
	MPMediaTypeHomeVideo = 1 << 13,
	MPMediaTypeAnyVideo = 0xff00,
	MPMediaTypeAny = ~0UL
};
typedef NSUInteger MPMediaType;

typedef uint64_t MPMediaEntityPersistentID;

MP_EXTERN NSString * const MPMediaEntityPropertyPersistentID;

/* The base class of a media item and a media collection. */
@interface MPMediaEntity : NSObject <NSSecureCoding>
+ (BOOL)canFilterByProperty:(NSString *)property;
- (void)enumerateValuesForProperties:(NSSet *)properties
		usingBlock:(void (^)(NSString *property, id value, BOOL *stop))block;
- (id)objectForKeyedSubscript:(id)key;
- (id)valueForProperty:(NSString *)property;
@property (readonly) MPMediaEntityPersistentID persistentID;
@end

MP_EXTERN NSString * const MPMediaItemPropertyPersistentID;
MP_EXTERN NSString * const MPMediaItemPropertyMediaType;
MP_EXTERN NSString * const MPMediaItemPropertyTitle;
MP_EXTERN NSString * const MPMediaItemPropertyAlbumTitle;
MP_EXTERN NSString * const MPMediaItemPropertyAlbumPersistentID;
MP_EXTERN NSString * const MPMediaItemPropertyArtist;
MP_EXTERN NSString * const MPMediaItemPropertyArtistPersistentID;
MP_EXTERN NSString * const MPMediaItemPropertyAlbumArtist;
MP_EXTERN NSString * const MPMediaItemPropertyAlbumArtistPersistentID;
MP_EXTERN NSString * const MPMediaItemPropertyGenre;
MP_EXTERN NSString * const MPMediaItemPropertyGenrePersistentID;
MP_EXTERN NSString * const MPMediaItemPropertyComposer;
MP_EXTERN NSString * const MPMediaItemPropertyComposerPersistentID;
MP_EXTERN NSString * const MPMediaItemPropertyPlaybackDuration;
MP_EXTERN NSString * const MPMediaItemPropertyAlbumTrackNumber;
MP_EXTERN NSString * const MPMediaItemPropertyAlbumTrackCount;
MP_EXTERN NSString * const MPMediaItemPropertyDiscNumber;
MP_EXTERN NSString * const MPMediaItemPropertyDiscCount;
MP_EXTERN NSString * const MPMediaItemPropertyArtwork;
MP_EXTERN NSString * const MPMediaItemPropertyIsExplicit;
MP_EXTERN NSString * const MPMediaItemPropertyLyrics;
MP_EXTERN NSString * const MPMediaItemPropertyIsCompilation;
MP_EXTERN NSString * const MPMediaItemPropertyReleaseDate;
MP_EXTERN NSString * const MPMediaItemPropertyBeatsPerMinute;
MP_EXTERN NSString * const MPMediaItemPropertyComments;
MP_EXTERN NSString * const MPMediaItemPropertyAssetURL;
MP_EXTERN NSString * const MPMediaItemPropertyIsCloudItem;
MP_EXTERN NSString * const MPMediaItemPropertyHasProtectedAsset;
MP_EXTERN NSString * const MPMediaItemPropertyPodcastTitle;
MP_EXTERN NSString * const MPMediaItemPropertyPodcastPersistentID;
MP_EXTERN NSString * const MPMediaItemPropertyPlayCount;
MP_EXTERN NSString * const MPMediaItemPropertySkipCount;
MP_EXTERN NSString * const MPMediaItemPropertyRating;
MP_EXTERN NSString * const MPMediaItemPropertyLastPlayedDate;
MP_EXTERN NSString * const MPMediaItemPropertyUserGrouping;
MP_EXTERN NSString * const MPMediaItemPropertyBookmarkTime;
MP_EXTERN NSString * const MPMediaItemPropertyDateAdded;
MP_EXTERN NSString * const MPMediaItemPropertyPlaybackStoreID;

@class MPMediaItemArtwork;

/* One media item, such as a song or a video. */
@interface MPMediaItem : MPMediaEntity
@property (readonly) MPMediaType mediaType;
@property (readonly) NSString *title;
@property (readonly) NSString *albumTitle;
@property (readonly) NSString *artist;
@property (readonly) NSString *albumArtist;
@property (readonly) NSString *genre;
@property (readonly) NSString *composer;
@property (readonly) NSTimeInterval playbackDuration;
@property (readonly) NSUInteger albumTrackNumber;
@property (readonly) NSUInteger albumTrackCount;
@property (readonly) NSUInteger discNumber;
@property (readonly) NSUInteger discCount;
@property (readonly) MPMediaItemArtwork *artwork;
@property (readonly) NSURL *assetURL;
@property (readonly) NSDate *releaseDate;
@property (readonly) NSDate *dateAdded;
@end

/* The artwork of a media item. */
@interface MPMediaItemArtwork : NSObject
- (instancetype)initWithBoundsSize:(CGSize)boundsSize
		requestHandler:(NSImage *(^)(CGSize size))requestHandler;
- (NSImage *)imageWithSize:(CGSize)size;
@property (readonly) CGRect bounds;
@end
