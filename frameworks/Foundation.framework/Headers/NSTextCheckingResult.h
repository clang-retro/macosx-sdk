/*
 * NSTextCheckingResult.h: the results of a check of a text, for example
 * a spelling error, a date or a link (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSRange.h>
#import <Foundation/NSDate.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

@class NSString, NSArray, NSDictionary, NSTimeZone, NSOrthography, NSURL;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class NSRegularExpression;
#endif

/* The kinds of text checking. */
enum {
	NSTextCheckingTypeOrthography = 1ULL << 0,
	NSTextCheckingTypeSpelling = 1ULL << 1,
	NSTextCheckingTypeGrammar = 1ULL << 2,
	NSTextCheckingTypeDate = 1ULL << 3,
	NSTextCheckingTypeAddress = 1ULL << 4,
	NSTextCheckingTypeLink = 1ULL << 5,
	NSTextCheckingTypeQuote = 1ULL << 6,
	NSTextCheckingTypeDash = 1ULL << 7,
	NSTextCheckingTypeReplacement = 1ULL << 8,
	NSTextCheckingTypeCorrection = 1ULL << 9
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	,
	NSTextCheckingTypeRegularExpression = 1ULL << 10,
	NSTextCheckingTypePhoneNumber = 1ULL << 11,
	NSTextCheckingTypeTransitInformation = 1ULL << 12
#endif
};
typedef uint64_t NSTextCheckingType;

/* The system types use the low 32 bits. Custom types use the high 32 bits. */
enum {
	NSTextCheckingAllSystemTypes = 0xffffffffULL,
	NSTextCheckingAllCustomTypes = 0xffffffffULL << 32,
	NSTextCheckingAllTypes = (NSTextCheckingAllSystemTypes | NSTextCheckingAllCustomTypes)
};
typedef uint64_t NSTextCheckingTypes;

/* One result of a check: its kind and the range of the text. */
@interface NSTextCheckingResult : NSObject <NSCopying, NSCoding>
@property (readonly) NSTextCheckingType resultType;
@property (readonly) NSRange range;
@end

/* The properties that only some kinds of results have. */
@interface NSTextCheckingResult (NSTextCheckingResultOptional)
@property (readonly) NSOrthography *orthography;
@property (readonly) NSArray *grammarDetails;
@property (readonly) NSDate *date;
@property (readonly) NSTimeZone *timeZone;
@property (readonly) NSTimeInterval duration;
@property (readonly) NSDictionary *addressComponents;
@property (readonly) NSURL *URL;
@property (readonly) NSString *replacementString;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@property (readonly) NSDictionary *components;
@property (readonly) NSRegularExpression *regularExpression;
@property (readonly) NSString *phoneNumber;
@property (readonly) NSUInteger numberOfRanges;
- (NSRange)rangeAtIndex:(NSUInteger)idx;
- (NSTextCheckingResult *)resultByAdjustingRangesWithOffset:(NSInteger)offset;
#endif
@end

/* The keys of the components of an address result. */
FOUNDATION_EXPORT NSString * const NSTextCheckingNameKey;
FOUNDATION_EXPORT NSString * const NSTextCheckingJobTitleKey;
FOUNDATION_EXPORT NSString * const NSTextCheckingOrganizationKey;
FOUNDATION_EXPORT NSString * const NSTextCheckingStreetKey;
FOUNDATION_EXPORT NSString * const NSTextCheckingCityKey;
FOUNDATION_EXPORT NSString * const NSTextCheckingStateKey;
FOUNDATION_EXPORT NSString * const NSTextCheckingZIPKey;
FOUNDATION_EXPORT NSString * const NSTextCheckingCountryKey;
FOUNDATION_EXPORT NSString * const NSTextCheckingPhoneKey;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The keys of the components of a transit information result. */
FOUNDATION_EXPORT NSString * const NSTextCheckingAirlineKey;
FOUNDATION_EXPORT NSString * const NSTextCheckingFlightKey;
#endif

/* Make the results of each kind. */
@interface NSTextCheckingResult (NSTextCheckingResultCreation)
+ (NSTextCheckingResult *)orthographyCheckingResultWithRange:(NSRange)range orthography:(NSOrthography *)orthography;
+ (NSTextCheckingResult *)spellCheckingResultWithRange:(NSRange)range;
+ (NSTextCheckingResult *)grammarCheckingResultWithRange:(NSRange)range details:(NSArray *)array;
+ (NSTextCheckingResult *)dateCheckingResultWithRange:(NSRange)range date:(NSDate *)date;
+ (NSTextCheckingResult *)dateCheckingResultWithRange:(NSRange)range date:(NSDate *)date timeZone:(NSTimeZone *)timeZone duration:(NSTimeInterval)ti;
+ (NSTextCheckingResult *)addressCheckingResultWithRange:(NSRange)range components:(NSDictionary *)dict;
+ (NSTextCheckingResult *)linkCheckingResultWithRange:(NSRange)range URL:(NSURL *)url;
+ (NSTextCheckingResult *)quoteCheckingResultWithRange:(NSRange)range replacementString:(NSString *)string;
+ (NSTextCheckingResult *)dashCheckingResultWithRange:(NSRange)range replacementString:(NSString *)string;
+ (NSTextCheckingResult *)replacementCheckingResultWithRange:(NSRange)range replacementString:(NSString *)string;
+ (NSTextCheckingResult *)correctionCheckingResultWithRange:(NSRange)range replacementString:(NSString *)string;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
+ (NSTextCheckingResult *)regularExpressionCheckingResultWithRanges:(NSRangePointer)ranges count:(NSUInteger)count regularExpression:(NSRegularExpression *)regularExpression;
+ (NSTextCheckingResult *)phoneNumberCheckingResultWithRange:(NSRange)range phoneNumber:(NSString *)phoneNumber;
+ (NSTextCheckingResult *)transitInformationCheckingResultWithRange:(NSRange)range components:(NSDictionary *)components;
#endif
@end

#endif
