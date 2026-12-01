/*
 * NSDistantObject.h: the proxies of distributed objects.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSProxy.h>

@class NSConnection, Protocol;

/* A proxy for an object of another thread or process. */
@interface NSDistantObject : NSProxy <NSCoding> {
@private
	id _retro_knownSelectors;
	unsigned _retro_wireCount;
	unsigned _retro_refCount;
	id _retro_proto;
	unsigned short _retro_reserved2;
	unsigned char _retro_reserved1;
	unsigned char _retro_wireType;
	id _retro_remoteClass;
}
+ (NSDistantObject *)proxyWithTarget:(id)target connection:(NSConnection *)connection;
- (id)initWithTarget:(id)target connection:(NSConnection *)connection;
+ (NSDistantObject *)proxyWithLocal:(id)target connection:(NSConnection *)connection;
- (id)initWithLocal:(id)target connection:(NSConnection *)connection;
- (void)setProtocolForProxy:(Protocol *)proto;
- (NSConnection *)connectionForProxy;
@end
