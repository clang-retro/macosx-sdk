/*
 * TKSmartCard.h: smart card readers (slots), smart cards and the
 * object that finds the readers (macOS 10.10 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CryptoTokenKit documentation.
 */
#import <CryptoTokenKit/TKSmartCardATR.h>

@class TKSmartCard;

/* The state of a slot. */
enum {
	TKSmartCardSlotStateMissing = 0,
	TKSmartCardSlotStateEmpty = 1,
	TKSmartCardSlotStateProbing = 2,
	TKSmartCardSlotStateMuteCard = 3,
	TKSmartCardSlotStateValidCard = 4
};
typedef NSInteger TKSmartCardSlotState;

/* The object that finds the slots. */
@interface TKSmartCardSlotManager : NSObject
+ (TKSmartCardSlotManager *)defaultManager;
@property (readonly) NSArray *slotNames;
- (void)getSlotWithName:(NSString *)name reply:(void (^)(id slot))reply;
@end

/* A smart card reader. */
@interface TKSmartCardSlot : NSObject
@property (readonly) TKSmartCardSlotState state;
@property (readonly) TKSmartCardATR *ATR;
@property (readonly) NSString *name;
@property (readonly) NSInteger maxInputLength;
@property (readonly) NSInteger maxOutputLength;
- (TKSmartCard *)makeSmartCard;
@end

/* A smart card in a slot. */
@interface TKSmartCard : NSObject
@property (readonly) TKSmartCardSlot *slot;
@property (readonly) BOOL valid;
@property TKSmartCardProtocol allowedProtocols;
@property (readonly) TKSmartCardProtocol currentProtocol;
@property BOOL sensitive;
@property (retain) id context;
- (void)beginSessionWithReply:(void (^)(BOOL success, NSError *error))reply;
- (void)transmitRequest:(NSData *)request reply:(void (^)(NSData *response, NSError *error))reply;
- (void)endSession;
@property UInt8 cla;
@property BOOL useExtendedLength;
@property BOOL useCommandChaining;
- (void)sendIns:(UInt8)ins p1:(UInt8)p1 p2:(UInt8)p2 data:(NSData *)requestData
		le:(NSNumber *)le reply:(void (^)(NSData *replyData, UInt16 sw, NSError *error))reply;
@end
