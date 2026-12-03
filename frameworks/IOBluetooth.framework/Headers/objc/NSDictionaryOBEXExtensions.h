/*
 * NSDictionaryOBEXExtensions.h: methods that make and read the OBEX
 * header data of a mutable dictionary (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <IOBluetooth/OBEX.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070

/* The OBEX header methods of a mutable dictionary. Each add method
   adds one header and gives an OBEX error code. */
@interface NSMutableDictionary (NSDictionaryOBEXExtensions)

/* Make a dictionary from the OBEX header data in INHEADERSDATA. */
+ (NSMutableDictionary *)dictionaryWithOBEXHeadersData:(const void *)inHeadersData
                                       headersDataSize:(size_t)inDataSize;
+ (NSMutableDictionary *)dictionaryWithOBEXHeadersData:(NSData *)inHeadersData;
+ (NSMutableDictionary *)withOBEXHeadersData:(const void *)inHeadersData
                             headersDataSize:(size_t)inDataSize;

/* Get the OBEX header data of all the headers in the dictionary. */
- (NSMutableData *)getHeaderBytes;

/* Headers with a byte sequence value. */
- (OBEXError)addTargetHeader:(const void *)inHeaderData length:(uint32_t)inHeaderDataLength;
- (OBEXError)addHTTPHeader:(const void *)inHeaderData length:(uint32_t)inHeaderDataLength;
- (OBEXError)addBodyHeader:(const void *)inHeaderData length:(uint32_t)inHeaderDataLength
                 endOfBody:(BOOL)isEndOfBody;
- (OBEXError)addWhoHeader:(const void *)inHeaderData length:(uint32_t)inHeaderDataLength;
- (OBEXError)addConnectionIDHeader:(const void *)inHeaderData length:(uint32_t)inHeaderDataLength;
- (OBEXError)addApplicationParameterHeader:(const void *)inHeaderData length:(uint32_t)inHeaderDataLength;
- (OBEXError)addByteSequenceHeader:(const void *)inHeaderData length:(uint32_t)inHeaderDataLength;
- (OBEXError)addObjectClassHeader:(const void *)inHeaderData length:(uint32_t)inHeaderDataLength;
- (OBEXError)addAuthorizationChallengeHeader:(const void *)inHeaderData length:(uint32_t)inHeaderDataLength;
- (OBEXError)addAuthorizationResponseHeader:(const void *)inHeaderData length:(uint32_t)inHeaderDataLength;
- (OBEXError)addTimeISOHeader:(const void *)inHeaderData length:(uint32_t)inHeaderDataLength;
- (OBEXError)addUserDefinedHeader:(const void *)inHeaderData length:(uint32_t)inHeaderDataLength;
- (OBEXError)addImageDescriptorHeader:(const void *)inHeaderData length:(uint32_t)inHeaderDataLength;

/* Headers with a string value. */
- (OBEXError)addNameHeader:(NSString *)inHeaderString;
- (OBEXError)addDescriptionHeader:(NSString *)inHeaderString;
- (OBEXError)addTypeHeader:(NSString *)inHeaderString;
- (OBEXError)addImageHandleHeader:(NSString *)inHeaderString;

/* Headers with a 4-byte value. */
- (OBEXError)addCountHeader:(uint32_t)inCount;
- (OBEXError)addLengthHeader:(uint32_t)inLength;
- (OBEXError)addTime4ByteHeader:(uint32_t)time4Byte;

@end

#endif
