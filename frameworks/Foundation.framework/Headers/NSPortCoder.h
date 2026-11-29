/*
 * NSPortCoder.h: the coder that distributed objects use.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSCoder.h>

@class NSArray, NSConnection, NSPort;

/* A coder that sends objects through a connection. */
@interface NSPortCoder : NSCoder
- (BOOL)isBycopy;
- (BOOL)isByref;
- (NSConnection *)connection;
- (void)encodePortObject:(NSPort *)aport;
- (NSPort *)decodePortObject;
+ (id)portCoderWithReceivePort:(NSPort *)rcvPort sendPort:(NSPort *)sndPort components:(NSArray *)comps;
- (id)initWithReceivePort:(NSPort *)rcvPort sendPort:(NSPort *)sndPort components:(NSArray *)comps;
- (void)dispatch;
@end

/* The methods that an object uses to give its replacement for a port
   coder. */
@interface NSObject (NSDistributedObjects)
- (Class)classForPortCoder;
- (id)replacementObjectForPortCoder:(NSPortCoder *)coder;
@end
