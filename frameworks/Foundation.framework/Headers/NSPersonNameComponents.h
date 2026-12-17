/*
 * NSPersonNameComponents.h: the parts of the name of a person, and a
 * formatter that makes a string from them (10.11 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSFormatter.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101100
@class NSString;

@interface NSPersonNameComponents : NSObject <NSCopying, NSSecureCoding>
@property (copy) NSString *namePrefix;
@property (copy) NSString *givenName;
@property (copy) NSString *middleName;
@property (copy) NSString *familyName;
@property (copy) NSString *nameSuffix;
@property (copy) NSString *nickname;
@property (copy) NSPersonNameComponents *phoneticRepresentation;
@end

/* The length of a formatted name. */
enum {
	NSPersonNameComponentsFormatterStyleDefault = 0,
	NSPersonNameComponentsFormatterStyleShort = 1,
	NSPersonNameComponentsFormatterStyleMedium = 2,
	NSPersonNameComponentsFormatterStyleLong = 3,
	NSPersonNameComponentsFormatterStyleAbbreviated = 4
};
typedef NSInteger NSPersonNameComponentsFormatterStyle;

/* The options of a formatter. */
enum {
	NSPersonNameComponentsFormatterPhonetic = (1UL << 1)
};
typedef NSUInteger NSPersonNameComponentsFormatterOptions;

@interface NSPersonNameComponentsFormatter : NSFormatter
@property NSPersonNameComponentsFormatterStyle style;
@property (getter=isPhonetic) BOOL phonetic;
+ (NSString *)localizedStringFromPersonNameComponents:(NSPersonNameComponents *)components
		style:(NSPersonNameComponentsFormatterStyle)nameFormatStyle
		options:(NSPersonNameComponentsFormatterOptions)nameOptions;
- (NSString *)stringFromPersonNameComponents:(NSPersonNameComponents *)components;
- (NSPersonNameComponents *)personNameComponentsFromString:(NSString *)string;
@end
#endif
