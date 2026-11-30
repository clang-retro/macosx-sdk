/*
 * QuartzCore.h: the umbrella header of the Quartz Core framework.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * The framework has Core Video (C), and Core Image (10.4 and later) and
 * Core Animation (10.5 and later) for Objective-C.
 */
#ifndef __QUARTZCORE__
#define __QUARTZCORE__

#include <QuartzCore/CoreVideo.h>
#include <QuartzCore/CABase.h>
#include <QuartzCore/CATransform3D.h>

#ifdef __OBJC__
#import <QuartzCore/CoreImage.h>
#import <QuartzCore/CoreAnimation.h>
#endif

#endif
