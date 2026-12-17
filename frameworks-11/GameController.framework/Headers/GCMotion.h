/*
 * GCMotion.h: the motion data of a controller.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameController documentation.
 */
#import <Foundation/Foundation.h>
#import <GameController/GCExtern.h>

@class GCController, GCMotion;

/* A vector in three dimensions. */
typedef struct {
	double x, y, z;
} GCAcceleration, GCRotationRate;

/* An attitude as a quaternion. */
typedef struct {
	double x, y, z, w;
} GCQuaternion;

/* The block that runs when the motion data changes. */
typedef void (^GCMotionValueChangedHandler)(GCMotion *motion);

@interface GCMotion : NSObject
@property (nonatomic, readonly, weak) GCController *controller;
@property (nonatomic, copy) GCMotionValueChangedHandler valueChangedHandler;
@property (nonatomic, readonly) GCAcceleration gravity;
@property (nonatomic, readonly) GCAcceleration userAcceleration;
@property (nonatomic, readonly) GCQuaternion attitude;
@property (nonatomic, readonly) GCRotationRate rotationRate;
@end
