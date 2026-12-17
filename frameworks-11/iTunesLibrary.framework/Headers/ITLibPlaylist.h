/*
 * ITLibPlaylist.h: a playlist of the library.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published iTunes Library documentation.
 */
#import <iTunesLibrary/ITLibMediaEntity.h>

/* The special kinds of playlist. */
enum {
	ITLibDistinguishedPlaylistKindNone = 0,
	ITLibDistinguishedPlaylistKindMovies = 1,
	ITLibDistinguishedPlaylistKindTVShows = 2,
	ITLibDistinguishedPlaylistKindMusic = 3,
	ITLibDistinguishedPlaylistKindAudiobooks = 4,
	ITLibDistinguishedPlaylistKindBooks = ITLibDistinguishedPlaylistKindAudiobooks,
	ITLibDistinguishedPlaylistKindRingtones = 5,
	ITLibDistinguishedPlaylistKindPodcasts = 7,
	ITLibDistinguishedPlaylistKindVoiceMemos = 14,
	ITLibDistinguishedPlaylistKindPurchases = 16,
	ITLibDistinguishedPlaylistKindiTunesU = 26,
	ITLibDistinguishedPlaylistKind90sMusic = 42,
	ITLibDistinguishedPlaylistKindMyTopRated = 43,
	ITLibDistinguishedPlaylistKindTop25MostPlayed = 44,
	ITLibDistinguishedPlaylistKindRecentlyPlayed = 45,
	ITLibDistinguishedPlaylistKindRecentlyAdded = 46,
	ITLibDistinguishedPlaylistKindMusicVideos = 47,
	ITLibDistinguishedPlaylistKindClassicalMusic = 48,
	ITLibDistinguishedPlaylistKindLibraryMusicVideos = 49,
	ITLibDistinguishedPlaylistKindHomeVideos = 50,
	ITLibDistinguishedPlaylistKindApplications = 51,
	ITLibDistinguishedPlaylistKindLovedSongs = 52,
	ITLibDistinguishedPlaylistKindMusicShowsAndMovies = 53
};
typedef NSUInteger ITLibDistinguishedPlaylistKind;

/* The kind of a playlist. */
enum {
	ITLibPlaylistKindRegular = 0,
	ITLibPlaylistKindSmart = 1,
	ITLibPlaylistKindGenius = 2,
	ITLibPlaylistKindFolder = 3,
	ITLibPlaylistKindGeniusMix = 4
};
typedef NSUInteger ITLibPlaylistKind;

/* A playlist. */
@interface ITLibPlaylist : ITLibMediaEntity
@property (readonly, copy) NSString *name;
@property (readonly, getter=isMaster) BOOL master;
@property (readonly, retain) NSNumber *parentID;
@property (readonly, getter=isVisible) BOOL visible;
@property (readonly, getter=isAllItemsPlaylist) BOOL allItemsPlaylist;
@property (readonly, retain) NSArray *items;
@property (readonly) ITLibDistinguishedPlaylistKind distinguishedKind;
@property (readonly) ITLibPlaylistKind kind;
@end
