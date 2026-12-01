/*
 * NSRange.h: ranges of indexes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Foundation/NSValue.h>

@class NSString;

typedef struct _NSRange {
	unsigned int location;
	unsigned int length;
} NSRange;

typedef NSRange *NSRangePointer;

/* Return the range with LOC and LEN. */
FOUNDATION_STATIC_INLINE NSRange NSMakeRange(unsigned int loc, unsigned int len)
{
	NSRange r;
	r.location = loc;
	r.length = len;
	return r;
}

/* Return the index after the last index of RANGE. */
FOUNDATION_STATIC_INLINE unsigned int NSMaxRange(NSRange range)
{
	return range.location + range.length;
}

/* Return YES when LOC is in RANGE. */
FOUNDATION_STATIC_INLINE BOOL NSLocationInRange(unsigned int loc, NSRange range)
{
	return loc - range.location < range.length;
}

/* Return YES when RANGE1 and RANGE2 are the same. */
FOUNDATION_STATIC_INLINE BOOL NSEqualRanges(NSRange range1, NSRange range2)
{
	return range1.location == range2.location && range1.length == range2.length;
}

FOUNDATION_EXPORT NSRange NSUnionRange(NSRange range1, NSRange range2);
FOUNDATION_EXPORT NSRange NSIntersectionRange(NSRange range1, NSRange range2);
FOUNDATION_EXPORT NSString *NSStringFromRange(NSRange range);
FOUNDATION_EXPORT NSRange NSRangeFromString(NSString *aString);

/* NSValue objects that hold a range. */
@interface NSValue (NSValueRangeExtensions)
+ (NSValue *)valueWithRange:(NSRange)range;
- (NSRange)rangeValue;
@end
