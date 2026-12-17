/*
 * ITLibMediaItem.h: a media item of the library, with its album,
 * artist, artwork and video information.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published iTunes Library documentation.
 */
#import <iTunesLibrary/ITLibMediaEntity.h>
#import <AppKit/AppKit.h>

/* The kind of media of an item. */
enum {
	ITLibMediaItemMediaKindUnknown = 1,
	ITLibMediaItemMediaKindSong = 2,
	ITLibMediaItemMediaKindMovie = 3,
	ITLibMediaItemMediaKindPodcast = 4,
	ITLibMediaItemMediaKindAudiobook = 5,
	ITLibMediaItemMediaKindPDFBooklet = 6,
	ITLibMediaItemMediaKindMusicVideo = 7,
	ITLibMediaItemMediaKindTVShow = 8,
	ITLibMediaItemMediaKindInteractiveBooklet = 9,
	ITLibMediaItemMediaKindHomeVideo = 12,
	ITLibMediaItemMediaKindRingtone = 14,
	ITLibMediaItemMediaKindDigitalBooklet = 15,
	ITLibMediaItemMediaKindIOSApplication = 16,
	ITLibMediaItemMediaKindVoiceMemo = 17,
	ITLibMediaItemMediaKindiTunesU = 18,
	ITLibMediaItemMediaKindBook = 19,
	ITLibMediaItemMediaKindPDFBook = 20,
	ITLibMediaItemMediaKindAlertTone = 21
};
typedef NSUInteger ITLibMediaItemMediaKind;

/* The parental rating of the lyrics of an item. */
enum {
	ITLibMediaItemLyricsContentRatingNone = 0,
	ITLibMediaItemLyricsContentRatingExplicit = 1,
	ITLibMediaItemLyricsContentRatingClean = 2
};
typedef NSUInteger ITLibMediaItemLyricsContentRating;

/* Where the file of an item is. */
enum {
	ITLibMediaItemLocationTypeUnknown = 0,
	ITLibMediaItemLocationTypeFile = 1,
	ITLibMediaItemLocationTypeURL = 2,
	ITLibMediaItemLocationTypeRemote = 3
};
typedef NSUInteger ITLibMediaItemLocationType;

/* The play status of an item. */
enum {
	ITLibMediaItemPlayStatusNone = 0,
	ITLibMediaItemPlayStatusPartiallyPlayed = 1,
	ITLibMediaItemPlayStatusUnplayed = 2
};
typedef NSUInteger ITLibMediaItemPlayStatus;

/* The format of the artwork data. */
enum {
	ITLibArtworkFormatNone = 0,
	ITLibArtworkFormatBitmap = 1,
	ITLibArtworkFormatJPEG = 2,
	ITLibArtworkFormatJPEG2000 = 3,
	ITLibArtworkFormatGIF = 4,
	ITLibArtworkFormatPNG = 5,
	ITLibArtworkFormatBMP = 6,
	ITLibArtworkFormatTIFF = 7,
	ITLibArtworkFormatPICT = 8
};
typedef NSUInteger ITLibArtworkFormat;

/* An artist. */
@interface ITLibArtist : NSObject
@property (readonly, copy) NSString *name;
@property (readonly, copy) NSString *sortName;
@property (readonly, retain) NSNumber *persistentID;
@end

/* An album. */
@interface ITLibAlbum : NSObject
@property (readonly, copy) NSString *title;
@property (readonly, copy) NSString *sortTitle;
@property (readonly, getter=isCompilation) BOOL compilation;
@property (readonly, copy) NSString *albumArtist;
@property (readonly, copy) NSString *sortAlbumArtist;
@property (readonly, getter=isGapless) BOOL gapless;
@property (readonly) NSUInteger discCount;
@property (readonly) NSUInteger discNumber;
@property (readonly) NSInteger rating;
@property (readonly, getter=isRatingComputed) BOOL ratingComputed;
@property (readonly) NSUInteger trackCount;
@property (readonly, retain) NSNumber *persistentID;
@end

/* The artwork of an item. */
@interface ITLibArtwork : NSObject
@property (readonly, retain) NSImage *image;
@property (readonly, retain) NSData *imageData;
@property (readonly) ITLibArtworkFormat imageDataFormat;
@end

/* The video information of an item. */
@interface ITLibMediaItemVideoInfo : NSObject
@property (readonly, copy) NSString *series;
@property (readonly, copy) NSString *sortSeries;
@property (readonly) NSUInteger season;
@property (readonly, copy) NSString *episode;
@property (readonly) NSInteger episodeOrder;
@property (readonly, getter=isHD) BOOL hd;
@property (readonly) NSUInteger videoWidth;
@property (readonly) NSUInteger videoHeight;
@end

/* One item of the library, such as a song. */
@interface ITLibMediaItem : ITLibMediaEntity
@property (readonly, copy) NSString *title;
@property (readonly, copy) NSString *sortTitle;
@property (readonly, retain) ITLibArtist *artist;
@property (readonly, copy) NSString *composer;
@property (readonly, copy) NSString *sortComposer;
@property (readonly) NSInteger rating;
@property (readonly, getter=isRatingComputed) BOOL ratingComputed;
@property (readonly) NSUInteger startTime;
@property (readonly) NSUInteger stopTime;
@property (readonly, retain) ITLibAlbum *album;
@property (readonly, copy) NSString *genre;
@property (readonly, copy) NSString *kind;
@property (readonly) ITLibMediaItemMediaKind mediaKind;
@property (readonly) unsigned long long fileSize;
@property (readonly) NSUInteger size;
@property (readonly) NSUInteger totalTime;
@property (readonly) NSUInteger trackNumber;
@property (readonly, copy) NSString *category;
@property (readonly, copy) NSString *comments;
@property (readonly, copy) NSString *grouping;
@property (readonly) NSUInteger playCount;
@property (readonly, copy) NSDate *lastPlayedDate;
@property (readonly) NSUInteger year;
@property (readonly, copy) NSDate *addedDate;
@property (readonly, copy) NSDate *modifiedDate;
@property (readonly, copy) NSDate *releaseDate;
@property (readonly) NSUInteger beatsPerMinute;
@property (readonly) NSUInteger bitrate;
@property (readonly) NSUInteger sampleRate;
@property (readonly, getter=isVideo) BOOL video;
@property (readonly, getter=isPurchased) BOOL purchased;
@property (readonly, getter=isDRMProtected) BOOL drmProtected;
@property (readonly, getter=isUserDisabled) BOOL userDisabled;
@property (readonly) BOOL hasArtworkAvailable;
@property (readonly, retain) ITLibArtwork *artwork;
@property (readonly) ITLibMediaItemLyricsContentRating lyricsContentRating;
@property (readonly) ITLibMediaItemLocationType locationType;
@property (readonly, copy) NSURL *location;
@property (readonly) ITLibMediaItemPlayStatus playStatus;
@property (readonly, retain) ITLibMediaItemVideoInfo *videoInfo;
@end
