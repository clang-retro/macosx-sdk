/*
 * CBManager.h: the base class of the central and peripheral managers.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreBluetooth/CBDefines.h>

/* The state of the Bluetooth controller. */
enum {
	CBManagerStateUnknown = 0,
	CBManagerStateResetting = 1,
	CBManagerStateUnsupported = 2,
	CBManagerStateUnauthorized = 3,
	CBManagerStatePoweredOff = 4,
	CBManagerStatePoweredOn = 5
};
typedef NSInteger CBManagerState;

@interface CBManager : NSObject
@property (nonatomic, readonly) CBManagerState state;
@end
