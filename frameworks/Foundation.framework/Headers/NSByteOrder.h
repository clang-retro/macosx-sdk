/*
 * NSByteOrder.h: change the byte order of integers and floating-point values.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation. The functions
 * are inline and use the functions of CFByteOrder.h.
 */
#import <Foundation/NSObjCRuntime.h>
#include <CoreFoundation/CFByteOrder.h>

enum {
	NS_UnknownByteOrder = CFByteOrderUnknown,
	NS_LittleEndian = CFByteOrderLittleEndian,
	NS_BigEndian = CFByteOrderBigEndian
};

/* A float or a double with its bytes in the other order. */
typedef struct { unsigned long v; } NSSwappedFloat;
typedef struct { unsigned long long v; } NSSwappedDouble;

/* Return the byte order of the computer. */
FOUNDATION_STATIC_INLINE long NSHostByteOrder(void) { return CFByteOrderGetCurrent(); }

/* Return the 16-bit value with its bytes in the other order. */
FOUNDATION_STATIC_INLINE unsigned short NSSwapShort(unsigned short inv) { return CFSwapInt16(inv); }
/* Return the 32-bit value with its bytes in the other order. */
FOUNDATION_STATIC_INLINE unsigned int NSSwapInt(unsigned int inv) { return CFSwapInt32(inv); }
/* Return the 32-bit long with its bytes in the other order. */
FOUNDATION_STATIC_INLINE unsigned long NSSwapLong(unsigned long inv) { return CFSwapInt32(inv); }
/* Return the 64-bit value with its bytes in the other order. */
FOUNDATION_STATIC_INLINE unsigned long long NSSwapLongLong(unsigned long long inv) { return CFSwapInt64(inv); }
/* Change a big-endian 16-bit value to the host order. */
FOUNDATION_STATIC_INLINE unsigned short NSSwapBigShortToHost(unsigned short x) { return CFSwapInt16BigToHost(x); }
/* Change a big-endian 32-bit value to the host order. */
FOUNDATION_STATIC_INLINE unsigned int NSSwapBigIntToHost(unsigned int x) { return CFSwapInt32BigToHost(x); }
/* Change a big-endian 32-bit long to the host order. */
FOUNDATION_STATIC_INLINE unsigned long NSSwapBigLongToHost(unsigned long x) { return CFSwapInt32BigToHost(x); }
/* Change a big-endian 64-bit value to the host order. */
FOUNDATION_STATIC_INLINE unsigned long long NSSwapBigLongLongToHost(unsigned long long x) { return CFSwapInt64BigToHost(x); }
/* Change a 16-bit value from the host order to big-endian. */
FOUNDATION_STATIC_INLINE unsigned short NSSwapHostShortToBig(unsigned short x) { return CFSwapInt16HostToBig(x); }
/* Change a 32-bit value from the host order to big-endian. */
FOUNDATION_STATIC_INLINE unsigned int NSSwapHostIntToBig(unsigned int x) { return CFSwapInt32HostToBig(x); }
/* Change a 32-bit long from the host order to big-endian. */
FOUNDATION_STATIC_INLINE unsigned long NSSwapHostLongToBig(unsigned long x) { return CFSwapInt32HostToBig(x); }
/* Change a 64-bit value from the host order to big-endian. */
FOUNDATION_STATIC_INLINE unsigned long long NSSwapHostLongLongToBig(unsigned long long x) { return CFSwapInt64HostToBig(x); }
/* Change a little-endian 16-bit value to the host order. */
FOUNDATION_STATIC_INLINE unsigned short NSSwapLittleShortToHost(unsigned short x) { return CFSwapInt16LittleToHost(x); }
/* Change a little-endian 32-bit value to the host order. */
FOUNDATION_STATIC_INLINE unsigned int NSSwapLittleIntToHost(unsigned int x) { return CFSwapInt32LittleToHost(x); }
/* Change a little-endian 32-bit long to the host order. */
FOUNDATION_STATIC_INLINE unsigned long NSSwapLittleLongToHost(unsigned long x) { return CFSwapInt32LittleToHost(x); }
/* Change a little-endian 64-bit value to the host order. */
FOUNDATION_STATIC_INLINE unsigned long long NSSwapLittleLongLongToHost(unsigned long long x) { return CFSwapInt64LittleToHost(x); }
/* Change a 16-bit value from the host order to little-endian. */
FOUNDATION_STATIC_INLINE unsigned short NSSwapHostShortToLittle(unsigned short x) { return CFSwapInt16HostToLittle(x); }
/* Change a 32-bit value from the host order to little-endian. */
FOUNDATION_STATIC_INLINE unsigned int NSSwapHostIntToLittle(unsigned int x) { return CFSwapInt32HostToLittle(x); }
/* Change a 32-bit long from the host order to little-endian. */
FOUNDATION_STATIC_INLINE unsigned long NSSwapHostLongToLittle(unsigned long x) { return CFSwapInt32HostToLittle(x); }
/* Change a 64-bit value from the host order to little-endian. */
FOUNDATION_STATIC_INLINE unsigned long long NSSwapHostLongLongToLittle(unsigned long long x) { return CFSwapInt64HostToLittle(x); }
/* Return the float as a swapped float, with no change to its bytes. */
FOUNDATION_STATIC_INLINE NSSwappedFloat NSConvertHostFloatToSwapped(float x) { union { float f; NSSwappedFloat s; } u; u.f = x; return u.s; }
/* Return the swapped float as a float, with no change to its bytes. */
FOUNDATION_STATIC_INLINE float NSConvertSwappedFloatToHost(NSSwappedFloat x) { union { float f; NSSwappedFloat s; } u; u.s = x; return u.f; }
/* Return the double as a swapped double, with no change to its bytes. */
FOUNDATION_STATIC_INLINE NSSwappedDouble NSConvertHostDoubleToSwapped(double x) { union { double d; NSSwappedDouble s; } u; u.d = x; return u.s; }
/* Return the swapped double as a double, with no change to its bytes. */
FOUNDATION_STATIC_INLINE double NSConvertSwappedDoubleToHost(NSSwappedDouble x) { union { double d; NSSwappedDouble s; } u; u.s = x; return u.d; }
/* Return the swapped float with its bytes in the other order. */
FOUNDATION_STATIC_INLINE NSSwappedFloat NSSwapFloat(NSSwappedFloat x) { x.v = NSSwapLong(x.v); return x; }
/* Return the swapped double with its bytes in the other order. */
FOUNDATION_STATIC_INLINE NSSwappedDouble NSSwapDouble(NSSwappedDouble x) { x.v = NSSwapLongLong(x.v); return x; }
#if defined(__BIG_ENDIAN__)
/* Change a big-endian double to the host order. */
FOUNDATION_STATIC_INLINE double NSSwapBigDoubleToHost(NSSwappedDouble x) { return NSConvertSwappedDoubleToHost(x); }
/* Change a big-endian float to the host order. */
FOUNDATION_STATIC_INLINE float NSSwapBigFloatToHost(NSSwappedFloat x) { return NSConvertSwappedFloatToHost(x); }
/* Change a double from the host order to big-endian. */
FOUNDATION_STATIC_INLINE NSSwappedDouble NSSwapHostDoubleToBig(double x) { return NSConvertHostDoubleToSwapped(x); }
/* Change a float from the host order to big-endian. */
FOUNDATION_STATIC_INLINE NSSwappedFloat NSSwapHostFloatToBig(float x) { return NSConvertHostFloatToSwapped(x); }
/* Change a little-endian double to the host order. */
FOUNDATION_STATIC_INLINE double NSSwapLittleDoubleToHost(NSSwappedDouble x) { return NSConvertSwappedDoubleToHost(NSSwapDouble(x)); }
/* Change a little-endian float to the host order. */
FOUNDATION_STATIC_INLINE float NSSwapLittleFloatToHost(NSSwappedFloat x) { return NSConvertSwappedFloatToHost(NSSwapFloat(x)); }
/* Change a double from the host order to little-endian. */
FOUNDATION_STATIC_INLINE NSSwappedDouble NSSwapHostDoubleToLittle(double x) { return NSSwapDouble(NSConvertHostDoubleToSwapped(x)); }
/* Change a float from the host order to little-endian. */
FOUNDATION_STATIC_INLINE NSSwappedFloat NSSwapHostFloatToLittle(float x) { return NSSwapFloat(NSConvertHostFloatToSwapped(x)); }
#else
/* Change a big-endian double to the host order. */
FOUNDATION_STATIC_INLINE double NSSwapBigDoubleToHost(NSSwappedDouble x) { return NSConvertSwappedDoubleToHost(NSSwapDouble(x)); }
/* Change a big-endian float to the host order. */
FOUNDATION_STATIC_INLINE float NSSwapBigFloatToHost(NSSwappedFloat x) { return NSConvertSwappedFloatToHost(NSSwapFloat(x)); }
/* Change a double from the host order to big-endian. */
FOUNDATION_STATIC_INLINE NSSwappedDouble NSSwapHostDoubleToBig(double x) { return NSSwapDouble(NSConvertHostDoubleToSwapped(x)); }
/* Change a float from the host order to big-endian. */
FOUNDATION_STATIC_INLINE NSSwappedFloat NSSwapHostFloatToBig(float x) { return NSSwapFloat(NSConvertHostFloatToSwapped(x)); }
/* Change a little-endian double to the host order. */
FOUNDATION_STATIC_INLINE double NSSwapLittleDoubleToHost(NSSwappedDouble x) { return NSConvertSwappedDoubleToHost(x); }
/* Change a little-endian float to the host order. */
FOUNDATION_STATIC_INLINE float NSSwapLittleFloatToHost(NSSwappedFloat x) { return NSConvertSwappedFloatToHost(x); }
/* Change a double from the host order to little-endian. */
FOUNDATION_STATIC_INLINE NSSwappedDouble NSSwapHostDoubleToLittle(double x) { return NSConvertHostDoubleToSwapped(x); }
/* Change a float from the host order to little-endian. */
FOUNDATION_STATIC_INLINE NSSwappedFloat NSSwapHostFloatToLittle(float x) { return NSConvertHostFloatToSwapped(x); }
#endif
