/*
 * CoreImage.h: the umbrella header of Core Image, the image processing
 * interface of the Quartz Core framework (10.4 and later). Objective-C
 * only.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Image documentation.
 */
#ifndef __COREIMAGE__
#define __COREIMAGE__

#import <QuartzCore/CIVector.h>
#import <QuartzCore/CIColor.h>
#import <QuartzCore/CIImage.h>
#import <QuartzCore/CIContext.h>
#import <QuartzCore/CIFilter.h>
#import <QuartzCore/CIFilterShape.h>
#import <QuartzCore/CIImageAccumulator.h>
#import <QuartzCore/CIImageProvider.h>
#import <QuartzCore/CIKernel.h>
#import <QuartzCore/CISampler.h>
#import <QuartzCore/CIPlugIn.h>
#import <QuartzCore/CIPlugInInterface.h>
#import <QuartzCore/CIFilterGenerator.h>
#import <QuartzCore/CIRAWFilter.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#import <QuartzCore/CIFeature.h>
#import <QuartzCore/CIDetector.h>
#endif

#endif
