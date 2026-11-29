/*
 * NSPortMessage.h: the messages that ports send.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSPort, NSDate, NSArray, NSMutableArray;

/* A message: an identifier, components (data and ports), and two ports. */
@interface NSPortMessage : NSObject {
@private
	NSPort *_retro_localPort;
	NSPort *_retro_remotePort;
	NSMutableArray *_retro_components;
	uint32_t _retro_msgid;
	void *_retro_reserved2;
	void *_retro_reserved;
}
- (id)initWithSendPort:(NSPort *)sendPort receivePort:(NSPort *)replyPort components:(NSArray *)components;
- (NSArray *)components;
- (NSPort *)receivePort;
- (NSPort *)sendPort;
- (BOOL)sendBeforeDate:(NSDate *)date;
- (uint32_t)msgid;
- (void)setMsgid:(uint32_t)msgid;
@end
