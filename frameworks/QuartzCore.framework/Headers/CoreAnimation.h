/*
 * CoreAnimation.h: the umbrella header of Core Animation, the layer and
 * animation interface of the Quartz Core framework (10.5 and later).
 * Objective-C only.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Animation documentation.
 */
#ifndef COREANIMATION_H
#define COREANIMATION_H

#include <QuartzCore/CABase.h>
#include <QuartzCore/CATransform3D.h>
#import <QuartzCore/CAMediaTiming.h>
#import <QuartzCore/CAMediaTimingFunction.h>
#import <QuartzCore/CALayer.h>
#import <QuartzCore/CAAnimation.h>
#import <QuartzCore/CAConstraintLayoutManager.h>
#import <QuartzCore/CAOpenGLLayer.h>
#import <QuartzCore/CAScrollLayer.h>
#import <QuartzCore/CATextLayer.h>
#import <QuartzCore/CATiledLayer.h>
#import <QuartzCore/CATransaction.h>
#import <QuartzCore/CARenderer.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#import <QuartzCore/CAShapeLayer.h>
#import <QuartzCore/CAGradientLayer.h>
#import <QuartzCore/CAReplicatorLayer.h>
#import <QuartzCore/CATransformLayer.h>
#import <QuartzCore/CAEmitterCell.h>
#import <QuartzCore/CAEmitterLayer.h>
#import <QuartzCore/CAValueFunction.h>
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#import <QuartzCore/CARemoteLayerServer.h>
#import <QuartzCore/CARemoteLayerClient.h>
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101100
#import <QuartzCore/CAMetalLayer.h>
#endif

#endif
