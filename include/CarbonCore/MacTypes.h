/*
 * MacTypes.h: the basic types of the Mac OS interfaces (Carbon Core).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Carbon documentation.
 *
 * CoreFoundation's CFBase.h includes this file as
 * <CarbonCore/MacTypes.h>. On Mac OS X 10.0 to 10.5 for 32-bit
 * processors, the 32-bit types are long.
 */
#ifndef __MACTYPES__
#define __MACTYPES__

#include <stdint.h>
#include <stdbool.h>

#ifndef NULL
#ifdef __cplusplus
#define NULL 0
#else
#define NULL ((void *)0)
#endif
#endif

#ifndef nil
#ifdef __cplusplus
#define nil NULL
#else
#define nil ((void *)0)
#endif
#endif

typedef unsigned char UInt8;
typedef signed char SInt8;
typedef unsigned short UInt16;
typedef signed short SInt16;
typedef unsigned long UInt32;
typedef signed long SInt32;
typedef uint64_t UInt64;
typedef int64_t SInt64;

/* 64-bit integers as two 32-bit halves, most significant first. */
typedef struct wide {
#if defined(__BIG_ENDIAN__)
	SInt32 hi;
	UInt32 lo;
#else
	UInt32 lo;
	SInt32 hi;
#endif
} wide;

typedef struct UnsignedWide {
#if defined(__BIG_ENDIAN__)
	UInt32 hi;
	UInt32 lo;
#else
	UInt32 lo;
	UInt32 hi;
#endif
} UnsignedWide;

typedef long Fixed;
typedef Fixed *FixedPtr;
typedef long Fract;
typedef Fract *FractPtr;
typedef unsigned long UnsignedFixed;
typedef short ShortFixed;

typedef float Float32;
typedef double Float64;

typedef char *Ptr;
typedef Ptr *Handle;
typedef long Size;

typedef SInt16 OSErr;
typedef SInt32 OSStatus;
typedef void *LogicalAddress;
typedef const void *ConstLogicalAddress;
typedef void *PhysicalAddress;
typedef UInt8 *BytePtr;
typedef unsigned long ByteCount;
typedef unsigned long ByteOffset;
typedef SInt32 Duration;
typedef UnsignedWide AbsoluteTime;
typedef UInt32 OptionBits;
typedef unsigned long ItemCount;
typedef UInt32 PBVersion;
typedef SInt16 ScriptCode;
typedef SInt16 LangCode;
typedef SInt16 RegionCode;
typedef UInt32 FourCharCode;
typedef FourCharCode OSType;
typedef FourCharCode ResType;
typedef OSType *OSTypePtr;
typedef ResType *ResTypePtr;

typedef unsigned char Boolean;

typedef long (*ProcPtr)(void);
typedef ProcPtr UniversalProcPtr;
typedef ProcPtr *ProcHandle;
typedef UniversalProcPtr *UniversalProcHandle;

typedef void *PRefCon;
typedef void *URefCon;
typedef void *SRefCon;

enum {
	noErr = 0
};

enum {
	kNilOptions = 0
};

#define kInvalidID 0

enum {
	kVariableLengthArray = 1
};

enum {
	kUnknownType = 0x3F3F3F3F /* '????' */
};

/* Unicode text: UTF-16 code units and their counts. */
typedef UInt32 UnicodeScalarValue;
typedef UInt32 UTF32Char;
typedef UInt16 UniChar;
typedef UInt16 UTF16Char;
typedef UInt8 UTF8Char;
typedef UniChar *UniCharPtr;
typedef unsigned long UniCharCount;
typedef UniCharCount *UniCharCountPtr;

/* Pascal strings: a length byte, then the characters. */
typedef unsigned char Str255[256];
typedef unsigned char Str63[64];
typedef unsigned char Str32[33];
typedef unsigned char Str31[32];
typedef unsigned char Str27[28];
typedef unsigned char Str15[16];
typedef unsigned char Str32Field[34];
typedef unsigned char *StringPtr;
typedef StringPtr *StringHandle;
typedef const unsigned char *ConstStringPtr;
typedef const unsigned char *ConstStr255Param;
typedef const unsigned char *ConstStr63Param;
typedef const unsigned char *ConstStr32Param;
typedef const unsigned char *ConstStr31Param;
typedef const unsigned char *ConstStr27Param;
typedef const unsigned char *ConstStr15Param;

/* A point and a rectangle of QuickDraw: vertical coordinate first. */
typedef struct Point {
	short v;
	short h;
} Point;
typedef Point *PointPtr;

typedef struct Rect {
	short top;
	short left;
	short bottom;
	short right;
} Rect;
typedef Rect *RectPtr;

typedef struct FixedPoint {
	Fixed x;
	Fixed y;
} FixedPoint;

typedef struct FixedRect {
	Fixed left;
	Fixed top;
	Fixed right;
	Fixed bottom;
} FixedRect;

typedef short CharParameter;
typedef unsigned char Style;
typedef short StyleParameter;
typedef Style StyleField;
typedef long TimeValue;
typedef long TimeScale;
typedef wide CompTimeValue;
typedef SInt64 TimeValue64;

typedef struct NumVersion {
#if defined(__BIG_ENDIAN__)
	UInt8 majorRev;
	UInt8 minorAndBugRev;
	UInt8 stage;
	UInt8 nonRelRev;
#else
	UInt8 nonRelRev;
	UInt8 stage;
	UInt8 minorAndBugRev;
	UInt8 majorRev;
#endif
} NumVersion;

typedef UInt32 TextEncoding;

#endif
