/*
 * ASIdentifierManager.h: the advertising identifier of the device
 * (macOS 10.14 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Ad Support documentation.
 */
#import <Foundation/Foundation.h>

/* The object that gives the advertising identifier. */
@interface ASIdentifierManager : NSObject
+ (ASIdentifierManager *)sharedManager;
@property (readonly) NSUUID *advertisingIdentifier;
@property (readonly, getter=isAdvertisingTrackingEnabled) BOOL advertisingTrackingEnabled;
@end
