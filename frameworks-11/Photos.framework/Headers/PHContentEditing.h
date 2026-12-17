/*
 * PHContentEditing.h: the input and output of an edit of the contents
 * of an asset, and the data that tells how to do the edit again.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Photos documentation.
 */
#import <Photos/PhotosTypes.h>

@class AVAsset, CLLocation, NSImage;

/* The data that describes an edit. */
@interface PHAdjustmentData : NSObject <NSSecureCoding>
- (instancetype)initWithFormatIdentifier:(NSString *)formatIdentifier
		formatVersion:(NSString *)formatVersion data:(NSData *)data;
@property (readonly, copy) NSString *formatIdentifier;
@property (readonly, copy) NSString *formatVersion;
@property (readonly, strong) NSData *data;
@end

/* The contents of an asset to edit. */
@interface PHContentEditingInput : NSObject
@property (readonly, assign) PHAssetMediaType mediaType;
@property (readonly, assign) PHAssetMediaSubtype mediaSubtypes;
@property (readonly, copy) NSDate *creationDate;
@property (readonly, copy) CLLocation *location;
@property (readonly, copy) NSString *uniformTypeIdentifier;
@property (readonly, strong) PHAdjustmentData *adjustmentData;
@property (readonly, strong) NSImage *displaySizeImage;
@property (readonly, copy) NSURL *fullSizeImageURL;
@property (readonly, assign) int fullSizeImageOrientation;
@property (readonly, strong) AVAsset *audiovisualAsset;
@end

/* The edited contents of an asset. */
@interface PHContentEditingOutput : NSObject <NSSecureCoding>
- (instancetype)initWithContentEditingInput:(PHContentEditingInput *)contentEditingInput;
@property (readwrite, strong) PHAdjustmentData *adjustmentData;
@property (readonly, copy) NSURL *renderedContentURL;
@end
