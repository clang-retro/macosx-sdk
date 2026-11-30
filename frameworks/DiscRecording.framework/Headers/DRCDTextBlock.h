/*
 * DRCDTextBlock.h: a CD-Text block (Objective-C, 10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Disc Recording documentation.
 */
#import <Foundation/Foundation.h>
#import <DiscRecording/DRCoreCDText.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
/* The CD-Text of one language. Track index 0 is the disc. */
@interface DRCDTextBlock : NSObject {
	void *_retro_DRCDTextBlock_reserved[1];
}
+ (NSArray *)arrayOfCDTextBlocksFromPacks:(NSData *)packs;
+ (DRCDTextBlock *)cdTextBlockWithLanguage:(NSString *)lang encoding:(NSStringEncoding)enc;
- (id)initWithLanguage:(NSString *)lang encoding:(NSStringEncoding)enc;
- (NSString *)language;
- (NSStringEncoding)encoding;
- (NSDictionary *)properties;
- (void)setProperties:(NSDictionary *)properties;
- (NSArray *)trackDictionaries;
- (void)setTrackDictionaries:(NSArray *)tracks;
- (id)objectForKey:(NSString *)key ofTrack:(unsigned)trackIndex;
- (void)setObject:(id)value forKey:(NSString *)key ofTrack:(unsigned)trackIndex;
- (uint8_t)flatten;
@end
#endif

/* The keys of CD-Text. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
extern NSString *const DRCDTextArrangerKey;
extern NSString *const DRCDTextCharacterCodeKey;
extern NSString *const DRCDTextClosedKey;
extern NSString *const DRCDTextComposerKey;
extern NSString *const DRCDTextCopyrightAssertedForNamesKey;
extern NSString *const DRCDTextCopyrightAssertedForSpecialMessagesKey;
extern NSString *const DRCDTextCopyrightAssertedForTitlesKey;
extern NSString *const DRCDTextDiscIdentKey;
extern NSString *const DRCDTextGenreCodeKey;
extern NSString *const DRCDTextGenreKey;
extern NSString *const DRCDTextKey;
extern NSString *const DRCDTextLanguageKey;
extern NSString *const DRCDTextMCNISRCKey;
extern NSString *const DRCDTextNSStringEncodingKey;
extern NSString *const DRCDTextPerformerKey;
extern NSString *const DRCDTextSizeKey;
extern NSString *const DRCDTextSongwriterKey;
extern NSString *const DRCDTextSpecialMessageKey;
extern NSString *const DRCDTextTOC2Key;
extern NSString *const DRCDTextTOCKey;
extern NSString *const DRCDTextTitleKey;
#endif
