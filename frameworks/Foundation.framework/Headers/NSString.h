/*
 * NSString.h: immutable and mutable Unicode strings.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSRange.h>
#include <stdarg.h>

@class NSData, NSArray, NSDictionary, NSCharacterSet, NSURL, NSError, NSLocale;

/* One UTF-16 code unit. */
typedef unsigned short unichar;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The maximum length of a string. */
#include <limits.h>
#define NSMaximumStringLength (INT_MAX-1)
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#ifndef _OBJC_UNICHAR_H_
#define _OBJC_UNICHAR_H_
#endif
#define NS_UNICHAR_IS_EIGHT_BIT 0
#endif

/* Options for the compare and search methods. */
enum {
	NSCaseInsensitiveSearch = 1,
	NSLiteralSearch = 2,
	NSBackwardsSearch = 4,
	NSAnchoredSearch = 8,
	NSNumericSearch = 64
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
	,
	NSDiacriticInsensitiveSearch = 128,
	NSWidthInsensitiveSearch = 256,
	NSForcedOrderingSearch = 512
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	,
	NSRegularExpressionSearch = 1024
#endif
};
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
typedef NSUInteger NSStringCompareOptions;
#endif

/* The character encodings that a string can convert to and from. */
typedef unsigned NSStringEncoding;
enum {
	NSASCIIStringEncoding = 1,
	NSNEXTSTEPStringEncoding = 2,
	NSJapaneseEUCStringEncoding = 3,
	NSUTF8StringEncoding = 4,
	NSISOLatin1StringEncoding = 5,
	NSSymbolStringEncoding = 6,
	NSNonLossyASCIIStringEncoding = 7,
	NSShiftJISStringEncoding = 8,
	NSISOLatin2StringEncoding = 9,
	NSUnicodeStringEncoding = 10,
	NSWindowsCP1251StringEncoding = 11,
	NSWindowsCP1252StringEncoding = 12,
	NSWindowsCP1253StringEncoding = 13,
	NSWindowsCP1254StringEncoding = 14,
	NSWindowsCP1250StringEncoding = 15,
	NSISO2022JPStringEncoding = 21,
	NSMacOSRomanStringEncoding = 30,
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
	NSUTF16StringEncoding = NSUnicodeStringEncoding,
	NSUTF16BigEndianStringEncoding = 0x90000100,
	NSUTF16LittleEndianStringEncoding = 0x94000100,
	NSUTF32StringEncoding = 0x8c000100,
	NSUTF32BigEndianStringEncoding = 0x98000100,
	NSUTF32LittleEndianStringEncoding = 0x9c000100,
#endif
	NSProprietaryStringEncoding = 65536
};

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Options for getBytes:maxLength:usedLength:encoding:options:range:remainingRange:. */
enum {
	NSStringEncodingConversionAllowLossy = 1,
	NSStringEncodingConversionExternalRepresentation = 2
};
typedef NSUInteger NSStringEncodingConversionOptions;
#endif

FOUNDATION_EXPORT NSString * const NSParseErrorException;
FOUNDATION_EXPORT NSString * const NSCharacterConversionException;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Options for enumerateSubstringsInRange:options:usingBlock:. The low
 * byte gives the kind of substring, the other bits change the walk. */
enum {
	NSStringEnumerationByLines = 0,
	NSStringEnumerationByParagraphs = 1,
	NSStringEnumerationByComposedCharacterSequences = 2,
	NSStringEnumerationByWords = 3,
	NSStringEnumerationBySentences = 4,
	NSStringEnumerationReverse = 1UL << 8,
	NSStringEnumerationSubstringNotRequired = 1UL << 9,
	NSStringEnumerationLocalized = 1UL << 10
};
typedef NSUInteger NSStringEnumerationOptions;
#endif

/* An immutable string of Unicode characters. */
@interface NSString : NSObject <NSCopying, NSMutableCopying, NSCoding>
- (unsigned int)length;
- (unichar)characterAtIndex:(unsigned)index;
@end

