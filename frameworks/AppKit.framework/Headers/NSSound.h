/*
 * NSSound.h: a sound that the program can play.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSBundle.h>
#import <Foundation/NSDate.h>
#import <AppKit/AppKitDefines.h>

@class NSArray, NSData, NSPasteboard, NSString, NSURL;

/* The pasteboard type of a sound. */
APPKIT_EXTERN NSString *NSSoundPboardType;

/* A sound from a file, a URL, data or a pasteboard. */
@interface NSSound : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSSound_reserved[6];
}
+ (id)soundNamed:(NSString *)name;
- (id)initWithContentsOfURL:(NSURL *)url byReference:(BOOL)byRef;
- (id)initWithContentsOfFile:(NSString *)path byReference:(BOOL)byRef;
- (id)initWithData:(NSData *)data;
- (BOOL)setName:(NSString *)string;
- (NSString *)name;
+ (BOOL)canInitWithPasteboard:(NSPasteboard *)pasteboard;
+ (NSArray *)soundUnfilteredFileTypes;
+ (NSArray *)soundUnfilteredPasteboardTypes;
- (id)initWithPasteboard:(NSPasteboard *)pasteboard;
- (void)writeToPasteboard:(NSPasteboard *)pasteboard;
- (BOOL)play;
- (BOOL)pause;
- (BOOL)resume;
- (BOOL)stop;
- (BOOL)isPlaying;
- (id)delegate;
- (void)setDelegate:(id)aDelegate;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSTimeInterval)duration AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (float)volume AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setVolume:(float)volume AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSTimeInterval)currentTime AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setCurrentTime:(NSTimeInterval)seconds AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)loops AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setLoops:(BOOL)val AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setPlaybackDeviceIdentifier:(NSString *)deviceUID AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)playbackDeviceIdentifier AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setChannelMapping:(NSArray *)channelMapping AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)channelMapping AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end

/* The method that a delegate of a sound can have. */
@interface NSObject (NSSoundDelegateMethods)
- (void)sound:(NSSound *)sound didFinishPlaying:(BOOL)aBool;
@end

/* The method that NSBundle adds to find a sound. */
@interface NSBundle (NSBundleSoundExtensions)
- (NSString *)pathForSoundResource:(NSString *)name;
@end
