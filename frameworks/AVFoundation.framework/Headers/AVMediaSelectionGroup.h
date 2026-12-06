/*
 * AVMediaSelectionGroup.h: the groups of media options of an asset, of
 * which a player plays one at a time (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published AVFoundation documentation.
 */
#import <AVFoundation/AVBase.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080

@class AVMediaSelectionGroupInternal, AVMediaSelectionOptionInternal, AVMediaSelectionOption, AVAssetTrack;

/* A group of media options that exclude each other (for example the
   audio languages). */
@interface AVMediaSelectionGroup : NSObject <NSCopying> {
@private
	AVMediaSelectionGroupInternal *_groupInternal;
}

@property(nonatomic, readonly) NSArray *options;
@property(nonatomic, readonly) BOOL allowsEmptySelection;

/* Return the option with PROPERTYLIST, a value of propertyList. */
- (AVMediaSelectionOption *)mediaSelectionOptionWithPropertyList:(id)plist;
/* Return the options that can be played, or that cannot. */
+ (NSArray *)playableMediaSelectionOptionsFromArray:(NSArray *)mediaSelectionOptions;
/* Return the options for LOCALE. */
+ (NSArray *)mediaSelectionOptionsFromArray:(NSArray *)mediaSelectionOptions filteredAndSortedAccordingToPreferredLanguages:(NSArray *)preferredLanguages;
+ (NSArray *)mediaSelectionOptionsFromArray:(NSArray *)mediaSelectionOptions withLocale:(NSLocale *)locale;
/* Return the options that have, or do not have, the characteristics. */
+ (NSArray *)mediaSelectionOptionsFromArray:(NSArray *)mediaSelectionOptions withMediaCharacteristics:(NSArray *)mediaCharacteristics;
+ (NSArray *)mediaSelectionOptionsFromArray:(NSArray *)mediaSelectionOptions withoutMediaCharacteristics:(NSArray *)mediaCharacteristics;

@end

/* One option of a media selection group. */
@interface AVMediaSelectionOption : NSObject <NSCopying> {
@private
	AVMediaSelectionOptionInternal *_optionInternal;
}

@property(nonatomic, readonly) NSString *mediaType;
@property(nonatomic, readonly) NSArray *mediaSubTypes;
@property(nonatomic, readonly, getter=isPlayable) BOOL playable;
@property(nonatomic, readonly) NSLocale *locale;
@property(nonatomic, readonly) NSArray *commonMetadata;
@property(nonatomic, readonly) NSArray *availableMetadataFormats;

/* Return YES when the option has MEDIACHARACTERISTIC. */
- (BOOL)hasMediaCharacteristic:(NSString *)mediaCharacteristic;
/* Return the metadata items of FORMAT. */
- (NSArray *)metadataForFormat:(NSString *)format;
/* Return the option of the group that goes with the receiver in the group. */
- (AVMediaSelectionOption *)associatedMediaSelectionOptionInMediaSelectionGroup:(AVMediaSelectionGroup *)mediaSelectionGroup;
/* Return a property list that identifies the option. */
- (id)propertyList;

@end

#endif
