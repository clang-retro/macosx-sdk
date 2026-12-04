/*
 * CARemoteLayerClient.h: the client that gives a layer tree to the
 * layer server of another process (Mac OS X 10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#import <QuartzCore/CALayer.h>
#include <mach/mach.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The client. Do not make a subclass of it on i386. */
@interface CARemoteLayerClient : NSObject {
	void *_retro_CARemoteLayerClient_reserved[2];
}
/* Connect to the server at SERVERPORT. */
- (id)initWithServerPort:(mach_port_t)port;
/* Disconnect from the server. */
- (void)invalidate;
/* The identifier of the client, for +[CALayer layerWithRemoteClientId:] in the server. */
- (uint32_t)clientId;
/* The root layer that the server shows. */
- (CALayer *)layer;
- (void)setLayer:(CALayer *)layer;
@end
#endif
