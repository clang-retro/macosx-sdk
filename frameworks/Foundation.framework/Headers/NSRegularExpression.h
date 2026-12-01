/*
 * NSRegularExpression.h: find and replace the matches of a regular
 * expression in a string, and find data such as dates and links in a
 * string (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSString.h>
#import <Foundation/NSTextCheckingResult.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

@class NSArray;

/* Options for the compilation of a regular expression. */
enum {
	NSRegularExpressionCaseInsensitive = 1 << 0,
	NSRegularExpressionAllowCommentsAndWhitespace = 1 << 1,
	NSRegularExpressionIgnoreMetacharacters = 1 << 2,
	NSRegularExpressionDotMatchesLineSeparators = 1 << 3,
	NSRegularExpressionAnchorsMatchLines = 1 << 4,
	NSRegularExpressionUseUnixLineSeparators = 1 << 5,
	NSRegularExpressionUseUnicodeWordBoundaries = 1 << 6
};
typedef NSUInteger NSRegularExpressionOptions;

/* Options for a search with a regular expression. */
enum {
	NSMatchingReportProgress = 1 << 0,
	NSMatchingReportCompletion = 1 << 1,
	NSMatchingAnchored = 1 << 2,
	NSMatchingWithTransparentBounds = 1 << 3,
	NSMatchingWithoutAnchoringBounds = 1 << 4
};
typedef NSUInteger NSMatchingOptions;

/* Flags that the search gives to the block of an enumeration. */
enum {
	NSMatchingProgress = 1 << 0,
	NSMatchingCompleted = 1 << 1,
	NSMatchingHitEnd = 1 << 2,
	NSMatchingRequiredEnd = 1 << 3,
	NSMatchingInternalError = 1 << 4
};
typedef NSUInteger NSMatchingFlags;

/* A compiled regular expression. An instance does not change, thus
 * more than one thread can use it at the same time. */
@interface NSRegularExpression : NSObject <NSCopying, NSCoding> {
@protected
	NSString *_retro_pattern;
	NSUInteger _retro_options;
	void *_retro_internal;
	id _retro_reserved1;
	int32_t _retro_checkout;
	int32_t _retro_reserved2;
}
+ (NSRegularExpression *)regularExpressionWithPattern:(NSString *)pattern options:(NSRegularExpressionOptions)options error:(NSError **)error;
- (id)initWithPattern:(NSString *)pattern options:(NSRegularExpressionOptions)options error:(NSError **)error;
@property (readonly) NSString *pattern;
@property (readonly) NSRegularExpressionOptions options;
@property (readonly) NSUInteger numberOfCaptureGroups;
+ (NSString *)escapedPatternForString:(NSString *)string;
@end

/* Find the matches of a regular expression in a string. */
@interface NSRegularExpression (NSMatching)
#if NS_BLOCKS_AVAILABLE
- (void)enumerateMatchesInString:(NSString *)string options:(NSMatchingOptions)options range:(NSRange)range usingBlock:(void (^)(NSTextCheckingResult *, NSMatchingFlags, BOOL *))block;
#endif
- (NSArray *)matchesInString:(NSString *)string options:(NSMatchingOptions)options range:(NSRange)range;
- (NSUInteger)numberOfMatchesInString:(NSString *)string options:(NSMatchingOptions)options range:(NSRange)range;
- (NSTextCheckingResult *)firstMatchInString:(NSString *)string options:(NSMatchingOptions)options range:(NSRange)range;
- (NSRange)rangeOfFirstMatchInString:(NSString *)string options:(NSMatchingOptions)options range:(NSRange)range;
@end

/* Replace the matches of a regular expression with a template. */
@interface NSRegularExpression (NSReplacement)
- (NSString *)stringByReplacingMatchesInString:(NSString *)string options:(NSMatchingOptions)options range:(NSRange)range withTemplate:(NSString *)templ;
- (NSUInteger)replaceMatchesInString:(NSMutableString *)string options:(NSMatchingOptions)options range:(NSRange)range withTemplate:(NSString *)templ;
- (NSString *)replacementStringForResult:(NSTextCheckingResult *)result inString:(NSString *)string offset:(NSInteger)offset template:(NSString *)templ;
+ (NSString *)escapedTemplateForString:(NSString *)string;
@end

/* A regular expression that finds the data of the text checking types,
 * for example dates, addresses, links and phone numbers. */
@interface NSDataDetector : NSRegularExpression {
@protected
	NSTextCheckingTypes _retro_types;
}
+ (NSDataDetector *)dataDetectorWithTypes:(NSTextCheckingTypes)checkingTypes error:(NSError **)error;
- (id)initWithTypes:(NSTextCheckingTypes)checkingTypes error:(NSError **)error;
@property (readonly) NSTextCheckingTypes checkingTypes;
@end

#endif
