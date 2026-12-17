/*
 * TKSmartCardATR.h: the answer to reset of a smart card.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CryptoTokenKit documentation.
 */
#import <CryptoTokenKit/TKTLVRecord.h>

/* The transmission protocols of a smart card. */
enum {
	TKSmartCardProtocolNone = 0,
	TKSmartCardProtocolT0 = 1 << 0,
	TKSmartCardProtocolT1 = 1 << 1,
	TKSmartCardProtocolT15 = 1 << 15,
	TKSmartCardProtocolAny = (1 << 16) - 1
};
typedef NSUInteger TKSmartCardProtocol;

/* One interface group of the answer to reset. */
@interface TKSmartCardATRInterfaceGroup : NSObject
@property (readonly) NSNumber *TA;
@property (readonly) NSNumber *TB;
@property (readonly) NSNumber *TC;
@property (readonly) NSNumber *protocol;
@end

/* The answer to reset of a smart card. */
@interface TKSmartCardATR : NSObject
- (instancetype)initWithBytes:(NSData *)bytes;
- (instancetype)initWithSource:(int (^)(void))source;
@property (readonly) NSData *bytes;
@property (readonly) NSArray *protocols;
- (TKSmartCardATRInterfaceGroup *)interfaceGroupAtIndex:(NSInteger)index;
- (TKSmartCardATRInterfaceGroup *)interfaceGroupForProtocol:(TKSmartCardProtocol)protocol;
@property (readonly) NSData *historicalBytes;
@property (readonly) NSArray *historicalRecords;
@end