@interface NSString (NSStringExtensionMethods)
- (void)getCharacters:(unichar *)buffer;
- (void)getCharacters:(unichar *)buffer range:(NSRange)aRange;
- (NSString *)substringFromIndex:(unsigned)from;
- (NSString *)substringToIndex:(unsigned)to;
- (NSString *)substringWithRange:(NSRange)range;
- (NSComparisonResult)compare:(NSString *)string;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSComparisonResult)compare:(NSString *)string options:(NSStringCompareOptions)mask;
- (NSComparisonResult)compare:(NSString *)string options:(NSStringCompareOptions)mask range:(NSRange)compareRange;
#else
- (NSComparisonResult)compare:(NSString *)string options:(unsigned)mask;
- (NSComparisonResult)compare:(NSString *)string options:(unsigned)mask range:(NSRange)compareRange;
#endif
- (NSComparisonResult)caseInsensitiveCompare:(NSString *)string;
- (BOOL)isEqualToString:(NSString *)aString;
- (BOOL)hasPrefix:(NSString *)aString;
- (BOOL)hasSuffix:(NSString *)aString;
- (NSRange)rangeOfString:(NSString *)aString;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSRange)rangeOfString:(NSString *)aString options:(NSStringCompareOptions)mask;
- (NSRange)rangeOfString:(NSString *)aString options:(NSStringCompareOptions)mask range:(NSRange)searchRange;
#else
- (NSRange)rangeOfString:(NSString *)aString options:(unsigned)mask;
- (NSRange)rangeOfString:(NSString *)aString options:(unsigned)mask range:(NSRange)searchRange;
#endif
- (NSRange)rangeOfCharacterFromSet:(NSCharacterSet *)aSet;
- (NSString *)stringByAppendingString:(NSString *)aString;
- (NSString *)stringByAppendingFormat:(NSString *)format, ...;
- (double)doubleValue;
- (float)floatValue;
- (int)intValue;
- (BOOL)boolValue AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)componentsSeparatedByString:(NSString *)separator;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSString *)commonPrefixWithString:(NSString *)aString options:(NSStringCompareOptions)mask;
#else
- (NSString *)commonPrefixWithString:(NSString *)aString options:(unsigned)mask;
#endif
- (NSString *)uppercaseString;
- (NSString *)lowercaseString;
- (NSString *)capitalizedString;
- (NSString *)stringByTrimmingCharactersInSet:(NSCharacterSet *)set;
- (NSString *)stringByPaddingToLength:(unsigned)newLength withString:(NSString *)padString startingAtIndex:(unsigned)padIndex;
- (NSString *)description;
- (unsigned)hash;
- (NSStringEncoding)fastestEncoding;
- (NSStringEncoding)smallestEncoding;
- (NSData *)dataUsingEncoding:(NSStringEncoding)encoding allowLossyConversion:(BOOL)lossy;
- (NSData *)dataUsingEncoding:(NSStringEncoding)encoding;
- (BOOL)canBeConvertedToEncoding:(NSStringEncoding)encoding;
- (const char *)UTF8String;
- (const char *)cStringUsingEncoding:(NSStringEncoding)encoding AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)getCString:(char *)buffer maxLength:(unsigned)maxBufferCount encoding:(NSStringEncoding)encoding AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (unsigned)lengthOfBytesUsingEncoding:(NSStringEncoding)enc AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
+ (NSStringEncoding)defaultCStringEncoding;
+ (const NSStringEncoding *)availableStringEncodings;
+ (NSString *)localizedNameOfStringEncoding:(NSStringEncoding)encoding;
- (id)init;
- (id)initWithCharactersNoCopy:(unichar *)characters length:(unsigned)length freeWhenDone:(BOOL)freeBuffer;
- (id)initWithCharacters:(const unichar *)characters length:(unsigned)length;
- (id)initWithUTF8String:(const char *)nullTerminatedCString;
- (id)initWithString:(NSString *)aString;
- (id)initWithFormat:(NSString *)format, ...;
- (id)initWithFormat:(NSString *)format arguments:(va_list)argList;
- (id)initWithData:(NSData *)data encoding:(NSStringEncoding)encoding;
- (id)initWithBytes:(const void *)bytes length:(unsigned)len encoding:(NSStringEncoding)encoding;
- (id)initWithCString:(const char *)nullTerminatedCString encoding:(NSStringEncoding)encoding AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
+ (id)string;
+ (id)stringWithString:(NSString *)string;
+ (id)stringWithCharacters:(const unichar *)characters length:(unsigned)length;
+ (id)stringWithUTF8String:(const char *)nullTerminatedCString;
+ (id)stringWithFormat:(NSString *)format, ...;
+ (id)localizedStringWithFormat:(NSString *)format, ...;
+ (id)stringWithCString:(const char *)cString encoding:(NSStringEncoding)enc AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
+ (id)stringWithContentsOfFile:(NSString *)path encoding:(NSStringEncoding)encoding error:(NSError **)error;
+ (id)stringWithContentsOfFile:(NSString *)path usedEncoding:(NSStringEncoding *)enc error:(NSError **)error;
+ (id)stringWithContentsOfURL:(NSURL *)url encoding:(NSStringEncoding)encoding error:(NSError **)error;
+ (id)stringWithContentsOfURL:(NSURL *)url usedEncoding:(NSStringEncoding *)enc error:(NSError **)error;
- (NSComparisonResult)compare:(NSString *)string options:(NSStringCompareOptions)opts range:(NSRange)range locale:(id)locale;
- (NSArray *)componentsSeparatedByCharactersInSet:(NSCharacterSet *)separator;
- (NSString *)decomposedStringWithCanonicalMapping;
- (NSString *)decomposedStringWithCompatibilityMapping;
- (BOOL)getBytes:(void *)bytes maxLength:(NSUInteger)maxLength usedLength:(NSUInteger *)usedLength encoding:(NSStringEncoding)encoding options:(NSStringEncodingConversionOptions)opts range:(NSRange)range remainingRange:(NSRangePointer)leftover;
- (void)getLineStart:(NSUInteger *)lineStart end:(NSUInteger *)end contentsEnd:(NSUInteger *)contentsEnd forRange:(NSRange)range;
- (void)getParagraphStart:(NSUInteger *)paragraphStart end:(NSUInteger *)end contentsEnd:(NSUInteger *)contentsEnd forRange:(NSRange)range;
- (id)initWithBytesNoCopy:(void *)bytes length:(NSUInteger)length encoding:(NSStringEncoding)encoding freeWhenDone:(BOOL)freeBuffer;
- (id)initWithContentsOfFile:(NSString *)path encoding:(NSStringEncoding)encoding error:(NSError **)error;
- (id)initWithContentsOfFile:(NSString *)path usedEncoding:(NSStringEncoding *)enc error:(NSError **)error;
- (id)initWithContentsOfURL:(NSURL *)url encoding:(NSStringEncoding)encoding error:(NSError **)error;
- (id)initWithContentsOfURL:(NSURL *)url usedEncoding:(NSStringEncoding *)enc error:(NSError **)error;
- (id)initWithFormat:(NSString *)format locale:(id)locale arguments:(va_list)argList;
- (id)initWithFormat:(NSString *)format locale:(id)locale, ...;
- (NSInteger)integerValue;
- (NSRange)lineRangeForRange:(NSRange)range;
- (NSComparisonResult)localizedCaseInsensitiveCompare:(NSString *)string;
- (NSComparisonResult)localizedCompare:(NSString *)string;
- (long long)longLongValue;
- (NSUInteger)maximumLengthOfBytesUsingEncoding:(NSStringEncoding)enc;
- (NSRange)paragraphRangeForRange:(NSRange)range;
- (NSString *)precomposedStringWithCanonicalMapping;
- (NSString *)precomposedStringWithCompatibilityMapping;
- (NSRange)rangeOfCharacterFromSet:(NSCharacterSet *)aSet options:(NSStringCompareOptions)opts range:(NSRange)range;
- (NSRange)rangeOfCharacterFromSet:(NSCharacterSet *)aSet options:(NSStringCompareOptions)opts;
- (NSRange)rangeOfComposedCharacterSequenceAtIndex:(NSUInteger)index;
- (NSRange)rangeOfComposedCharacterSequencesForRange:(NSRange)range;
- (NSRange)rangeOfString:(NSString *)string options:(NSStringCompareOptions)opts range:(NSRange)range locale:(NSLocale *)locale;
- (NSString *)stringByFoldingWithOptions:(NSStringCompareOptions)options locale:(NSLocale *)locale;
- (NSString *)stringByReplacingCharactersInRange:(NSRange)range withString:(NSString *)replacement;
- (NSString *)stringByReplacingOccurrencesOfString:(NSString *)target withString:(NSString *)replacement options:(NSStringCompareOptions)opts range:(NSRange)range;
- (NSString *)stringByReplacingOccurrencesOfString:(NSString *)target withString:(NSString *)replacement;
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)atomically encoding:(NSStringEncoding)encoding error:(NSError **)error;
- (BOOL)writeToURL:(NSURL *)url atomically:(BOOL)atomically encoding:(NSStringEncoding)encoding error:(NSError **)error;
#endif
@end

