/*
 * IOBluetoothUserNotification.h: a registration for a Bluetooth
 * notification (connections, disconnections, open and closed channels).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 */
#import <Foundation/NSObject.h>

/* A notification registration. Send -unregister to stop the notifications. */
@interface IOBluetoothUserNotification : NSObject
- (void)unregister;
@end
