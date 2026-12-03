/*
 * NSData.h: objects that hold a buffer of bytes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSRange.h>

@class NSString, NSError, NSURL;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* Options for the methods that read a data object from a file or a URL. */
enum {
	NSMappedRead = 1,
	NSUncachedRead = 2
};

/* Options for the methods that write a data object to a file or a URL. */
enum {
	NSAtomicWrite = 1
};
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Options for the methods that read a data object. */
enum {
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
	NSDataReadingMappedIfSafe = 1UL << 0,
	NSDataReadingUncached = 1UL << 1,
	NSDataReadingMappedAlways = 1UL << 3,
	NSDataReadingMapped = NSDataReadingMappedIfSafe
#else
	NSDataReadingMapped = 1UL << 0,
	NSDataReadingUncached = 1UL << 1
#endif
};
typedef NSUInteger NSDataReadingOptions;

/* Options for the methods that write a data object. */
enum {
	NSDataWritingAtomic = 1UL << 0
};
typedef NSUInteger NSDataWritingOptions;

/* Options for rangeOfData:options:range:. */
enum {
	NSDataSearchBackwards = 1UL << 0,
	NSDataSearchAnchored = 1UL << 1
};
typedef NSUInteger NSDataSearchOptions;
#endif

/* A buffer of bytes that does not change after it is made. */
@interface NSData : NSObject <NSCopying, NSMutableCopying, NSCoding>
- (unsigned)length;
- (const void *)bytes;
@end

@interface NSData (NSExtendedData)
- (NSString *)description;
- (void)getBytes:(void *)buffer;
- (void)getBytes:(void *)buffer length:(unsigned)length;
- (void)getBytes:(void *)buffer range:(NSRange)range;
- (BOOL)isEqualToData:(NSData *)other;
- (NSData *)subdataWithRange:(NSRange)range;
- (BOOL)writeToFile:(NSString *)path atomically:(BOOL)useAuxiliaryFile;
@end

@interface NSData (NSDataCreation)
+ (id)data;
+ (id)dataWithBytes:(const void *)bytes length:(unsigned)length;
+ (id)dataWithBytesNoCopy:(void *)bytes length:(unsigned)length;
+ (id)dataWithBytesNoCopy:(void *)bytes length:(unsigned)length freeWhenDone:(BOOL)b AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
+ (id)dataWithContentsOfFile:(NSString *)path;
+ (id)dataWithData:(NSData *)data;
- (id)initWithBytes:(const void *)bytes length:(unsigned)length;
- (id)initWithBytesNoCopy:(void *)bytes length:(unsigned)length;
- (id)initWithBytesNoCopy:(void *)bytes length:(unsigned)length freeWhenDone:(BOOL)b AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (id)initWithContentsOfFile:(NSString *)path;
- (id)initWithData:(NSData *)data;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
+ (id)dataWithContentsOfFile:(NSString *)path options:(NSDataReadingOptions)opts error:(NSError **)error;
#else
+ (id)dataWithContentsOfFile:(NSString *)path options:(NSUInteger)opts error:(NSError **)error;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
+ (id)dataWithContentsOfMappedFile:(NSString *)path;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
+ (id)dataWithContentsOfURL:(NSURL *)url options:(NSDataReadingOptions)opts error:(NSError **)error;
#else
+ (id)dataWithContentsOfURL:(NSURL *)url options:(NSUInteger)opts error:(NSError **)error;
#endif
+ (id)dataWithContentsOfURL:(NSURL *)url;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (id)initWithContentsOfFile:(NSString *)path options:(NSDataReadingOptions)opts error:(NSError **)error;
#else
- (id)initWithContentsOfFile:(NSString *)path options:(NSUInteger)opts error:(NSError **)error;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED < 1060
- (id)initWithContentsOfMappedFile:(NSString *)path;
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (id)initWithContentsOfURL:(NSURL *)url options:(NSDataReadingOptions)opts error:(NSError **)error;
#else
- (id)initWithContentsOfURL:(NSURL *)url options:(NSUInteger)opts error:(NSError **)error;
#endif
- (id)initWithContentsOfURL:(NSURL *)url;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (BOOL)writeToFile:(NSString *)path options:(NSDataWritingOptions)opts error:(NSError **)error;
#else
- (BOOL)writeToFile:(NSString *)path options:(NSUInteger)opts error:(NSError **)error;
#endif
- (BOOL)writeToURL:(NSURL *)url atomically:(BOOL)atomically;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (BOOL)writeToURL:(NSURL *)url options:(NSDataWritingOptions)opts error:(NSError **)error;
#else
- (BOOL)writeToURL:(NSURL *)url options:(NSUInteger)opts error:(NSError **)error;
#endif
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (NSRange)rangeOfData:(NSData *)data options:(NSDataSearchOptions)opts range:(NSRange)range;
#endif
@end

/* A buffer of bytes that can change after it is made. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Use the reading options NSDataReadingMapped in place of these methods. */
@interface NSData (NSDeprecated)
+ (id)dataWithContentsOfMappedFile:(NSString *)path;
- (id)initWithContentsOfMappedFile:(NSString *)path;
@end
#endif

@interface NSMutableData : NSData
- (void *)mutableBytes;
- (void)setLength:(unsigned)length;
@end

@interface NSMutableData (NSExtendedMutableData)
- (void)appendBytes:(const void *)bytes length:(unsigned)length;
- (void)appendData:(NSData *)other;
- (void)increaseLengthBy:(unsigned)extraLength;
- (void)replaceBytesInRange:(NSRange)range withBytes:(const void *)bytes;
- (void)resetBytesInRange:(NSRange)range;
- (void)setData:(NSData *)data;
@end

@interface NSMutableData (NSMutableDataCreation)
+ (id)dataWithCapacity:(unsigned)aNumItems;
+ (id)dataWithLength:(unsigned)length;
- (id)initWithCapacity:(unsigned)capacity;
- (id)initWithLength:(unsigned)length;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)replaceBytesInRange:(NSRange)range withBytes:(const void *)bytes length:(NSUInteger)length;
#endif
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060

/* A mutable data object whose bytes the system can discard when they
 * are not in use. */
@interface NSPurgeableData : NSMutableData <NSDiscardableContent> {
@private
	NSUInteger _retro_length;
	int32_t _retro_accessCount;
	uint8_t _retro_private[32];
	void *_retro_reserved;
}
@end
#endif
