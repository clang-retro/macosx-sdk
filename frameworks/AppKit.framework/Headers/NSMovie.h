/*
 * NSMovie.h: a QuickTime movie for NSMovieView.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 *
 * Use QTKit in new programs. NSMovie is deprecated in Mac OS X 10.5.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

@class NSArray, NSPasteboard, NSURL;

/* A wrapper for a QuickTime Movie. */
@interface NSMovie : NSObject <NSCoding> {
@private
	void *_retro_NSMovie_reserved[5];
}
- (id)initWithMovie:(void *)movie;
- (id)initWithURL:(NSURL *)url byReference:(BOOL)byRef;
- (id)initWithPasteboard:(NSPasteboard *)pasteboard;
- (void *)QTMovie;
- (NSURL *)URL;
+ (NSArray *)movieUnfilteredFileTypes;
+ (NSArray *)movieUnfilteredPasteboardTypes;
+ (BOOL)canInitWithPasteboard:(NSPasteboard *)pasteboard;
@end
