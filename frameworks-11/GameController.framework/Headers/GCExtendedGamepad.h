/*
 * GCExtendedGamepad.h: the extended gamepad profile, with two
 * thumbsticks and two triggers in addition to the standard elements.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameController documentation.
 */
#import <Foundation/Foundation.h>
#import <GameController/GCExtern.h>

@class GCController, GCControllerButtonInput, GCControllerDirectionPad,
       GCControllerElement, GCExtendedGamepad, GCExtendedGamepadSnapshot;

/* The block that runs when an element of the gamepad changes. */
typedef void (^GCExtendedGamepadValueChangedHandler)(GCExtendedGamepad *gamepad,
	GCControllerElement *element);

@interface GCExtendedGamepad : NSObject
@property (nonatomic, readonly, weak) GCController *controller;
@property (nonatomic, copy) GCExtendedGamepadValueChangedHandler valueChangedHandler;
- (GCExtendedGamepadSnapshot *)saveSnapshot;
@property (nonatomic, readonly) GCControllerDirectionPad *dpad;
@property (nonatomic, readonly) GCControllerButtonInput *buttonA;
@property (nonatomic, readonly) GCControllerButtonInput *buttonB;
@property (nonatomic, readonly) GCControllerButtonInput *buttonX;
@property (nonatomic, readonly) GCControllerButtonInput *buttonY;
@property (nonatomic, readonly) GCControllerDirectionPad *leftThumbstick;
@property (nonatomic, readonly) GCControllerDirectionPad *rightThumbstick;
@property (nonatomic, readonly) GCControllerButtonInput *leftShoulder;
@property (nonatomic, readonly) GCControllerButtonInput *rightShoulder;
@property (nonatomic, readonly) GCControllerButtonInput *leftTrigger;
@property (nonatomic, readonly) GCControllerButtonInput *rightTrigger;
@property (nonatomic, readonly) GCControllerButtonInput *leftThumbstickButton;
@property (nonatomic, readonly) GCControllerButtonInput *rightThumbstickButton;
@end

/* A copy of the state of an extended gamepad. */
@interface GCExtendedGamepadSnapshot : GCExtendedGamepad
@property (nonatomic, copy) NSData *snapshotData;
- (instancetype)initWithSnapshotData:(NSData *)data;
- (instancetype)initWithController:(GCController *)controller snapshotData:(NSData *)data;
@end
