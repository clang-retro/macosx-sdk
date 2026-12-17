/*
 * GCMicroGamepad.h: the micro gamepad profile, with a direction pad and
 * two buttons.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameController documentation.
 */
#import <Foundation/Foundation.h>
#import <GameController/GCExtern.h>

@class GCController, GCControllerButtonInput, GCControllerDirectionPad,
       GCControllerElement, GCMicroGamepad, GCMicroGamepadSnapshot;

/* The block that runs when an element of the gamepad changes. */
typedef void (^GCMicroGamepadValueChangedHandler)(GCMicroGamepad *gamepad,
	GCControllerElement *element);

@interface GCMicroGamepad : NSObject
@property (nonatomic, readonly, weak) GCController *controller;
@property (nonatomic, copy) GCMicroGamepadValueChangedHandler valueChangedHandler;
- (GCMicroGamepadSnapshot *)saveSnapshot;
@property (nonatomic, readonly) GCControllerDirectionPad *dpad;
@property (nonatomic, readonly) GCControllerButtonInput *buttonA;
@property (nonatomic, readonly) GCControllerButtonInput *buttonX;
@property (nonatomic) BOOL reportsAbsoluteDpadValues;
@property (nonatomic) BOOL allowsRotation;
@end

/* A copy of the state of a micro gamepad. */
@interface GCMicroGamepadSnapshot : GCMicroGamepad
@property (nonatomic, copy) NSData *snapshotData;
- (instancetype)initWithSnapshotData:(NSData *)data;
- (instancetype)initWithController:(GCController *)controller snapshotData:(NSData *)data;
@end
