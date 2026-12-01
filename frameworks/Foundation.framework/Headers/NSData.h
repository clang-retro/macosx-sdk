/*
 * NSData.h: objects that hold a buffer of bytes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSRange.h>

@class NSString;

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
+ (id)dataWithContentsOfFile:(NSString *)path options:(NSUInteger)opts error:(NSError **)error;
+ (id)dataWithContentsOfMappedFile:(NSString *)path;
+ (id)dataWithContentsOfURL:(NSURL *)url options:(NSUInteger)opts error:(NSError **)error;
+ (id)dataWithContentsOfURL:(NSURL *)url;
- (id)initWithContentsOfFile:(NSString *)path options:(NSUInteger)opts error:(NSError **)error;
- (id)initWithContentsOfMappedFile:(NSString *)path;
- (id)initWithContentsOfURL:(NSURL *)url options:(NSUInteger)opts error:(NSError **)error;
- (id)initWithContentsOfURL:(NSURL *)url;
- (BOOL)writeToFile:(NSString *)path options:(NSUInteger)opts error:(NSError **)error;
- (BOOL)writeToURL:(NSURL *)url atomically:(BOOL)atomically;
- (BOOL)writeToURL:(NSURL *)url options:(NSUInteger)opts error:(NSError **)error;
#endif
@end

/* A buffer of bytes that can change after it is made. */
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
