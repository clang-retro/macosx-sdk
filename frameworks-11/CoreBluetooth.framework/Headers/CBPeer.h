/*
 * CBPeer.h: a remote device: a central or a peripheral.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Bluetooth documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreBluetooth/CBDefines.h>

@interface CBPeer : NSObject <NSCopying>
@property (nonatomic, readonly) NSUUID *identifier;
@end

/* A remote central that connects to the local peripheral. */
@interface CBCentral : CBPeer
@property (nonatomic, readonly) NSUInteger maximumUpdateValueLength;
@end
