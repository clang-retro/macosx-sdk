/*
 * NSByteCountFormatter.h: a formatter that converts a number of bytes to
 * a string such as "1.5 MB" (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSFormatter.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080

/* The units that the formatter can use. */
enum {
	NSByteCountFormatterUseDefault = 0,
	NSByteCountFormatterUseBytes = 1UL << 0,
	NSByteCountFormatterUseKB = 1UL << 1,
	NSByteCountFormatterUseMB = 1UL << 2,
	NSByteCountFormatterUseGB = 1UL << 3,
	NSByteCountFormatterUseTB = 1UL << 4,
	NSByteCountFormatterUsePB = 1UL << 5,
	NSByteCountFormatterUseEB = 1UL << 6,
	NSByteCountFormatterUseZB = 1UL << 7,
	NSByteCountFormatterUseYBOrHigher = 0x0FFUL << 8,
	NSByteCountFormatterUseAll = 0x0FFFFUL
};
typedef NSUInteger NSByteCountFormatterUnits;

/* How the formatter counts: 1000 or 1024 bytes to a kilobyte. */
enum {
	NSByteCountFormatterCountStyleFile = 0,
	NSByteCountFormatterCountStyleMemory = 1,
	NSByteCountFormatterCountStyleDecimal = 2,
	NSByteCountFormatterCountStyleBinary = 3
};
typedef NSInteger NSByteCountFormatterCountStyle;

/* A formatter for a number of bytes. */
@interface NSByteCountFormatter : NSFormatter {
@private
	unsigned int _retro_NSByteCountFormatter_reserved[8];
}

/* Return a string for BYTECOUNT with COUNTSTYLE and the default settings. */
+ (NSString *)stringFromByteCount:(long long)byteCount countStyle:(NSByteCountFormatterCountStyle)countStyle;
/* Return a string for BYTECOUNT with the settings of the receiver. */
- (NSString *)stringFromByteCount:(long long)byteCount;

@property NSByteCountFormatterUnits allowedUnits;
@property NSByteCountFormatterCountStyle countStyle;
@property BOOL allowsNonnumericFormatting;
@property BOOL includesUnit;
@property BOOL includesCount;
@property BOOL includesActualByteCount;
@property(getter=isAdaptive) BOOL adaptive;
@property BOOL zeroPadsFractionDigits;

@end

#endif
