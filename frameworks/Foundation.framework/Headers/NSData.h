/*
 * NSData.h: objects that hold a buffer of bytes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSRange.h>

@class NSString;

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
@end