/* Property lists in the text format, and the strings file format. */
@interface NSString (NSExtendedStringPropertyListParsing)
- (id)propertyList;
- (NSDictionary *)propertyListFromStringsFileFormat;
@end

/* The methods that use the default C string encoding. Use the methods
 * that have an encoding argument in place of these. */
@interface NSString (NSStringDeprecated)
- (const char *)cString;
- (const char *)lossyCString;
- (unsigned)cStringLength;
- (void)getCString:(char *)bytes;
- (void)getCString:(char *)bytes maxLength:(unsigned)maxLength;
- (void)getCString:(char *)bytes maxLength:(unsigned)maxLength range:(NSRange)aRange remainingRange:(NSRangePointer)leftoverRange;
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)useAuxiliaryFile;
- (BOOL)writeToURL:(NSURL *)url atomically:(BOOL)atomically;
- (id)initWithContentsOfFile:(NSString *)path;
- (id)initWithContentsOfURL:(NSURL *)url;
+ (id)stringWithContentsOfFile:(NSString *)path;
+ (id)stringWithContentsOfURL:(NSURL *)url;
- (id)initWithCStringNoCopy:(char *)bytes length:(unsigned)length freeWhenDone:(BOOL)freeBuffer;
- (id)initWithCString:(const char *)bytes length:(unsigned)length;
- (id)initWithCString:(const char *)bytes;
+ (id)stringWithCString:(const char *)bytes length:(unsigned)length;
+ (id)stringWithCString:(const char *)bytes;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (NSComparisonResult)localizedStandardCompare:(NSString *)string;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#if NS_BLOCKS_AVAILABLE
- (void)enumerateLinesUsingBlock:(void (^)(NSString *, BOOL *))block;
- (void)enumerateSubstringsInRange:(NSRange)range options:(NSStringEnumerationOptions)opts usingBlock:(void (^)(NSString *, NSRange, NSRange, BOOL *))block;
#endif
#endif
@end

