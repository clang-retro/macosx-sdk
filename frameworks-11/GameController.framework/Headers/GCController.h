/*
 * GCController.h: a game controller that is connected to the computer.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameController documentation.
 */
#import <Foundation/Foundation.h>
#import <GameController/GCExtern.h>

@class GCExtendedGamepad, GCGamepad, GCMicroGamepad, GCMotion;

/* The notifications that tell when a controller connects or disconnects. */
GAMECONTROLLER_EXTERN NSString * const GCControllerDidConnectNotification;
GAMECONTROLLER_EXTERN NSString * const GCControllerDidDisconnectNotification;

/* The player index of a controller. */
enum {
	GCControllerPlayerIndexUnset = -1,
	GCControllerPlayerIndex1 = 0,
	GCControllerPlayerIndex2 = 1,
	GCControllerPlayerIndex3 = 2,
	GCControllerPlayerIndex4 = 3
};
typedef NSInteger GCControllerPlayerIndex;

@interface GCController : NSObject

@property (nonatomic, copy) void (^controllerPausedHandler)(GCController *controller);
@property (nonatomic, retain) dispatch_queue_t handlerQueue;
@property (nonatomic, readonly, copy) NSString *vendorName;
@property (nonatomic, readonly, getter=isAttachedToDevice) BOOL attachedToDevice;
@property (nonatomic) GCControllerPlayerIndex playerIndex;
@property (nonatomic, readonly) GCGamepad *gamepad;
@property (nonatomic, readonly) GCMicroGamepad *microGamepad;
@property (nonatomic, readonly) GCExtendedGamepad *extendedGamepad;
@property (nonatomic, readonly) GCMotion *motion;

/* The controllers that are connected now. */
+ (NSArray *)controllers;

/* Look for wireless controllers. */
+ (void)startWirelessControllerDiscoveryWithCompletionHandler:(void (^)(void))completionHandler;
+ (void)stopWirelessControllerDiscovery;

@end
