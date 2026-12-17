/*
 * GCGamepad.h: the standard gamepad profile, with a direction pad, four
 * face buttons and two shoulder buttons.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameController documentation.
 */
#import <Foundation/Foundation.h>
#import <GameController/GCExtern.h>

@class GCController, GCControllerButtonInput, GCControllerDirectionPad,
       GCControllerElement, GCGamepad, GCGamepadSnapshot;

/* The block that runs when an element of the gamepad changes. */
typedef void (^GCGamepadValueChangedHandler)(GCGamepad *gamepad, GCControllerElement *element);

@interface GCGamepad : NSObject
@property (nonatomic, readonly, weak) GCController *controller;
@property (nonatomic, copy) GCGamepadValueChangedHandler valueChangedHandler;
- (GCGamepadSnapshot *)saveSnapshot;
@property (nonatomic, readonly) GCControllerDirectionPad *dpad;
@property (nonatomic, readonly) GCControllerButtonInput *buttonA;
@property (nonatomic, readonly) GCControllerButtonInput *buttonB;
@property (nonatomic, readonly) GCControllerButtonInput *buttonX;
@property (nonatomic, readonly) GCControllerButtonInput *buttonY;
@property (nonatomic, readonly) GCControllerButtonInput *leftShoulder;
@property (nonatomic, readonly) GCControllerButtonInput *rightShoulder;
@end

/* A copy of the state of a gamepad. */
@interface GCGamepadSnapshot : GCGamepad
@property (nonatomic, copy) NSData *snapshotData;
- (instancetype)initWithSnapshotData:(NSData *)data;
- (instancetype)initWithController:(GCController *)controller snapshotData:(NSData *)data;
@end
