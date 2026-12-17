/*
 * ITLibrary.h: the media library of the user.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published iTunes Library documentation.
 */
#import <iTunesLibrary/ITLibMediaItem.h>
#import <iTunesLibrary/ITLibPlaylist.h>

/* How the library loads its data. */
enum {
	ITLibInitOptionNone = 0,
	ITLibInitOptionLazyLoadData = 1
};
typedef NSUInteger ITLibInitOptions;

/* The media library. */
@interface ITLibrary : NSObject
@property (readonly, copy) NSString *applicationVersion;
@property (readonly) NSUInteger features;
@property (readonly) NSUInteger apiMajorVersion;
@property (readonly) NSUInteger apiMinorVersion;
@property (readonly, copy) NSURL *mediaFolderLocation;
@property (readonly, copy) NSURL *musicFolderLocation;
@property (readonly, getter=shouldShowContentRating) BOOL showContentRating;
@property (readonly, retain) NSArray *allMediaItems;
@property (readonly, retain) NSArray *allPlaylists;
+ (ITLibrary *)libraryWithAPIVersion:(NSString *)requestedAPIVersion error:(NSError **)error;
+ (ITLibrary *)libraryWithAPIVersion:(NSString *)requestedAPIVersion
		options:(ITLibInitOptions)options error:(NSError **)error;
- (instancetype)initWithAPIVersion:(NSString *)requestedAPIVersion error:(NSError **)error;
- (ITLibArtwork *)artworkForMediaFile:(NSURL *)mediaFileURL;
- (BOOL)reloadData;
- (void)unloadData;
@end
