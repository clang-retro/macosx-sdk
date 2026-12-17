/*
 * TKTLVRecord.h: tag, length and value records in the BER, simple and
 * compact formats (macOS 10.10 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CryptoTokenKit documentation.
 */
#import <CryptoTokenKit/TKError.h>

typedef uint64_t TKTLVTag;

/* The base class of a TLV record. */
@interface TKTLVRecord : NSObject
@property (readonly) TKTLVTag tag;
@property (readonly, copy) NSData *value;
@property (readonly, copy) NSData *data;
+ (instancetype)recordFromData:(NSData *)data;
+ (NSArray *)sequenceOfRecordsFromData:(NSData *)data;
@end

/* A record in the BER-TLV format. */
@interface TKBERTLVRecord : TKTLVRecord
+ (NSData *)dataForTag:(TKTLVTag)tag;
- (instancetype)initWithTag:(TKTLVTag)tag value:(NSData *)value;
- (instancetype)initWithTag:(TKTLVTag)tag records:(NSArray *)records;
@end

/* A record in the simple TLV format. */
@interface TKSimpleTLVRecord : TKTLVRecord
- (instancetype)initWithTag:(UInt8)tag value:(NSData *)value;
@end

/* A record in the compact TLV format. */
@interface TKCompactTLVRecord : TKTLVRecord
- (instancetype)initWithTag:(UInt8)tag value:(NSData *)value;
@end
