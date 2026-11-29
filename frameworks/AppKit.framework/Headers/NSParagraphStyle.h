/*
 * NSParagraphStyle.h: the attributes of a paragraph of text.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/NSText.h>

@class NSArray;

/* The kinds of tab stop. */
typedef enum _NSTextTabType {
	NSLeftTabStopType = 0,
	NSRightTabStopType,
	NSCenterTabStopType,
	NSDecimalTabStopType
} NSTextTabType;

/* How text cuts a line that is too long. */
typedef enum _NSLineBreakMode {
	NSLineBreakByWordWrapping = 0,
	NSLineBreakByCharWrapping,
	NSLineBreakByClipping,
	NSLineBreakByTruncatingHead,
	NSLineBreakByTruncatingTail,
	NSLineBreakByTruncatingMiddle
} NSLineBreakMode;

/* A tab stop: a location and an alignment. */
@interface NSTextTab : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSTextTab_reserved[4];
}
- (id)initWithTextAlignment:(NSTextAlignment)alignment location:(float)loc options:(NSDictionary *)options AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSTextAlignment)alignment AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSDictionary *)options AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (id)initWithType:(NSTextTabType)type location:(float)loc;
- (float)location;
- (NSTextTabType)tabStopType;
@end

APPKIT_EXTERN NSString *NSTabColumnTerminatorsAttributeName AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;

/* The attributes of a paragraph: alignment, indents, spacing and tabs. */
@interface NSParagraphStyle : NSObject <NSCopying, NSMutableCopying, NSCoding> {
@private
	void *_retro_NSParagraphStyle_reserved[11];
}
+ (NSParagraphStyle *)defaultParagraphStyle;
+ (NSWritingDirection)defaultWritingDirectionForLanguage:(NSString *)languageName AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (float)lineSpacing;
- (float)paragraphSpacing;
- (NSTextAlignment)alignment;
- (float)headIndent;
- (float)tailIndent;
- (float)firstLineHeadIndent;
- (NSArray *)tabStops;
- (float)minimumLineHeight;
- (float)maximumLineHeight;
- (NSLineBreakMode)lineBreakMode;
- (NSWritingDirection)baseWritingDirection AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (float)lineHeightMultiple AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (float)paragraphSpacingBefore AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (float)defaultTabInterval AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)textBlocks AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)textLists AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (float)hyphenationFactor AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (float)tighteningFactorForTruncation AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (int)headerLevel AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end

/* A paragraph style that the program can change. */
@interface NSMutableParagraphStyle : NSParagraphStyle
- (void)setLineSpacing:(float)aFloat;
- (void)setParagraphSpacing:(float)aFloat;
- (void)setAlignment:(NSTextAlignment)alignment;
- (void)setFirstLineHeadIndent:(float)aFloat;
- (void)setHeadIndent:(float)aFloat;
- (void)setTailIndent:(float)aFloat;
- (void)setLineBreakMode:(NSLineBreakMode)mode;
- (void)setMinimumLineHeight:(float)aFloat;
- (void)setMaximumLineHeight:(float)aFloat;
- (void)addTabStop:(NSTextTab *)anObject;
- (void)removeTabStop:(NSTextTab *)anObject;
- (void)setTabStops:(NSArray *)array;
- (void)setParagraphStyle:(NSParagraphStyle *)obj;
- (void)setBaseWritingDirection:(NSWritingDirection)writingDirection AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (void)setLineHeightMultiple:(float)aFloat AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setParagraphSpacingBefore:(float)aFloat AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setDefaultTabInterval:(float)aFloat AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setTextBlocks:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setTextLists:(NSArray *)array AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setHyphenationFactor:(float)aFactor AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setTighteningFactorForTruncation:(float)aFactor AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setHeaderLevel:(int)level AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end
