/*
 * NSAttributedString.h: strings with attributes on ranges of their
 * characters.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Foundation documentation.
 */
#import <Foundation/NSString.h>
#import <Foundation/NSDictionary.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Options for the methods that enumerate the attributes of an attributed string. */
enum {
	NSAttributedStringEnumerationReverse = (1UL << 1),
	NSAttributedStringEnumerationLongestEffectiveRangeNotRequired = (1UL << 20)
};
typedef NSUInteger NSAttributedStringEnumerationOptions;
#endif

/* A string, and a dictionary of attributes for each range of it. */
@interface NSAttributedString : NSObject <NSCopying, NSMutableCopying, NSCoding>
- (NSString *)string;
- (NSDictionary *)attributesAtIndex:(unsigned)location effectiveRange:(NSRangePointer)range;
@end

@interface NSAttributedString (NSExtendedAttributedString)
- (unsigned)length;
- (id)attribute:(NSString *)attrName atIndex:(unsigned)location effectiveRange:(NSRangePointer)range;
- (NSAttributedString *)attributedSubstringFromRange:(NSRange)range;
- (BOOL)isEqualToAttributedString:(NSAttributedString *)other;
- (id)initWithString:(NSString *)str;
- (id)initWithString:(NSString *)str attributes:(NSDictionary *)attrs;
- (id)initWithAttributedString:(NSAttributedString *)attrStr;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (id)attribute:(NSString *)attribute atIndex:(NSUInteger)index longestEffectiveRange:(NSRangePointer)rangeLimit inRange:(NSRange)range;
- (NSDictionary *)attributesAtIndex:(NSUInteger)index longestEffectiveRange:(NSRangePointer)rangeLimit inRange:(NSRange)range;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#if NS_BLOCKS_AVAILABLE
- (void)enumerateAttribute:(NSString *)attrName inRange:(NSRange)range options:(NSAttributedStringEnumerationOptions)opts usingBlock:(void (^)(id, NSRange, BOOL *))block;
- (void)enumerateAttributesInRange:(NSRange)range options:(NSAttributedStringEnumerationOptions)opts usingBlock:(void (^)(NSDictionary *, NSRange, BOOL *))block;
#endif
#endif
@end

/* An attributed string that can change after it is made. */
@interface NSMutableAttributedString : NSAttributedString
- (void)replaceCharactersInRange:(NSRange)range withString:(NSString *)str;
- (void)setAttributes:(NSDictionary *)attrs range:(NSRange)range;
@end

@interface NSMutableAttributedString (NSExtendedMutableAttributedString)
- (NSMutableString *)mutableString;
- (void)addAttribute:(NSString *)name value:(id)value range:(NSRange)range;
- (void)addAttributes:(NSDictionary *)attrs range:(NSRange)range;
- (void)removeAttribute:(NSString *)name range:(NSRange)range;
- (void)appendAttributedString:(NSAttributedString *)attrString;
- (void)deleteCharactersInRange:(NSRange)range;
- (void)setAttributedString:(NSAttributedString *)attrString;
- (void)beginEditing;
- (void)endEditing;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)insertAttributedString:(NSAttributedString *)attributedString atIndex:(NSUInteger)index;
- (void)replaceCharactersInRange:(NSRange)range withAttributedString:(NSAttributedString *)attrString;
#endif
@end

