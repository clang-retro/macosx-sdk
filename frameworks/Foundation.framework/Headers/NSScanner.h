/*
 * NSScanner.h: read numbers and strings from a string.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSString, NSCharacterSet, NSDictionary;

/* Reads values in sequence from a string. */
@interface NSScanner : NSObject <NSCopying>
- (NSString *)string;
- (NSUInteger)scanLocation;
- (void)setScanLocation:(NSUInteger)pos;
- (void)setCharactersToBeSkipped:(NSCharacterSet *)set;
- (void)setCaseSensitive:(BOOL)flag;
- (void)setLocale:(id)locale;
@end

@interface NSScanner (NSExtendedScanner)
- (NSCharacterSet *)charactersToBeSkipped;
- (BOOL)caseSensitive;
- (id)locale;
- (BOOL)scanInt:(int *)value;
- (BOOL)scanInteger:(NSInteger *)value AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)scanHexLongLong:(unsigned long long *)result AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)scanHexFloat:(float *)result AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)scanHexDouble:(double *)result AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)scanHexInt:(unsigned *)value;
- (BOOL)scanLongLong:(long long *)value;
- (BOOL)scanFloat:(float *)value;
- (BOOL)scanDouble:(double *)value;
- (BOOL)scanString:(NSString *)string intoString:(NSString **)value;
- (BOOL)scanCharactersFromSet:(NSCharacterSet *)set intoString:(NSString **)value;
- (BOOL)scanUpToString:(NSString *)string intoString:(NSString **)value;
- (BOOL)scanUpToCharactersFromSet:(NSCharacterSet *)set intoString:(NSString **)value;
- (BOOL)isAtEnd;
- (id)initWithString:(NSString *)string;
+ (id)scannerWithString:(NSString *)string;
+ (id)localizedScannerWithString:(NSString *)string;
@end
