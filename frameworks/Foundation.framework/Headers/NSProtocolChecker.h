/*
 * NSProtocolChecker.h: a proxy that passes on only the messages of a
 * protocol.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSProxy.h>

@class Protocol;

/* A proxy that sends to its target only the methods of one protocol. */
@interface NSProtocolChecker : NSProxy
- (Protocol *)protocol;
- (NSObject *)target;
@end

@interface NSProtocolChecker (NSProtocolCheckerCreation)
+ (id)protocolCheckerWithTarget:(NSObject *)anObject protocol:(Protocol *)aProtocol;
- (id)initWithTarget:(NSObject *)anObject protocol:(Protocol *)aProtocol;
@end
