/*
 * IOBluetoothObject.h: the abstract superclass of the Bluetooth objects
 * (devices and channels).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IOBluetooth documentation.
 *
 * The instance variables of the IOBluetooth classes are not given. Do
 * not make subclasses of them.
 */
#import <Foundation/NSObject.h>
#import <IOBluetooth/Bluetooth.h>
#import <IOBluetooth/IOBluetoothTypes.h>
#import <IOBluetooth/IOBluetoothUserLib.h>

/* The superclass of IOBluetoothDevice and of the channel classes. */
/* The name of the exception when a target does not respond to its callback selector. */
#define kBluetoothTargetDoesNotRespondToCallbackExceptionName @"BluetoothTargetDoesNotRespondToCallbackException"

@interface IOBluetoothObject : NSObject <NSCopying> {
	void *_retro_IOBluetoothObject_reserved[3];
}
@end
