/*
 * MLMediaLibrary.h: the media library, its sources, groups and media
 * objects (macOS 10.9 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Media Library documentation.
 */
#import <MediaLibrary/MLMediaTypes.h>
#import <AppKit/AppKit.h>

@class MLMediaLibrary, MLMediaSource, MLMediaGroup;

/* One photo, movie or sound file. */
@interface MLMediaObject : NSObject
@property (readonly) MLMediaLibrary *mediaLibrary;
@property (readonly, copy) NSString *identifier;
@property (readonly, copy) NSString *mediaSourceIdentifier;
@property (readonly, copy) NSDictionary *attributes;
@property (readonly) MLMediaType mediaType;
@property (readonly, copy) NSString *contentType;
@property (readonly, copy) NSString *name;
@property (readonly, copy) NSURL *URL;
@property (readonly, copy) NSURL *originalURL;
@property (readonly) NSUInteger fileSize;
@property (readonly, copy) NSDate *modificationDate;
@property (readonly, copy) NSURL *thumbnailURL;
@property (readonly, copy) NSURL *artworkImageURL;
@property (readonly) NSImage *artworkImage;
@end

/* A group of media objects, such as an album. */
@interface MLMediaGroup : NSObject
@property (readonly) MLMediaLibrary *mediaLibrary;
@property (readonly) MLMediaGroup *parent;
@property (readonly, copy) NSString *mediaSourceIdentifier;
@property (readonly, copy) NSString *name;
@property (readonly, copy) NSString *identifier;
@property (readonly, copy) NSString *typeIdentifier;
@property (readonly, copy) NSDictionary *attributes;
@property (readonly, copy) NSArray *childGroups;
@property (readonly, copy) NSURL *URL;
@property (readonly, copy) NSDate *modificationDate;
@property (readonly, copy) NSImage *iconImage;
@property (readonly, copy) NSArray *mediaObjects;
@end

/* A source of media, such as the Photos library. */
@interface MLMediaSource : NSObject
@property (readonly) MLMediaLibrary *mediaLibrary;
@property (readonly, copy) NSString *mediaSourceIdentifier;
@property (readonly, copy) NSDictionary *attributes;
@property (readonly) MLMediaGroup *rootMediaGroup;
- (MLMediaGroup *)mediaGroupForIdentifier:(NSString *)mediaGroupIdentifier;
- (NSDictionary *)mediaGroupsForIdentifiers:(NSArray *)mediaGroupIdentifiers;
- (MLMediaObject *)mediaObjectForIdentifier:(NSString *)mediaObjectIdentifier;
- (NSDictionary *)mediaObjectsForIdentifiers:(NSArray *)mediaObjectIdentifiers;
@end

/* The media library. */
@interface MLMediaLibrary : NSObject
- (instancetype)initWithOptions:(NSDictionary *)options;
@property (readonly, copy) NSDictionary *mediaSources;
@end
