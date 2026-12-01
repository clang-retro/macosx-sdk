/*
 * AVMetadataItem.h: part of the AVFoundation framework of Mac OS X 10.7.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */

#import <AVFoundation/AVBase.h>
#import <AVFoundation/AVAsynchronousKeyValueLoading.h>

@class AVMetadataItemInternal, AVMutableMetadataItemInternal;

/* The AVMetadataItem class. */
@interface AVMetadataItem : NSObject <AVAsynchronousKeyValueLoading, NSCopying, NSMutableCopying>
{
@protected
	AVMetadataItemInternal *_priv;
}

@property(readonly, copy) NSString *commonKey;
@property(readonly) CMTime duration;
@property(readonly, copy) NSDictionary *extraAttributes;
@property(readonly, copy) id <NSObject, NSCopying> key;
@property(readonly, copy) NSString *keySpace;
@property(readonly, copy) NSLocale *locale;
@property(readonly) CMTime time;
@property(readonly, copy) id <NSObject, NSCopying> value;

@end

@interface AVMetadataItem (AVAsynchronousKeyValueLoading)


/* Load values asynchronously for keys completion handler. */
- (void)loadValuesAsynchronouslyForKeys:(NSArray *)keys completionHandler:(void (^)(void))completionHandler;

/* Status of value for key error. */
- (AVKeyValueStatus)statusOfValueForKey:(NSString *)valueForKey error:(NSError **)error;

@end

@interface AVMetadataItem (AVMetadataItemArrayFiltering)


/* Metadata items from array with key key space. */
+ (NSArray *)metadataItemsFromArray:(NSArray *)array withKey:(id)withKey keySpace:(NSString *)keySpace;

/* Metadata items from array with locale. */
+ (NSArray *)metadataItemsFromArray:(NSArray *)array withLocale:(NSLocale *)withLocale;

@end

@interface AVMetadataItem (AVMetadataItemTypeCoercion)

@property(readonly) NSData *dataValue;
@property(readonly) NSDate *dateValue;
@property(readonly) NSNumber *numberValue;
@property(readonly) NSString *stringValue;

@end

/* The AVMutableMetadataItem class. */
@interface AVMutableMetadataItem : AVMetadataItem
{
@protected
	AVMutableMetadataItemInternal *_mutablePriv;
}

@property CMTime duration;
@property(copy) NSDictionary *extraAttributes;
@property(copy) id <NSObject, NSCopying> key;
@property(copy) NSString *keySpace;
@property(copy) NSLocale *locale;
@property CMTime time;
@property(copy) id <NSObject, NSCopying> value;

/* Metadata item. */
+ (AVMutableMetadataItem *)metadataItem;

@end