/* A string that can change after it is made. */
@interface NSMutableString : NSString
- (void)replaceCharactersInRange:(NSRange)range withString:(NSString *)aString;
@end

@interface NSMutableString (NSMutableStringExtensionMethods)
- (void)insertString:(NSString *)aString atIndex:(unsigned)loc;
- (void)deleteCharactersInRange:(NSRange)range;
- (void)appendString:(NSString *)aString;
- (void)appendFormat:(NSString *)format, ...;
- (void)setString:(NSString *)aString;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (unsigned)replaceOccurrencesOfString:(NSString *)target withString:(NSString *)replacement options:(NSStringCompareOptions)opts range:(NSRange)searchRange;
#else
- (unsigned)replaceOccurrencesOfString:(NSString *)target withString:(NSString *)replacement options:(unsigned)opts range:(NSRange)searchRange;
#endif
- (id)initWithCapacity:(unsigned)capacity;
+ (id)stringWithCapacity:(unsigned)capacity;
@end

/* The class of string literals that the compiler makes from @"...". */
@interface NSSimpleCString : NSString {
@protected
	char *bytes;
	unsigned int numBytes;
}
@end

@interface NSConstantString : NSSimpleCString
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The class reference that the string literals of the compiler use. */
extern void *_NSConstantStringClassReference;
#endif

